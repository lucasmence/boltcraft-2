#include "specialEffect.hpp"
#include "../manager.hpp"
#include "../unit/unit.hpp"
#include "../library/mathLib.hpp"

SpecialEffect::SpecialEffect(Manager *manager, bool limitedTime, bool deathAllowed, SpecialEffectType type, SpecialEffectRegion region)
{
    this->type = type;
    this->model = nullptr;
    this->shape = nullptr;
    switch (type)
    {
        case SpecialEffectType::setModel:
        {
            this->model = new Model(manager);
            break;
        }
    }
    this->active = true;
    this->behind = false;
    this->setName("specialEffect");
    this->setType(4);
    this->limitedTime = limitedTime;
    this->timeLimitMax = 0.f;
    this->timeLimit = 0.f;
    this->timeLimitMaxDeath = 0.f;
    this->scale = 1.f;
    this->manager = manager;
    this->useTarget = false;
    this->animation = "stand";
    this->fade = false;
    this->simpleFade = false;
    this->target = nullptr;
    this->position = "";
    this->deathAnimation = false;
    this->deathTriggered = false;
    this->deathAllowed = deathAllowed;
    this->unitBegin = nullptr;
    this->unitEnd = nullptr;
    this->isBeam = false;
    this->beamAngleCalculated = false;
    this->hudCanvas = false;
    this->autoScale = true;
    this->growth = false;
    this->busy = false;
    this->textureRepeat = false;
    this->mimicTarget = false;
    this->hudBinded = false;
    this->propertyType = SpecialEffectProperty::sepNone;
    this->angle = 0.f;
    this->fadeSpeed = 2.5f;
    this->fadeTime = 0.f;
    this->originalScale = 1.f;
    this->growthTime = 0.f;
    this->growthSize = sf::Vector2f(0.f, 0.f);
    this->region = region;
    this->light.setIntensity(0.0f);
    this->light.setColor(sf::Color(255, 255, 255, 255));
    this->light.setRange(0.f);

    this->movement = new Movement();
    this->movement->manager = this->manager;
    this->movement->setMovementSpeed(0.f);
    this->movement->setInfiniteMove(true);
    this->movement->usePath = false;
}

SpecialEffect::~SpecialEffect()
{
    this->manager->log->append("Destroying Special Effect...");

    if (this->model != nullptr)
        delete this->model;
    if (this->shape != nullptr)
        delete this->shape;

    delete this->movement;
}

bool SpecialEffect::load(std::string texturename, sf::Vector2f position)
{
    if (this->model == nullptr)
        return false;

    this->model->load(texturename, position);
    if (this->limitedTime)
        this->checkDeathAnimation();

    this->originalScale = this->model->sprite->getScale().x;
    this->autoScale = this->model->data.autoScale;
    
    return true;
}

bool SpecialEffect::checkDeathAnimation()
{
    if (!this->deathAllowed || this->animation == "death" || this->model == nullptr)
        return false;

    this->busy = true;

    for (auto& animation : this->model->animations)
        if (!this->deathAnimation && animation->animationName == "death")
            this->deathAnimation = true;

    this->busy = false;
    return this->updateDeathLimitTimeMax();
}
bool SpecialEffect::updateDeathLimitTimeMax()
{
    if (!this->deathAnimation || this->model == nullptr)
        return false;
    this->timeLimitMaxDeath = this->model->getAnimationTime("death");
    this->timeLimitMax += this->timeLimitMaxDeath;
    return true;
}

bool SpecialEffect::updateModel(float timer)
{
    if (this->model == nullptr)
        return false;

    if ((this->timeLimitMax == 0.f || (this->timeLimitMax == this->timeLimitMaxDeath && this->deathAnimation)) && this->limitedTime)
        this->timeLimitMax += this->model->getAnimationTime();

    if (this->movement->getMoving() && this->model->sprite)
        this->movement->moveLoop(this->model->sprite);

    this->model->updateParticles(timer);
    
    this->moveShape();

    if (this->isBeam && this->model->sprite)
    {
        if (this->unitBegin != nullptr)
            this->positionBegin = this->unitBegin->model->getPosition(PositionRegion::prCenter);
        if (this->unitEnd != nullptr)
            this->positionEnd = this->unitEnd->model->getPosition(PositionRegion::prCenter);

        float beamAngle = this->movement->calculateAngle(this->positionBegin, this->positionEnd);
        float beamDistance = this->movement->getDistance(this->positionBegin, this->positionEnd);

        sf::Vector2f beamSpeed(1.f * cos(beamAngle * M_PI / 180 * -1), 1.f * sin(beamAngle * M_PI / 180 * -1));
        sf::Vector2f rangePoint(this->positionBegin);

        rangePoint.x += beamSpeed.x;
        rangePoint.y += beamSpeed.y;

        this->model->sprite->setPosition(rangePoint);
        this->model->sprite->setRotation(beamAngle * -1);

        if (!this->beamAngleCalculated)
        {
            this->beamAngleCalculated = true;
            if (this->textureRepeat)
                this->model->sprite->setOrigin(sf::Vector2f(0.f, this->model->texture->getSize().y * this->scale / 2.f));
            else
                this->model->sprite->setOrigin(sf::Vector2f(0.f, (this->model->textureRectOriginal.height * this->scale) / 2.f));
        }

        if (this->textureRepeat)
            this->model->sprite->setTextureRect(sf::IntRect(0.f, 0.f, beamDistance, this->model->texture->getSize().y * this->scale));
        else
            this->model->sprite->setScale((beamDistance / this->model->textureRectOriginal.width), this->scale);
    }
    else if (this->target != nullptr && this->target->model != nullptr && this->model->sprite)
    {
        float scaleValue = this->originalScale;
        
        if (this->autoScale)
            scaleValue *= MathLib::alwaysPositive(this->target->model->sprite->getScale().x);

        this->model->sprite->setScale(sf::Vector2f(scaleValue, scaleValue));
        
        switch (this->region)
        {
            case SpecialEffectRegion::serDefault:
            {
                if (this->position == "")
                    this->model->sprite->setPosition(this->target->model->getPosition(PositionRegion::prDefault));
                else
                    this->model->sprite->setPosition(this->target->model->getPositionBody(this->position, PositionRegion::prDefault));
                break;
            }

            case SpecialEffectRegion::serCenter:
            {
                if (this->position == "")
                    this->model->sprite->setPosition(this->target->model->getPosition(PositionRegion::prCenter));
                else
                    this->model->sprite->setPosition(this->target->model->getPositionBody(this->position, PositionRegion::prCenter));

                this->model->sprite->move(-this->model->sprite->getGlobalBounds().width / 2.f,
                                          -this->model->sprite->getGlobalBounds().height / 2.f);
                break;
            }

            case SpecialEffectRegion::serCenterOrigin:
            {
                if (this->position == "")
                    this->model->sprite->setPosition(this->target->model->getPosition(PositionRegion::prCenter));
                else
                    this->model->sprite->setPosition(this->target->model->getPositionBody(this->position, PositionRegion::prCenter));

                break;
            }
        }

    }

    if (this->limitedTime && this->timeLimit >= (this->timeLimitMax - this->timeLimitMaxDeath) && this->deathAnimation && !this->deathTriggered)
    {
        this->animation = "death";
        this->deathTriggered = true;
    }

    if (this->model->sprite)
        if (this->mimicTarget)
        {
            if (this->target && this->active)
                this->model->playAnimation(this->target->model->currentAnimation->animationName, this->target->movement->getAngle(), timer);
            else
            {
                this->model->playAnimation("death", this->angle, timer, true);
                this->model->sprite->setColor(sf::Color(0, 0, 0, 0));
            }
        }            
        else
            this->model->playAnimation(this->animation, this->angle, timer);

    if (this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic)
        return true;

    if (this->limitedTime)
    {
        if (!this->fade && this->fadeTime > 0.f)
        {
            this->fadeTime -= timer;
            this->fade = this->fadeTime <= 0.f ? true : false;
        }

        if (this->fade)
        {
            if (!this->simpleFade)
            {
                if (this->model->sprite)
                    this->model->sprite->setPosition(this->model->sprite->getPosition().x, this->model->sprite->getPosition().y - 0.4f);
                if (this->shape)
                    this->shape->setPosition(this->shape->getPosition().x, this->shape->getPosition().y - 0.4f);
            }

            if (this->model->sprite)
                this->model->colorChangeTrigger(sf::Color(this->model->sprite->getColor().r,
                    this->model->sprite->getColor().g,
                    this->model->sprite->getColor().b,
                    int(this->model->sprite->getColor().a - this->fadeSpeed <= 0.f ? 0 : this->model->sprite->getColor().a - this->fadeSpeed)));

            if (this->shape)
                this->shape->setFillColor(sf::Color(this->shape->getFillColor().r,
                                                    this->shape->getFillColor().g,
                                                    this->shape->getFillColor().b,
                                                    int(this->shape->getFillColor().a) - this->fadeSpeed < 0 ? 0 : int(this->shape->getFillColor().a) - this->fadeSpeed));


            if (this->light.getRange() > 0.f)
                this->light.setColor(sf::Color(this->light.getColor().r,
                    this->light.getColor().g,
                    this->light.getColor().b,
                    int(this->light.getColor().a) - this->fadeSpeed < 0 ? 0 : int(this->light.getColor().a) - this->fadeSpeed));
        }
      
        this->timeLimit += timer;
        this->active = (this->timeLimitMax > this->timeLimit);
    }

    if (this->hudCanvas)
    {
        if (this->model->sprite)
            this->model->sprite->setPosition(this->manager->viewPosition.x + this->positionBegin.x,
                                             this->manager->view->getSize().y + this->manager->viewPosition.y - this->positionBegin.y);

        if (this->shape)
            this->shape->setPosition(this->manager->viewPosition.x + this->positionBegin.x,
                                     this->manager->view->getSize().y + this->manager->viewPosition.y - this->positionBegin.y);
    }
        

    return true;
}

bool SpecialEffect::updateShape(float timer)
{
    if (this->shape == nullptr)
        return false;

    if (this->growth && (this->growthSize.x > 0.f || this->growthSize.y > 0.f) && this->growthTime > 0.f)
    {
        if (dynamic_cast<sf::CircleShape*>(this->shape))
        {
            dynamic_cast<sf::CircleShape*>(this->shape)->setRadius(dynamic_cast<sf::CircleShape*>(this->shape)->getRadius() + (this->growthSize.x * timer / this->growthTime));
            this->shape->setOrigin(dynamic_cast<sf::CircleShape*>(this->shape)->getRadius(), dynamic_cast<sf::CircleShape*>(this->shape)->getRadius());
        }
            
        else if (dynamic_cast<sf::RectangleShape*>(this->shape))
        {
            dynamic_cast<sf::RectangleShape*>(this->shape)->setSize(sf::Vector2f(
                                                            dynamic_cast<sf::RectangleShape*>(this->shape)->getSize().x + (this->growthSize.x * timer / this->growthTime), 
                                                            dynamic_cast<sf::RectangleShape*>(this->shape)->getSize().y + (this->growthSize.y * timer / this->growthTime)));
            this->shape->setOrigin(0.f, dynamic_cast<sf::RectangleShape*>(this->shape)->getSize().y / 2.f);
        }
            
    }
    
    if (this->limitedTime)
    {
        if (this->fade)
            this->shape->setFillColor(sf::Color(this->shape->getFillColor().r,
                                                this->shape->getFillColor().g,
                                                this->shape->getFillColor().b,
                                                int(this->shape->getFillColor().a) - this->fadeSpeed < 0 ? 0 : int(this->shape->getFillColor().a) - this->fadeSpeed));

        this->timeLimit += timer;
        this->active = (this->timeLimitMax > this->timeLimit);
    }

    if (this->hudCanvas)
        this->shape->setPosition(this->manager->viewPosition.x + this->positionBegin.x,
                                 this->manager->view->getSize().y + this->manager->viewPosition.y - this->positionBegin.y);

    return true;
}

bool SpecialEffect::update(float timer)
{
    if (timer >= 0.f)
    {
        this->updateModel(timer);
        this->updateShape(timer);
    }

    return true;
}

bool SpecialEffect::setAngle(float angle)
{
    this->model->sprite->setRotation(angle * -1);
    return true;
}

bool SpecialEffect::setTarget(Unit *unit)
{
    if (!unit)
        return false;

    this->useTarget = true;
    this->target = unit;
    return true;
}

bool SpecialEffect::movePoint(sf::Vector2f position, float speed)
{
    if (speed <= 0.f)
        return false;

    this->movement->setMovementSpeed(speed / 100.f);
    this->movement->setPointMissile(this->model->sprite, this->model->getPosition(PositionRegion::prCenter), position);
    this->movement->setMoving(true);

    return true;
}

bool SpecialEffect::moveShape()
{
    if (!this->shape)
        return false;

    sf::Vector2f position = this->shape->getPosition();

    sf::Vector2f diference = sf::Vector2f(position.x - this->movement->getPoint().x, position.y - this->movement->getPoint().y);

    sf::Vector2f point = this->movement->getPoint();

    if (diference.x < 0.f)
    {
        diference.x = diference.x * -1.f;
        point.x -= (this->shape->getGlobalBounds().width / 2.f);
    }
    else
        point.x -= (this->shape->getGlobalBounds().width / 2.f);

    if (diference.y < 0.f)
    {
        diference.y = diference.y * -1.f;
        point.y -= (this->shape->getGlobalBounds().height / 2.f);
    }
    else
        point.y -= (this->shape->getGlobalBounds().height / 2.f);

    diference = sf::Vector2f(this->shape->getPosition().x - point.x, this->shape->getPosition().y - point.y);

    if (diference.x < 0.f)
        diference.x = diference.x * -1.f;

    if (diference.y < 0.f)
        diference.y = diference.y * -1.f;

    float speed = this->movement->getMovementSpeedTotal();

    if (speed < 0.f)
        speed = 0.f;

    sf::Vector2f movementValue = sf::Vector2f(speed, speed);

    float distance = sqrt((diference.y * diference.y) + (diference.x * diference.x));

    sf::Vector2f movement(this->shape->getPosition().x - point.x, this->shape->getPosition().y - point.y);
    sf::Vector2f direction(movement.x / distance, movement.y / distance);
    sf::Vector2f movementStep = direction * speed * -1.f;

    sf::Vector2f positionInitial = this->shape->getPosition();

    this->shape->move(movementStep);

    return true;
}

sf::Vector2f SpecialEffect::getPosition(PositionRegion positionRegion)
{
    if (this->model)
        if (this->model->sprite)
            return this->model->getPosition(positionRegion);

    if (this->shape)
        return sf::Vector2f(this->shape->getPosition().x + this->shape->getGlobalBounds().width / 2.f,
                            this->shape->getPosition().y + this->shape->getGlobalBounds().height / 2.f);;

    return sf::Vector2f(0.f, 0.f);
}

