#include "model.hpp"
#include <iostream>
#include "../manager.hpp"
#include "../library/sfxLib.hpp"
#include "../library/mathLib.hpp"
#include "../memory/datafileLoader.hpp"

Model::Model(Manager* manager)
{
    currentAnimation = nullptr;
    this->animations.clear();
    this->knockbacked = false;
    this->dimensions = sf::FloatRect(0.f, 0.f, 0.f, 0.f);
    this->enabled = false;
    this->motionTrailCinematic = true;
    this->manager = manager;
    this->timerValue = 0.f;
    this->scaleValue = 1.f;
    this->motionTrailTimer = 0.f;
    this->motionTrailInitialTimer = 1.f;
    this->animationSpeed = 1.f;
    this->lastAngle = 0.f;
    this->priority = 0;
    this->variationValue = -1;
    this->directions = DirectionType::dtDual;
    this->sprite = nullptr;
    this->texture = nullptr;
    this->textureRectOriginal = sf::IntRect(0, 0, 0, 0);
    this->body.clear();
    this->filename = "";
    this->animationName = "";
    this->name = "";
    this->colorOriginal = sf::Color(255, 255, 255, 255);
    this->colorDamage = sf::Color(255, 0, 0, 255);
    this->colorCurrent = this->colorOriginal;
    this->colorChange = ModelColorChange::mccNone;
    this->originalColorChange = false;
    this->colorChangeSpeed = 2000;
    this->speedValue = 1.f;
    this->deathShatteringExpiration = 0.6f;
    this->spawned = false;
    this->silent = false;
    this->sightVisible = false;
    this->fadeInActive = 255.f;
    this->particles.clear();
}

Model::~Model()
{
    if (this->manager != nullptr)
        this->manager->log->append("Destroying model...");

    this->clearParticles();
    this->unloadAsset();
    
    this->manager = nullptr;
}

json Model::loadData(std::string filename, ModelDivision division)
{
    json base;
    base.clear();

    switch (division)
    {
        case ModelDivision::mdDefault:
        {
            return datafileloader::findOrAdd(this->manager->datafileModelGeneral, filename, "textures/");
            break;
        }
        case ModelDivision::mdHud:
        {
            return datafileloader::findOrAdd(this->manager->datafileModelHud, filename, "textures/");
            break;
        }
    }

    return base;
}

bool Model::unloadAsset()
{
    if (!this->enabled)
        return false;

    this->enabled = false;

    delete this->sprite;
    this->sprite = nullptr;

    for (auto& animation : this->animations)
        delete animation;
    this->animations.clear();

    this->body.clear();
    this->texture = nullptr;

    return true;
}

bool Model::load(std::string filename, sf::Vector2f position, ModelDivision division, int variationValue)
{
    this->unloadAsset();
    sf::Vector2f dimensionsFields(-1.f, -1.f);

    json file = this->loadData(filename, division);

    this->texture = TexturePack::load(file, filename, &this->animations, this->body, dimensionsFields, this->data, this->manager);
    this->filename = filename;
    this->texture->setRepeated(this->data.textureRepeat);

    std::vector<AnimationName> animationsRepeat = {};
    int repeatHighestTimes = 0;

    for (auto& animation : this->animations)
    {
        bool nameFound = false;

        for (auto& animationName : animationsRepeat)
            if (animationName.name == animation->animationName)
            {
                nameFound = true;
                animationName.times += 1;
                repeatHighestTimes = animationName.times;
                break;
            }

        if (!nameFound)
            animationsRepeat.push_back({ animation->animationName, 0 });

        if (this->directions == DirectionType::dtDual && (animation->direction == "side" || animation->direction == "front" || animation->direction == "back"))
            this->directions = DirectionType::dtQuad;
        if (this->directions != DirectionType::dtOcto && (animation->direction == "diagonal-front" || animation->direction == "diagonal-back"))
            this->directions = DirectionType::dtOcto;
    }  

    if (repeatHighestTimes > 0)
    {
        int repeatSelectedValue = MathLib::getRandomNumber(0, repeatHighestTimes);
        repeatSelectedValue = (MathLib::getRandomNumber(1, 100) <= this->data.textureOriginalChance) ? 0 : repeatSelectedValue;
        repeatSelectedValue = variationValue != -1 ? variationValue : repeatSelectedValue;

        this->variationValue = repeatSelectedValue;

        std::vector<TexturePack::Animation*> animationsRemoveList = {};

        for (auto& animationName : animationsRepeat)
            if (animationName.times > 0)
            {
                int choosenValue = (animationName.times >= repeatSelectedValue) ? repeatSelectedValue : 0;
                int animationTimes = 0;
                for (auto& animation : this->animations)
                    if (animation->animationName == animationName.name)
                    {
                        if (choosenValue != animationTimes)
                            animationsRemoveList.push_back(animation);
                        animationTimes++;
                    }
            }

        for (auto& animation : animationsRemoveList)
        {
            this->animations.remove(animation);
            delete animation;
        }
            
        animationsRemoveList.clear();
    }
    animationsRepeat.clear();

    this->dimensions.left = position.x;
    this->dimensions.height = position.y;
    this->dimensions.width = dimensionsFields.x;
    this->dimensions.height = dimensionsFields.y;
    this->currentAnimation = this->animations.front();
   
    sf::Sprite *sprite = new sf::Sprite;
    this->sprite = sprite;
    this->sprite->setTexture(*this->texture);
    this->sprite->setTextureRect(*this->currentAnimation->spriteDirection);
    this->sprite->setPosition(position);
   
    this->safePosition = position;
    this->playAnimation("stand", 0.f, 0.f);
    if (this->currentAnimation->scale > 0.f)
        this->sprite->setScale(this->scaleValue * this->currentAnimation->scale, this->scaleValue * this->currentAnimation->scale);
    this->textureRectOriginal = this->sprite->getTextureRect();

    this->enabled = true;
    this->loadBodyDefault();
    this->loadLight(file);
    this->deathShatteringExpiration = file.value("death-shattering-expiration", 0.6f);
    file.clear();

    return true;
}

bool Model::loadLight(json &file)
{
    if (file["light-color"].size() == 4)
        this->light.setColor(sf::Color(file["light-color"].value("red", 0), file["light-color"].value("green", 0), file["light-color"].value("blue", 0), file["light-color"].value("alpha", 0)));
    
    this->light.setRange(file.value("light-range", 0.f));
    this->light.setIntensity(file.value("light-intensity", 1.f));
    
    return true;
}

bool Model::loadBodyDefault()
{
    std::vector<std::string> positions = {"overhead", "head", "body", "ground", "foot"};

    for (auto position : positions)
    {
        bool found = false;
        for (auto member : this->body)
            if (member.name == position)
            {
                found = true;
                break;
            }

        if (found)
            break;

        if (position == "overhead")
            this->body.emplace_back(TexturePack::Body{position, sf::Vector2f(this->sprite->getGlobalBounds().width / this->sprite->getScale().x / 2.f, 0.f)});
        else if (position == "head")
            this->body.emplace_back(TexturePack::Body{ position, sf::Vector2f(this->sprite->getGlobalBounds().width / this->sprite->getScale().x / 2.f, 
                                                                              this->sprite->getGlobalBounds().height / this->sprite->getScale().y / 5.f) });
        else if (position == "body" || position == "ground")
            this->body.emplace_back(TexturePack::Body{ position, sf::Vector2f(this->sprite->getGlobalBounds().width / this->sprite->getScale().x / 2.f, 
                                                                              this->sprite->getGlobalBounds().height / this->sprite->getScale().y / 2.f) });
        else if (position == "foot")
            this->body.emplace_back(TexturePack::Body{ position, sf::Vector2f(this->sprite->getGlobalBounds().width / this->sprite->getScale().x / 2.f, 
                                                                              this->sprite->getGlobalBounds().height / this->sprite->getScale().y * 0.75) });
    }

    return true;
}

bool Model::colorChangeTrigger(sf::Color color)
{
    this->originalColorChange = true;
    this->colorCurrent = color;
    this->sprite->setColor(this->colorCurrent);

    return true;
}
bool Model::colorChangeReset()
{
    if (this->manager->globalSettings.deathParticle && this->currentAnimation->animationName == "death")
        return false;

    this->originalColorChange = false;
    this->colorCurrent = this->colorOriginal;
    this->sprite->setColor(this->colorCurrent);

    return true;
}

bool Model::colorUpdate(float timer)
{
    this->colorDamageUpdate(timer);

    if (!this->originalColorChange)
    {
        if (this->colorCurrent != this->colorOriginal)
            this->colorCurrent = this->colorOriginal;

        if (this->colorChange == ModelColorChange::mccNone && this->sprite->getColor() != this->colorCurrent)
            this->sprite->setColor(this->colorCurrent);
    }  

    if (this->fadeInActive < 255.f)
    { 
        this->sprite->setColor(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, this->fadeInActive));
        this->fadeInActive += 15.f;
    }
        
    return true;
}

bool Model::colorDamageTrigger()
{
    if (this->colorChange != ModelColorChange::mccNone)
        return false;

    this->colorChange = ModelColorChange::mccChanging;
    this->originalColorChange = true;
    return true;
}

bool Model::colorDamageUpdate(float timer)
{
    if (this->colorChange == ModelColorChange::mccNone)
        return false;

    sf::Color spriteColor = this->sprite->getColor(), targetColor = sf::Color(255,255,255,255);

    switch (this->colorChange)
    {
        case ModelColorChange::mccChanging:
        {
            targetColor = this->colorDamage;
            break;
        }

        case ModelColorChange::mccReseting:
        {
            targetColor = this->colorCurrent;
            break;
        }
    } 

    if (MathLib::alwaysPositive(spriteColor.r - targetColor.r) <= this->colorChangeSpeed * timer)
        spriteColor.r = targetColor.r;
    else if (spriteColor.r > targetColor.r)
        spriteColor.r -= this->colorChangeSpeed * timer;
    else if (spriteColor.r < targetColor.r)
        spriteColor.r += this->colorChangeSpeed * timer;

    if (MathLib::alwaysPositive(spriteColor.g - targetColor.g) <= this->colorChangeSpeed * timer)
        spriteColor.g = targetColor.g;
    else if (spriteColor.g > targetColor.g)
        spriteColor.g -= this->colorChangeSpeed * timer;
    else if (spriteColor.g < targetColor.g)
        spriteColor.g += this->colorChangeSpeed * timer;

    if (MathLib::alwaysPositive(spriteColor.b - targetColor.b) <= this->colorChangeSpeed * timer)
        spriteColor.b = targetColor.b;
    else if (spriteColor.b > targetColor.b)
        spriteColor.b -= this->colorChangeSpeed * timer;
    else if (spriteColor.b < targetColor.b)
        spriteColor.b += this->colorChangeSpeed * timer;

    if (MathLib::alwaysPositive(spriteColor.a - targetColor.a) <= this->colorChangeSpeed * timer)
        spriteColor.a = targetColor.a;
    else if (spriteColor.a > targetColor.a)
        spriteColor.a -= this->colorChangeSpeed * timer;
    else if (spriteColor.a < targetColor.a)
        spriteColor.a += this->colorChangeSpeed * timer;

    this->sprite->setColor(spriteColor);

    if (spriteColor == targetColor)
        switch (this->colorChange)
        {
            case ModelColorChange::mccChanging:
            {
                this->colorChange = ModelColorChange::mccReseting;
                break;
            }

            case ModelColorChange::mccReseting:
            {
                this->colorChange = ModelColorChange::mccNone;
                this->colorChangeReset();
                break;
            }
        } 

    return true;
}

float Model::getAnimationTime(std::string name)
{
    TexturePack::Animation *animation = nullptr;

    if (name == "")
        animation = this->currentAnimation;
    else
        for (auto animationIndex : this->animations)
            if (animationIndex->animationName == name)
                animation = animationIndex;

    if (animation == nullptr)
        return 0.f;

    float timespan = 0.f;

    for (auto speed : animation->speedOrder)
        timespan += speed;

    if (timespan == 0.f && animation->spriteLimit > 0.f && animation->speed > 0.f)
        timespan = animation->speed * ((animation->spriteLimit / animation->spriteRange) + 1.f);
    else if (animation->spriteLimit <= 0.f && animation->speed > 0.f)
        timespan = animation->speed;

    return timespan;
}

void Model::chooseAnimation(TexturePack::Animation *animation)
{
    this->currentAnimation = animation;
    this->currentAnimation->finished = false;

    if (this->currentAnimation->animated && !this->currentAnimation->flipped)
        this->currentAnimation->spriteDirection->left = 0.f;
    else if (this->currentAnimation->animated && this->currentAnimation->flipped)
        this->currentAnimation->spriteDirection->left = this->currentAnimation->spriteRange;

    if (this->currentAnimation->scale > 0.f)
        this->sprite->setScale(this->scaleValue * this->currentAnimation->scale, this->scaleValue * this->currentAnimation->scale);

    if (this->currentAnimation->sfx != "")
        sfxlib::add(this->manager,
                    this->currentAnimation->sfx,
                    "",
                    this->getPosition(PositionRegion::prCenter),
                    "",
                    0.f,
                    1.f,
                    0.f,
                    false,
                    false,
                    nullptr,
                    true,
                    true,
                    true);

    if (!this->silent)
        this->manager->playSound(this->currentAnimation->sound, this->getPosition(PositionRegion::prCenter));
}

bool Model::motionTrailUpdate(float timer)
{
    if (timer <= 0.f || !this->data.motionTrail || this->data.motionTrailFrequency <= 0.f || this->currentAnimation->animationName == "death" ||
       (!this->motionTrailCinematic && this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic))
        return false;

    if (this->motionTrailInitialTimer > 0.f)
        this->motionTrailInitialTimer -= timer;

    if (this->motionTrailInitialTimer > 0.f)
        return false;
    
    this->motionTrailTimer += timer;
    if (this->motionTrailTimer >= this->data.motionTrailFrequency)
    {
        this->motionTrailTimer = 0.f;
        
        SpecialEffect *sfx = sfxlib::add(this->manager, 
                                         this->filename, 
                                         "", 
                                         this->getPosition(PositionRegion::prDefault), 
                                         this->currentAnimation->animationName, 
                                         this->lastAngle, 
                                         this->sprite->getScale().x, 
                                         0.40f, 
                                         true);
        
        if (sfx == nullptr)
            return false;

        sfx->fade = true;
        sfx->simpleFade = true;
        sfx->limitedTime = true;
        sfx->fadeSpeed = 10.f;
        sfx->model->sprite->setColor(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255));
        sfx->model->colorOriginal = sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255);
        sfx->model->playAnimation(this->currentAnimation->animationName, this->lastAngle, timer, true);
        sfx->model->colorChangeTrigger(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255));
        sfx->model->sprite->setRotation(this->sprite->getRotation());
        sfx->model->sprite->setOrigin(this->sprite->getOrigin());
        sfx->model->light.setRange(0);
    }

    return true;
}

bool Model::checkAnimationName(std::string name)
{
    for (auto animation : this->animations)
        if (animation->animationName == name)
            return true;

    return false;
}

bool Model::fixOrigin()
{
    if (!this->sprite)
        return false;

    this->moveCenter();

    this->sprite->setOrigin(sf::Vector2f(this->sprite->getGlobalBounds().width / 2.f, this->sprite->getGlobalBounds().height / 2.f));

    return true;
}

bool Model::playAnimation(std::string animationName, float angle, float timer, bool forced)
{
    if ((!this->enabled && !forced) || animationName == "")
        return false;

    this->colorUpdate(timer);

    if (!this->spawned)
    {
        this->spawned = true;
        if (this->data.sfxSpawn != "")
            sfxlib::add(this->manager,
                        this->data.sfxSpawn,
                        "",
                        this->getPosition(PositionRegion::prCenter),
                        "",
                        0.f,
                        1.f,
                        0.f,
                        false,
                        false,
                        nullptr,
                        true,
                        true,
                        true);
    }

    if (this->data.textureRepeat)
    {
        this->sprite->setTextureRect(sf::IntRect(this->sprite->getTextureRect().left, this->sprite->getTextureRect().top, this->texture->getSize().x * this->scaleValue, this->texture->getSize().y * this->scaleValue));
        return true;
    }    

    std::string animationNameString = this->animationName;
    if (animationNameString == "")
        animationNameString = animationName;

    this->dimensions.left = this->sprite->getPosition().x;
    this->dimensions.top = this->sprite->getPosition().y;
    this->lastAngle = angle;

    if (((animationNameString != this->currentAnimation->animationName) && (animationNameString != "") &&
        ((!this->currentAnimation->loop && this->currentAnimation->finished) || (this->currentAnimation->loop) || forced)) ||
        (this->directions != DirectionType::dtDual && this->currentAnimation->direction != "" && this->currentAnimation->loop))
    {
        if (this->currentAnimation->angleRotate > 0.f)
            this->sprite->setRotation(0.f);

        for (auto animation : this->animations)
        {
            if (animation->animationName == animationNameString)
            {
                if (this->directions != DirectionType::dtDual && animation != this->currentAnimation && animation->direction != "")
                {
                    std::string direction = "";

                    if (angle > 70.f && angle <= 110.f)
                        direction = "back";
                    else if ((angle > 250.f) && (angle <= 290.f))
                        direction = "front";
                    else if (((angle > 20.f && angle <= 70.f) || (angle > 110.f && angle <= 160.f)) && this->directions == DirectionType::dtOcto)
                        direction = "diagonal-front";
                    else if (((angle > 200.f && angle <= 250.f) || (angle > 290.f && angle <= 340.f)) && this->directions == DirectionType::dtOcto)
                        direction = "diagonal-back";
                    else
                        direction = "side";

                    if (direction == animation->direction)
                        this->chooseAnimation(animation);
                }
                else if (animation != this->currentAnimation)
                    this->chooseAnimation(animation);
            }
        }
    }

    if (this->currentAnimation->sideFlip)
    {
        if ((angle > 90.f) && (angle <= 270.f))
        {
            if (!this->currentAnimation->flipped)
            {
                this->currentAnimation->flipped = true;
                if (this->currentAnimation->centerPoint.x <= 0.f)
                {
                    this->currentAnimation->spriteDirection->width = this->currentAnimation->spriteDirection->width * -1;
                    this->currentAnimation->spriteDirection->left = this->currentAnimation->spriteRange;
                }
            }
        }
        else
        {
            this->currentAnimation->flipped = false;
            if (this->currentAnimation->spriteDirection->width < 0)
                this->currentAnimation->spriteDirection->width = this->currentAnimation->spriteDirection->width * -1;
        }
    }

    if (this->currentAnimation->animated)
    {
        this->timerValue += timer * this->animationSpeed;
        float animationSpeed;
        if (this->currentAnimation->multiSpeed &&
            this->currentAnimation->spriteCount < this->currentAnimation->speedOrder.size())
            animationSpeed = this->currentAnimation->speedOrder.at(this->currentAnimation->spriteCount);
        else
            animationSpeed = this->currentAnimation->speed;

        if (this->timerValue >= animationSpeed && this->speedValue != 0.f)
        {
            if (this->currentAnimation->angleRotate > 0.f)
                this->sprite->setRotation(this->sprite->getRotation() + this->currentAnimation->angleRotate);

            if (this->currentAnimation->multiSpeed)
            {
                this->currentAnimation->spriteCount += this->currentAnimation->spriteOrder;
                if (this->currentAnimation->spriteCount < 0 ||
                    this->currentAnimation->spriteCount >
                    this->currentAnimation->speedOrder.size())
                {
                    this->currentAnimation->spriteCount = 0;
                }
            }

            if ((this->currentAnimation->spriteDirection->left >= this->currentAnimation->spriteLimit && !this->currentAnimation->flipped) || 
                (this->currentAnimation->spriteDirection->left >= this->currentAnimation->spriteLimit + this->currentAnimation->spriteRange && this->currentAnimation->flipped))
            {
                if (this->currentAnimation->loop)
                {
                    this->currentAnimation->spriteCount = 0;
                    if (this->currentAnimation->reverseMode)
                    {
                        this->currentAnimation->spriteRange = this->currentAnimation->spriteRange * -1;
                        this->currentAnimation->spriteOrder = this->currentAnimation->spriteOrder * -1;
                        this->currentAnimation->spriteDirection->left += this->currentAnimation->spriteRange;

                    }
                    else if (this->currentAnimation->flipped)
                    {
                        this->currentAnimation->spriteDirection->left = this->currentAnimation->spriteRange;
                    }
                    else
                    {
                        this->currentAnimation->spriteDirection->left = 0;
                    }
                }
                else
                {
                    if (this->currentAnimation->flipped)
                        this->currentAnimation->spriteDirection->left = this->currentAnimation->spriteLimit + this->currentAnimation->spriteRange;
                    else
                        this->currentAnimation->spriteDirection->left = this->currentAnimation->spriteLimit;
                    this->currentAnimation->finished = true;
                }
            }
            else
            {
                this->currentAnimation->spriteDirection->left += this->currentAnimation->spriteRange;
                if ((this->currentAnimation->reverseMode) && (this->currentAnimation->spriteDirection->left <= 0))
                {
                    this->currentAnimation->spriteRange = this->currentAnimation->spriteRange * -1;
                    this->currentAnimation->spriteOrder = this->currentAnimation->spriteOrder * -1;
                    this->currentAnimation->spriteDirection->left += this->currentAnimation->spriteRange;
                }
                else if (this->currentAnimation->spriteDirection->left < 0)
                {
                    this->currentAnimation->spriteDirection->left += this->currentAnimation->spriteRange;
                }
            }
            this->timerValue = 0;

        }
    }

    sf::Vector2f centerPoint = sf::Vector2f(0.f, 0.f);

    if (this->currentAnimation->centerPoint.x > 0.f || this->currentAnimation->centerPoint.y > 0.f)
    {
        if (this->currentAnimation->centerPoint.x > 0.f)
            centerPoint.x = this->currentAnimation->centerPoint.x;

        if (this->currentAnimation->centerPoint.y > 0.f)
            centerPoint.y = this->currentAnimation->centerPoint.y;

        if (this->currentAnimation->flipped && this->currentAnimation->scale > 0.f)
        {
            sf::Vector2f originPoint = sf::Vector2f(0.f, 0.f);
            sf::Vector2f scalePoint = sf::Vector2f(this->scaleValue * this->currentAnimation->scale,
                                                   this->scaleValue * this->currentAnimation->scale);

            if (centerPoint.x > 0.f)
            {
                originPoint.x = this->currentAnimation->centerPosition.x * 2;
                scalePoint.x = this->scaleValue * this->currentAnimation->scale * -1;
            }

            if (centerPoint.y > 0.f)
            {
                originPoint.y = this->currentAnimation->centerPosition.y * 2;
                scalePoint.y = this->scaleValue * this->currentAnimation->scale * -1;
            }

            this->sprite->setOrigin(originPoint);
            this->sprite->setScale(scalePoint);
        }
        else
            this->resetOrigin();
    }
    else
        this->resetOrigin();

    if (this->currentAnimation->spriteDirection->width != 0.f && this->currentAnimation->spriteDirection->height != 0.f)
        if (this->currentAnimation->flip)
        {
            this->sprite->setScale(this->scaleValue * this->currentAnimation->scale * this->currentAnimation->scalePoint.x,
                                   this->scaleValue * this->currentAnimation->scale * this->currentAnimation->scalePoint.y);
            this->sprite->setOrigin(this->currentAnimation->centerPoint);

            this->sprite->setTextureRect(sf::IntRect(this->currentAnimation->spriteDirection->left,
                                                     this->currentAnimation->spriteDirection->top,
                                                     this->currentAnimation->spriteDirection->width,
                                                     this->currentAnimation->spriteDirection->height));
        }
        else
        {
            this->sprite->setTextureRect(sf::IntRect(this->currentAnimation->spriteDirection->left + this->currentAnimation->centerPoint.x,
                                                     this->currentAnimation->spriteDirection->top + this->currentAnimation->centerPoint.y,
                                                     this->currentAnimation->spriteDirection->width - centerPoint.x,
                                                     this->currentAnimation->spriteDirection->height - centerPoint.y));
        }

    this->motionTrailUpdate(timer);

    return true;
}

void Model::resetOrigin()
{
    if (this->currentAnimation->scale > 0.f)
    {
        this->sprite->setOrigin(sf::Vector2f(0.f, 0.f));
        this->sprite->setScale(this->scaleValue * this->currentAnimation->scale, this->scaleValue * this->currentAnimation->scale);
    }
}

sf::Vector2f Model::getPositionWeapon(float angle, float distance)
{
    sf::Vector2f position = this->getPosition(PositionRegion::prCenter);

    position = MathLib::getPoint(position, angle, (this->sprite->getGlobalBounds().width * distance + this->sprite->getGlobalBounds().height * distance) / 2.f);
    
    return position;
}

sf::Vector2f Model::getPosition(PositionRegion region)
{
    if (!this || !this->enabled)
        return sf::Vector2f(0.f, 0.f);

    sf::Vector2f position;

    switch (region)
    {
        case PositionRegion::prCenter:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->currentAnimation->centerPosition.x,
                                    this->sprite->getPosition().y + this->currentAnimation->centerPosition.y);
            break;
        }
        case PositionRegion::prBottom:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->currentAnimation->centerPosition.x,
                                    this->sprite->getPosition().y + this->currentAnimation->spriteDirection->height);
            break;
        }
        case PositionRegion::prTop:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->currentAnimation->centerPosition.x,
                                    this->sprite->getPosition().y);
            break;
        }
        case PositionRegion::prCenterLeft:
        {
            position = sf::Vector2f(this->sprite->getPosition().x,
                                    this->sprite->getPosition().y + this->currentAnimation->centerPosition.y);
            break;
        }
        case PositionRegion::prCenterRight:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->currentAnimation->spriteDirection->width,
                                    this->sprite->getPosition().y + this->currentAnimation->centerPosition.y);
            break;
        }
        case PositionRegion::prBehind:
        {
            position = sf::Vector2f(this->sprite->getPosition().x - this->currentAnimation->spriteDirection->width,
                                    this->sprite->getPosition().y);
            break;
        }
        case PositionRegion::prSight:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->currentAnimation->centerPosition.x,
                this->sprite->getPosition().y + this->currentAnimation->spriteDirection->height * 0.8f);
            break;
        }
        case PositionRegion::prMiddle:
        {
            position = sf::Vector2f(this->sprite->getPosition().x + this->sprite->getGlobalBounds().width * 0.5f,
                                    this->sprite->getPosition().y + this->sprite->getGlobalBounds().height * 0.5f);
            break;
        }
        default:
        {
            position = sf::Vector2f(this->sprite->getPosition().x,
                                    this->sprite->getPosition().y);
            break;
        }
    }
    return position;
}

sf::Vector2f Model::getPositionBody(std::string name, PositionRegion regionDefault)
{
    for (auto body : this->body)
        if (body.name == name)
            return sf::Vector2f((body.position.x * MathLib::alwaysPositive(this->sprite->getScale().x)) + MathLib::alwaysPositive(this->sprite->getPosition().x),
                                (body.position.y * MathLib::alwaysPositive(this->sprite->getScale().x)) + MathLib::alwaysPositive(this->sprite->getPosition().y));

    return this->getPosition(regionDefault);
}

void Model::scale(float value)
{
    this->scaleValue = value;

    if (this->data.textureRepeat)
        this->sprite->setTextureRect(sf::IntRect(this->sprite->getTextureRect().left, this->sprite->getTextureRect().top, this->texture->getSize().x * this->scaleValue, this->texture->getSize().y * this->scaleValue));
    else
        this->sprite->setScale(this->scaleValue, this->scaleValue);
}

bool Model::moveCenter()
{
    this->sprite->setOrigin(sf::Vector2f(this->sprite->getGlobalBounds().width / 2.f,
                                         this->sprite->getGlobalBounds().height / 2.f));

    return true;
}

sf::FloatRect Model::getDimensions()
{
    if (this->dimensions.width > 0.f && this->dimensions.height > 0.f)
        return sf::FloatRect(this->dimensions.left,
                             this->dimensions.top,
                             this->dimensions.width * this->sprite->getScale().x,
                             this->dimensions.height * this->sprite->getScale().y);

    return this->sprite->getGlobalBounds();
}

bool Model::updateParticles(float timer)
{
    if (this->particles.size() <= 0 && this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    std::list<Particle*> particlesList;
    particlesList.clear();

    for (auto& particle : this->particles)
    {
        particle->time -= timer;

        if (particle->time <= 0.f)
            particlesList.emplace_back(particle);

        else if (particle->sprite)
        {
            particle->sprite->setPosition(MathLib::getPoint(particle->sprite->getPosition(), particle->angle, particle->speed));
            particle->sprite->setRotation(particle->sprite->getRotation() + particle->rotation);
            particle->sprite->setScale(sf::Vector2f(particle->sprite->getScale().x > particle->particleScaleReduction ? particle->sprite->getScale().x - particle->particleScaleReduction : 0.f,
                                                    particle->sprite->getScale().y > particle->particleScaleReduction ? particle->sprite->getScale().y  - particle->particleScaleReduction : 0.f));
            particle->sprite->setColor(sf::Color(particle->sprite->getColor().r, particle->sprite->getColor().g, particle->sprite->getColor().b, 
                                                 particle->sprite->getColor().a > 5 ? particle->sprite->getColor().a - particle->particleAlphaReduction : 0));
        }
        else if (particle->shape)
        {
            particle->shape->setPosition(MathLib::getPoint(particle->shape->getPosition(), particle->angle, particle->speed * 0.5f));
            particle->shape->setRotation(particle->shape->getRotation() + particle->rotation);
            particle->shape->setScale(sf::Vector2f(particle->shape->getScale().x > particle->particleScaleReduction ? particle->shape->getScale().x - particle->particleScaleReduction : 0.f,
                                                   particle->shape->getScale().y > particle->particleScaleReduction ? particle->shape->getScale().y - particle->particleScaleReduction : 0.f));
            particle->shape->setFillColor(sf::Color(particle->shape->getFillColor().r, particle->shape->getFillColor().g, particle->shape->getFillColor().b, 
                                                    particle->shape->getFillColor().a > 5 ? particle->shape->getFillColor().a - particle->particleAlphaReduction : 0));
        }  
    }

    for (auto&& particle : particlesList)
    {
        this->particles.remove(particle);

        if (particle->sprite)
            delete particle->sprite;

        if (particle->shape)
            delete particle->shape;

        delete particle;
    }

    return true;
}

bool Model::drawParticles(float timer)
{
    for (auto& particle : this->particles)
        if (particle->sprite)
            this->manager->draw(*particle->sprite);
        else if (particle->shape)
            this->manager->draw(*particle->shape);

    return true;
}

bool Model::generateParticles(PositionRegion positionInitial, bool useTexture, sf::Color color, int particlesCount, float expiration, float particlesSize, int particleAlphaReduction, float particleScaleReduction, float rotation, float speed)
{
    sf::IntRect dimension = sf::IntRect(0, 0, 0, 0);

    if (useTexture)
    {
        for (auto& animation : this->animations)
            if (animation->animationName == "stand")
            {
                dimension = sf::IntRect(animation->spriteDirection->left, animation->spriteDirection->top, animation->spriteDirection->width, animation->spriteDirection->height);
                break;
            }

        if (dimension.width == 0 || dimension.height == 0)
            return false;

        int widthLimit = int(MathLib::alwaysPositive(dimension.width) / 16.f),
            heightLimit = int(MathLib::alwaysPositive(dimension.height) / 16.f),
            spriteParticleRadius = 28,
            indexAngle = 0;

        float time = this->deathShatteringExpiration;

        for (int index = 0; index < heightLimit; index++)
            for (int subIndex = 0; subIndex < widthLimit; subIndex++)
            {
                Particle* particle = new Particle();
                particle->particleAlphaReduction = particleAlphaReduction;
                particle->particleScaleReduction = particleScaleReduction;
                particle->rotation = rotation;
                particle->speed = speed;
                particle->time = time;
                particle->angle = 0.f;

                sf::Sprite* sprite = new sf::Sprite(*this->texture);
                sprite->setColor(this->colorCurrent);
                sprite->setTextureRect(sf::IntRect(dimension.left + spriteParticleRadius * subIndex,
                                                   dimension.top + spriteParticleRadius * index,
                                                   spriteParticleRadius, spriteParticleRadius));
                sprite->setPosition(this->getPosition(positionInitial));
                sprite->setOrigin(sf::Vector2f(spriteParticleRadius / 2.f, spriteParticleRadius / 2.f));

                particle->sprite = sprite;
                particle->shape = nullptr;
                this->particles.emplace_back(particle);
            }

        float angle = 360.f / this->particles.size();

        for (auto& particle : this->particles)
        {
            particle->angle = 90.f - angle * indexAngle;

            if (particle->angle < 0.f)
                particle->angle += 360.f;

            indexAngle++;
        }
    }
    else if (color.a > 0)
    {
        float time = expiration;
        int indexAngle = 0, particleSize = particlesSize;

        std::vector<Particle*> particlesList;
        particlesList.clear();

        for (int index = 0; index < particlesCount; index++)
        {
            int size = MathLib::getRandomNumber(1, particleSize);
            sf::Vector2f currentPosition = this->getPosition(positionInitial);

            Particle* particle = new Particle();
            particle->particleAlphaReduction = particleAlphaReduction;
            particle->particleScaleReduction = particleScaleReduction;
            particle->rotation = rotation;
            particle->speed = speed;
            particle->time = time;
            particle->angle = 0.f;
            particle->sprite = nullptr;
            particle->shape = new sf::RectangleShape(sf::Vector2f(size, size));
            particle->shape->setPosition(sf::Vector2f(currentPosition.x - (this->sprite ? this->sprite->getOrigin().x : 0.f), currentPosition.y - (this->sprite ? this->sprite->getOrigin().y : 0.f)));
            particle->shape->setOrigin(sf::Vector2f(size / 2.f, size / 2.f));
            particle->shape->setFillColor(color);

            this->particles.emplace_back(particle);
            particlesList.emplace_back(particle);
        }


        for (auto& particle : particlesList)
            particle->angle = MathLib::getRandomNumber(1, 360);

        particlesList.clear(); 
    }

    return true;
}

bool Model::clearParticles()
{
    for (auto&& particle : this->particles)
    {
        if (particle->sprite)
            delete particle->sprite;

        if (particle->shape)
            delete particle->shape;

        delete particle;
    }

    this->particles.clear();

    return true;
}

bool Model::fadeIn()
{
    this->fadeInActive = 0.f;
    this->sprite->setColor(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 0));
    
    return true;
}
bool Model::fadeOut()
{
    if (this->currentAnimation->animationName == "death")
        return false;

    SpecialEffect* sfx = sfxlib::add(this->manager,
                                        this->filename,
                                        "",
                                        this->getPosition(PositionRegion::prDefault),
                                        this->currentAnimation->animationName,
                                        this->lastAngle,
                                        this->sprite->getScale().x,
                                        0.40f,
                                        true);

    if (sfx == nullptr)
        return false;

    sfx->fade = true;
    sfx->simpleFade = true;
    sfx->limitedTime = true;
    sfx->fadeSpeed = 10.f;
    sfx->model->sprite->setColor(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255));
    sfx->model->colorOriginal = sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255);
    sfx->model->playAnimation(this->currentAnimation->animationName, this->lastAngle, 0.01f, true);
    sfx->model->colorChangeTrigger(sf::Color(this->sprite->getColor().r, this->sprite->getColor().g, this->sprite->getColor().b, 255));
    sfx->model->sprite->setRotation(this->sprite->getRotation());
    sfx->model->sprite->setOrigin(this->sprite->getOrigin());
    sfx->model->light.setRange(0);

    return true;
}