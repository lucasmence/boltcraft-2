#include "environment.hpp"
#include "../manager.hpp"
#include "../library/sfxLib.hpp"
#include "../library/mathLib.hpp"

Environment::Environment(std::string texturename, sf::Vector2f position, Manager *manager)
{
    Model *model = new Model(manager);
    this->model = model;
    this->model->load(texturename, position);
    this->setName("environment");
    this->setType(3);
    this->alive = true;
    this->destroyable = this->model->checkAnimationName("death");
    this->movable = this->model->checkAnimationName("move");
    this->destroyed = false;
    this->hitCooldown = 0.f;
    this->hitVibrationDuration = 0.f;
    this->hitParticlesGenerated = false;
    this->itemGenerated = false;
    this->sign = nullptr;
    this->animationDefault = "stand";

    this->shadow = nullptr;

    if (this->model->data.shadow)
    {
        this->shadow = new sf::CircleShape(0.f);
        this->shadow->setFillColor(sf::Color(0, 0, 0, 64));
        this->shadow->setRadius(this->model->sprite->getGlobalBounds().width * this->model->data.shadowScale);
        this->shadow->setScale(0.5f, 0.25f);
    }

    if (this->model->data.sign != "" && this->model->manager->language->getField("SIGNS", this->model->data.sign) != "" && this->model->manager->language->getField("SIGNS", this->model->data.sign) != this->model->data.sign)
    {
        this->sign = new sf::Text;
        this->sign->setString(this->model->manager->language->getFieldW("SIGNS", this->model->data.sign));
        this->sign->setCharacterSize(this->model->manager->fontSizeLarge);
        this->sign->setFillColor(sf::Color::Cyan);
        this->sign->setFont(*this->model->manager->font);
        this->sign->setPosition(sf::Vector2f(this->model->getPosition(PositionRegion::prDefault).x, this->model->getPosition(PositionRegion::prBottom).y));
    }

    this->originalOrigin = this->model->sprite->getOrigin();

    if (this->model->data.propGeneration != "")
    { 
        Prop* prop = new Prop(this->model->data.propGeneration, position, manager, this->model->variationValue);
        prop->variable = "";
        prop->destructible = false;
        prop->deathAllowed = false;
        manager->addProp(*prop);
    }
}

Environment::~Environment()
{
    this->model->manager->log->append("Destroying environment...");

    if (this->shadow)
        delete this->shadow;
    if (this->sign)
        delete this->sign;

    delete this->model;
}

bool Environment::generateItemDropsHit()
{
    if (this->itemGenerated || !this->model->data.hitDrop)
        return false;

    for (auto& itemDrop : this->model->manager->itemDropListEnvironmentHit)
        if (MathLib::checkProbabilityPercentage(itemDrop.chance))
        {
            Item* item = new Item("items/" + itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())),
                this->model->getPosition(PositionRegion::prCenter),
                this->model->manager);

            item->setBounce();
            this->model->manager->addItem(*item);
        }

    this->itemGenerated = true;
    return true;
}

bool Environment::generateItemDrops()
{
    if (this->itemGenerated || !this->model->data.itemDrop)
        return false;

    for (auto & itemDrop : this->model->manager->itemDropListEnvironment)
        if (MathLib::checkProbabilityPercentage(itemDrop.chance))
        {
            Item* item = new Item("items/" + itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())),
                                  this->model->getPosition(PositionRegion::prCenter),
                                  this->model->manager);

            item->setBounce();
            this->model->manager->addItem(*item);
        }

    this->itemGenerated = true;
    return true;
}

bool Environment::update(float timer)
{
    if (timer < 0.f)
        return false;

    this->hitCooldown = this->hitCooldown > 0.f ? this->hitCooldown - timer : 0.f;
    std::string animation = this->animationDefault;

    this->checkDestroyOrHit();
    
    if (!this->alive && this->destroyable)
    {
        if (!this->destroyed && this->model->manager->globalSettings.deathParticle)
        {
            this->destroyed = true;

            sfxlib::add(this->model->manager,
                        this->model->filename,
                        "",
                        this->model->getPosition(PositionRegion::prCenter),
                        "death",
                        0.f,
                        1.f,
                        0.f,
                        false,
                        false,
                        nullptr,
                        true,
                        true,
                        true,
                        "",
                        false);

            this->model->colorCurrent = sf::Color(0, 0, 0, 0);
            this->model->colorOriginal = sf::Color(0, 0, 0, 0);
            this->model->colorChangeTrigger(sf::Color(0, 0, 0, 0));

            this->generateItemDrops();
        }
        else if (!this->destroyed)
        {
            this->destroyed = true;
            this->generateItemDrops();
        }
        animation = "death";
    }

    if (this->hitVibrationDuration > 0.f)
    {
        if (!this->hitParticlesGenerated && this->model->data.hitParticleTexture != "")
        {
            this->hitParticlesGenerated = true;

            bool foundVariationException = false;
            for (auto& variationIndex : this->model->data.hitVariantsException)
                if (variationIndex == this->model->variationValue)
                {
                    foundVariationException = true;
                    break;
                }
            
            if (!foundVariationException)
            {
                this->generateItemDropsHit();

                this->model->manager->playSound(this->model->data.hitParticleSound);

                for (int index = 0; index < this->model->data.hitParticleCount; index++)
                {
                    sf::Vector2f positionParticle = this->model->getPosition(PositionRegion::prCenter);

                    positionParticle = sf::Vector2f(this->model->data.hitTextureOrigin.x == -1.f ? 
                                                        positionParticle.x + this->model->data.hitTexturePosition.x + MathLib::getRandomNumber(-this->model->data.hitParticleRadius, this->model->data.hitParticleRadius) :
                                                        positionParticle.x + this->model->data.hitTexturePosition.x,
                                                    this->model->data.hitTextureOrigin.y == -1.f ? 
                                                        positionParticle.y + this->model->data.hitTexturePosition.y + MathLib::getRandomNumber(-this->model->data.hitParticleRadius, this->model->data.hitParticleRadius) :
                                                        positionParticle.y + this->model->data.hitTexturePosition.y);

                    SpecialEffect *sfx = sfxlib::add(this->model->manager,
                                                     this->model->data.hitParticleTexture,
                                                     "",
                                                     positionParticle,
                                                     "stand",
                                                     0.f,
                                                     1.f,
                                                     0.f,
                                                     false,
                                                     false,
                                                     nullptr,
                                                     true,
                                                     true,
                                                     true,
                                                     "",
                                                     false);
                    if (sfx && this->model->data.hitVibrationMovementSpeed > 0.f && this->model->data.hitVibrationDistance > 0.f)
                        sfx->movePoint(MathLib::getPointRandom(positionParticle, this->model->data.hitVibrationDistance, this->model->data.hitVibrationDistance), this->model->data.hitVibrationMovementSpeed);

                    sfx = nullptr;
                }
            }
                
        }

        this->hitVibrationDuration -= timer;

        if (this->hitVibrationDuration >= this->model->data.hitVibrationDuration * 0.5f)
            this->model->sprite->setOrigin(sf::Vector2f(this->model->sprite->getOrigin().x, this->model->sprite->getOrigin().y + this->model->data.hitVibrationSpeed));
        else
            this->model->sprite->setOrigin(sf::Vector2f(this->model->sprite->getOrigin().x, this->model->sprite->getOrigin().y - this->model->data.hitVibrationSpeed));

        if (this->hitVibrationDuration <= 0.f)
            this->model->sprite->setOrigin(this->originalOrigin);           
    }

    if (this->checkMove())
        animation = "move";

    this->model->playAnimation(animation, 0.f, timer);

    if (this->shadow)
        this->shadow->setPosition(sf::Vector2f(this->model->getPosition(PositionRegion::prDefault).x + this->model->sprite->getGlobalBounds().width * (0.22f + this->model->data.shadowPosition.x),
                                               this->model->getPosition(PositionRegion::prDefault).y + this->model->sprite->getGlobalBounds().height * (0.8f + this->model->data.shadowPosition.y)));

    return true;
}

bool Environment::checkDestroyOrHit()
{
    if (!this->alive || (!this->destroyable && this->model->data.hitCooldown <= 0.f))
        return false;

    for (auto& missile : this->model->manager->missiles)
        if (missile->data.environmentsDestroy && missile->model->sprite->getGlobalBounds().intersects(this->model->sprite->getGlobalBounds()))
        {
            if (this->destroyable)
                this->alive = false;
            else if (this->model->data.hitCooldown > 0.f && this->hitCooldown <= 0.f)
            {
                this->hitParticlesGenerated = false;
                this->hitCooldown = this->model->data.hitCooldown;
                this->hitVibrationDuration = this->model->data.hitVibrationDuration;
            } 
            return true;
            break;
        }

    return false;
}

bool Environment::checkMove()
{
    if (!this->alive || (!this->movable && !this->model->data.camouflage))
        return false;

    for (auto& unit: this->model->manager->units)
        if (!unit->terrainImmune && this->model->sprite->getGlobalBounds().intersects(unit->collisionBounds))
        {
            if (this->model->data.camouflage)
            {
                unit->camouflage = 5.f;
                if (!unit->camouflageDetected)
                    unit->setInvisibility(true, 0.1f);
            }
                
            return this->movable;
        }      

    return false;
}
