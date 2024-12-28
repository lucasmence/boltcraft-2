#include "missile.hpp"
#include "buff.hpp"
#include "abilityActive.hpp"
#include "../manager.hpp"
#include "../world/prop.hpp"
#include "../library/mathLib.hpp"
#include "../library/sfxLib.hpp"
#include "../external/SimpleCollisionDetection/Collision.h"

Missile::Missile(missiles::MissileData data, sf::Vector2f position, Unit* owner, std::string origin)
{
    missiles::updateAttributes(this->data, owner->stats);
    this->data = data;

    this->unitBeam = owner;
    if (this->data.casterPositionSpawn)
        position = owner->model->getPosition(PositionRegion::prCenter);
    else if (this->data.target != nullptr)
        this->unitBeam = this->data.target;

    this->unitTarget = nullptr;
    this->unitOrbit = nullptr;

    if (this->data.ownerTexture)
        this->data.texture = owner->model->filename;

    this->modelExtra.clear();

    Model *model = new Model(owner->manager);
    this->model = model;
    this->model->load(this->data.texture, position);
    this->model->colorChangeTrigger(this->data.color);
    this->model->sprite->setScale(this->data.scale, this->data.scale);
    this->model->data.motionTrail = (this->data.motionTrail && this->model->data.motionTrailFrequency > 0.f);
    this->model->motionTrailInitialTimer = 0.f;
    this->model->motionTrailCinematic = false;

    for (auto& textureIndex : this->data.textureExtra)
    {
        Model* modelIndex = new Model(owner->manager);
        modelIndex->load(textureIndex, position);
        modelIndex->colorChangeTrigger(this->data.color);
        modelIndex->sprite->setScale(this->data.scale, this->data.scale);
        this->modelExtra.emplace_back(modelIndex);
    }

    Movement *movement = new Movement();
    this->movement = movement;
    this->movement->manager = owner->manager;
    this->movement->setMovementSpeed(this->data.speed);
    this->movement->setInfiniteMove(true);
    this->movement->usePath = false;
    this->movement->movementType = this->data.movementType;

    switch (this->data.movementType)
    {
        case (MovementType::mtCircular):
        {
            this->movement->circularProperties.angle = owner->movement->getAngle();
            this->movement->circularProperties.initialPosition = position;
            this->movement->circularProperties.radius = this->data.radius;
            this->movement->circularProperties.speed = this->data.speed;

            break;
        }
    }

    this->centralize();

    this->setName("missile");
    this->setType(4);
    this->owner = owner;
    this->ownerOriginal = owner;
    this->origin = origin;
    
    this->temporary = !this->data.returnToCasterInstant;
    this->initialPosition = position;
    this->finalPosition = position;
    this->finalPositionAbility = position;

    this->boomerangReturning = false;
    this->group = 0;
    this->beamGenerated = 0;
    this->standing = false;
    this->beamAngleCalculate = false;
    this->propCollided = false;
    this->particleRange = 0.f;
    this->particleFrequency = 0.f;
    this->beamAngle = 0.f;
    this->trailRange = 0.f;
    this->trailFrequency = 0.f;
    this->abilityRecastDelay = 0.f;
    this->homingDelay = 0.f;
    this->shaderFrequency = 0.f;
    this->particlesFrequencyTime = 0.f;
    this->targetsHit = 0;
    this->deathAnimation = false;
    this->checkTargetExceptions = false;
    this->abilityActive = true;
    this->distanceCalculated = false;
    this->collidedUnitsGroup = nullptr; 
    this->collidedUnits.clear();
    this->priorityUnits.clear();
    this->buffs.clear();
    this->buffsBoomerang.clear();
    this->abilities.clear();

    this->damageOriginal = this->data.damage;
    this->damageTotal = 0.f;
    this->energyCost = 0.f;
    this->delayBoomerangTime = 0.f;
    this->abilityRecastLoopTimer = 0.f;
    this->initialAngle = -1.f;
    this->initialHomingAngle = -1.f;
    this->ghostTime = 0.1f;

    this->bounceTimes = 0;
    this->bounceWallTrigger = false;
    this->bounceWallCount = 0;
    this->previousPosition.clear();
    this->previousPosition.emplace_back(this->model->getPosition(PositionRegion::prDefault));

    this->returnToCasterActive = false;
    this->abilityParent = nullptr;
    this->abilityOwner = nullptr;

    this->buffExceptList.clear();
    this->abilityTriggerKill.clear();
    this->prop = nullptr;
    this->unitBeamTarget = nullptr;
    this->jumpToggle = false;
    this->bounceWallAvailable = true;

    bool useTrail = this->data.trail;
    this->data.trail = false;

    for (auto &animation : this->model->animations)
    {
        if (this->particleFrequency == 0.f && animation->animationName == "particle")
            this->particleFrequency = animation->frequency;

        if (!this->deathAnimation && animation->animationName == "death" && !this->data.ownerTexture)
            this->deathAnimation = true;

        if (useTrail && !this->data.trail && animation->animationName == "trail")
        {
            this->data.trail = true;
            this->trailFrequency = animation->frequency;
        }
            
    }

    if (this->data.circularLockUnit && this->data.movementType == MovementType::mtLinear)
        this->model->sprite->setOrigin(this->model->sprite->getGlobalBounds().width / 2.f, this->model->sprite->getGlobalBounds().height / 2.f);

    this->sfxChain = nullptr;
    this->sfxHomingTarget = nullptr;

    this->actionBeamReset();
    this->behaviorInitialWallCollision();
}

Missile::~Missile()
{
    this->movement->manager->log->append("Destroying Missile...");

    this->boomerangReturning = false;
    this->standing = false;

    delete this->model;
    delete this->movement;

    if (this->sfxChain)
        this->sfxChain->active = false;

    if (this->sfxHomingTarget)
        this->sfxHomingTarget->active = false;
    
    for (auto& modelIndex : this->modelExtra)
        delete modelIndex;

    this->modelExtra.clear();
    this->collidedUnits.clear();
    this->buffs.clear();
    this->buffsBoomerang.clear();
    this->prop = nullptr;
    this->collisionEnabled = true;

    if (this->abilityParent != nullptr)
    {
        this->abilityParent->objectChild = nullptr;
        this->abilityParent->objectChildCollided = (this->data.propCollide && this->range < this->data.range);
        this->abilityParent->childObjectDestroyed(this);
        this->abilityParent = nullptr;
    }

    for (auto &skill : this->owner->manager->abilities)
        if (typeid(*skill) == typeid(Buff))
        {
            Buff *skillType;
            skillType = dynamic_cast<Buff*>(skill);
            for (auto &session : skillType->sessions)
                if (session->missile == this)
                    session->missile = nullptr;
        }  
}

bool Missile::castShaders(float timer)
{
    if (this->data.shaders.shape == missiles::ShaderShape::sfNone)
        return false;

    if (this->shaderFrequency < this->data.shaders.frequency)
    {
        this->shaderFrequency += timer;
        return false;
    }

    this->shaderFrequency = 0.f;
        
    int size = MathLib::getRandomNumber(this->data.shaders.size.x, this->data.shaders.size.y);

    SpecialEffect* specialEffect = new SpecialEffect(this->owner->manager);

    specialEffect->limitedTime = true;
    specialEffect->fade = false;
    specialEffect->simpleFade = true;
    specialEffect->timeLimitMax = MathLib::getRandomNumberFloat(this->data.shaders.time.x, this->data.shaders.time.y);
    specialEffect->fadeTime = MathLib::getRandomNumberFloat(this->data.shaders.fadeTime.x, this->data.shaders.fadeTime.y);
    specialEffect->movement->setMovementSpeed(MathLib::getRandomNumber(this->data.shaders.speed.x, this->data.shaders.speed.y) / 100.f);
    specialEffect->movePoint(MathLib::getPoint(this->model->getPosition(PositionRegion::prDefault), MathLib::getAngleRandom(), 1024.f), 
                             MathLib::getRandomNumber(this->data.shaders.speed.x, this->data.shaders.speed.y));
    
    if (this->data.shaders.shape == missiles::ShaderShape::sfCircle)
        specialEffect->shape = new sf::CircleShape(size);
    else
        specialEffect->shape = new sf::RectangleShape(sf::Vector2f(size, size));

    specialEffect->shape->setPosition(this->model->getPosition(PositionRegion::prDefault));

    specialEffect->shape->setFillColor(sf::Color(
        MathLib::getRandomNumber(this->data.shaders.color[0].x, this->data.shaders.color[0].y),
        MathLib::getRandomNumber(this->data.shaders.color[1].x, this->data.shaders.color[1].y),
        MathLib::getRandomNumber(this->data.shaders.color[2].x, this->data.shaders.color[2].y),
        MathLib::getRandomNumber(this->data.shaders.color[3].x, this->data.shaders.color[3].y)));

    specialEffect->light.setIntensity(0.33f);
    specialEffect->light.setColor(specialEffect->shape->getFillColor());
    specialEffect->light.setRange(MathLib::getRandomNumberFloat(this->data.shaders.radius.x, this->data.shaders.radius.y));

    specialEffect->fadeSpeed = 10.f;
    
    this->owner->manager->addSpecialEffect(*specialEffect);

    return true;
}

bool Missile::castSfxParticles(std::string texture)
{
    std::string animation = "particle";
    
    if (texture != this->data.texture)
        animation = "stand";

    SpecialEffect* specialEffect = new SpecialEffect(this->owner->manager, true, false);
    specialEffect->animation = animation;
    specialEffect->load(texture, this->model->getPosition(PositionRegion::prDefault));
    this->owner->manager->addSpecialEffect(*specialEffect);
    specialEffect->model->sprite->setScale(this->model->sprite->getScale());
    specialEffect->model->moveCenter();
    specialEffect->model->colorChangeTrigger(this->model->sprite->getColor());
    specialEffect->propertyType = SpecialEffectProperty::sepParticles;
    specialEffect->timeLimitMax = specialEffect->model->getAnimationTime(animation);
    specialEffect->model->light.setRange(0);
    
    if (this->data.flipParticles)
        specialEffect->angle = this->movement->getAngle();

    specialEffect->model->sprite->setRotation(this->model->sprite->getRotation());
    specialEffect->model->sprite->setOrigin(sf::Vector2f(specialEffect->model->sprite->getOrigin().x + data.particlesOrigin.x * this->model->sprite->getGlobalBounds().width,
                                                            specialEffect->model->sprite->getOrigin().y + data.particlesOrigin.y * this->model->sprite->getGlobalBounds().height));

    if (data.particlesOrigin.x == 0.f && data.particlesOrigin.y == 0.f && data.useParticlesOrigin)
        specialEffect->model->sprite->setOrigin(sf::Vector2f(specialEffect->model->sprite->getOrigin().x + this->model->sprite->getOrigin().x,
                                                             specialEffect->model->sprite->getOrigin().y + this->model->sprite->getOrigin().y));


    if (this->data.useParticlesCenter)
        specialEffect->model->sprite->setOrigin(sf::Vector2f(0.f,
                                                             specialEffect->model->sprite->getOrigin().y + this->model->sprite->getOrigin().y));
    return true;
}

bool Missile::reloadBeamPosition()
{
    if (this->data.type != missiles::MissileType::mtBeam)
        return false;

    if (!this->data.casterPositionSpawn && this->data.target != nullptr)
        this->unitBeam = this->data.target;

    return true;
}

bool Missile::actionBeamReset()
{
    if (!this->checkBeam())
        return false;

    this->model->sprite->setScale(0.f, this->data.scale);
    this->unitBeamTarget = nullptr;
    this->beamAngleCalculate = false;
    return true;
}
bool Missile::actionBeamTarget(Unit *unit, sf::Vector2f position)
{
    if (!this->checkBeam())
        return false;

    this->actionGenerateBeamSfx(this->unitBeam, this->unitBeamTarget);

    this->actionBeamReset();
    this->unitBeam = unit;
    if (this->unitBeam != nullptr)
        this->beamPosition = this->unitBeam->model->getPosition(PositionRegion::prCenter);
    else
        this->beamPosition = this->beamPositionTarget;
    this->finalPosition = position;

    return true;
}

bool Missile::checkBeam()
{
    return this->data.type == missiles::MissileType::mtBeam;
}

bool Missile::update(float timer)
{
    if (timer >= 0.f && this->alive)
    {
        this->model->playAnimation("stand", 0, timer);
        for (auto& modelIndex : this->modelExtra)
        {
            modelIndex->playAnimation("stand", 0, timer);
            
            modelIndex->sprite->setOrigin(sf::Vector2f(modelIndex->sprite->getGlobalBounds().width * 0.5f,
                                                       modelIndex->sprite->getGlobalBounds().height * 0.5f));

            modelIndex->sprite->setPosition(sf::Vector2f(this->model->getPosition(PositionRegion::prDefault).x,
                                                         this->model->getPosition(PositionRegion::prDefault).y));
        }

        if (this->owner->manager->currentGameEvent == CurrentGameEvent::cgeCinematic)
            return true;

        this->behaviorMovement(timer);
        this->behaviorAbilityLoop(timer);
        this->behaviorReturnEnd();
        this->behaviorParticles(timer);
        this->behaviorTrail();
        this->behaviorSmooth();
        this->behaviorMisc(timer);

        if (this->collisionEnabled)
        {
            if (this->data.target != nullptr)
            {
                if (this->checkTarget(this->data.target))
                    this->actionDealDamage(this->data.target);
                this->data.target = nullptr;
            }
            else    
                for (auto &unit : this->owner->manager->units)
                    if (this->checkTarget(unit))
                        this->actionDealDamage(unit);

            this->behaviorDeflect();
            this->behaviorBounceWall();
        }

        this->behaviorReturnBegin(timer);
        this->checkAlive();
        this->behaviorBeam();
    }

    return true;
}
bool Missile::behaviorBeam()
{
    if (!this->checkBeam())
        return false;

    if (!this->checkTargetAlive(this->unitBeamTarget))
        this->unitBeamTarget = nullptr;

    return true;
}

SpecialEffect* Missile::actionGenerateBeamSfx(Unit* unitBegin, Unit* unitEnd)
{
    if ((!this->checkBeam() && this->data.textureChain == "") || (this->data.castAbilityPropOnly && unitEnd) || this->data.durationBeam <= 0.f)
        return nullptr;

    if (unitEnd && this->beamGenerated >= this->data.beamBindLimit && this->data.beamBindLimit != 0)
        return nullptr;
    
    std::string texture = this->data.texture;
    if (this->data.textureChain != "")
        texture = this->data.textureChain;

    SpecialEffect* specialEffect = nullptr;
    specialEffect = new SpecialEffect(this->owner->manager, true, false);
    specialEffect->propertyType = SpecialEffectProperty::sepCombat;
    specialEffect->load(texture, this->model->getPosition(PositionRegion::prDefault));
    specialEffect->textureRepeat = this->data.textureChainRepeat;
    specialEffect->model->texture->setRepeated(this->data.textureChainRepeat);
    specialEffect->model->sprite->setTexture(*specialEffect->model->texture);
    specialEffect->model->colorChangeTrigger(this->model->sprite->getColor());
    specialEffect->unitBegin = unitBegin;
    specialEffect->unitEnd = unitEnd;
    specialEffect->positionBegin = this->beamPosition;
    specialEffect->positionEnd = this->beamPositionTarget;
    specialEffect->scale = this->data.scale;
    specialEffect->isBeam = true;
    specialEffect->timeLimitMax = this->data.durationBeam; 
    this->owner->manager->addSpecialEffect(*specialEffect);

    this->beamGenerated++;

    return specialEffect;
}

bool Missile::behaviorAbilityLoop(float timer)
{
    if (this->data.abilityRecastLoop <= 0.f)
        return false;

    if (this->data.abilityRecastDelay > 0.f && this->abilityRecastDelay < this->data.abilityRecastDelay)
    {
        this->abilityRecastDelay += timer;
        return false;
    }

    this->abilityRecastLoopTimer += timer;
    
    if (this->abilityRecastLoopTimer < this->data.abilityRecastLoop)
        return false;

    this->abilityRecastLoopTimer = 0.f;
    this->actionCastAbilities(nullptr);

    return true;
}

;
bool Missile::checkCircleReset()
{
    if (!this->data.circleResetTargets || this->movement->movementType != MovementType::mtCircular)
        return false;

    if (this->initialAngle == -1.f)
    {
        this->initialAngle = this->movement->getAngle();
        return true;
    }

    if (this->initialAngle == this->movement->getAngle())
        this->collidedUnits.clear();

    return true;
}

bool Missile::addPreviousPosition(sf::Vector2f position)
{
    this->previousPosition.emplace_back(position);
    if (this->previousPosition.size() > 5)
        this->previousPosition.pop_front();
    return true;
}

sf::Vector2f Missile::getPreviousPosition(bool first)
{
    if (first)
        return this->previousPosition.front();

    return this->previousPosition.back();
}

bool Missile::behaviorInitialWallCollision()
{
    if (!this->data.bounceWall)
        return false;

    if (this->alive && !this->data.propCollideEdge)
        for (auto& propIndex : this->owner->manager->props)
            if (this->checkCollisionDirect(propIndex->model))
            {
                this->bounceWallAvailable = false;
                return false;
            }

    this->bounceWallAvailable = true;
    return true;
}

bool Missile::behaviorMovement(float timer)
{
    if (!this->standing)
        switch (this->data.type)
        {
            case missiles::MissileType::mtProjectile:
            {
                if (this->movement->movementType == MovementType::mtCircular && this->unitOrbit)
                    this->movement->circularProperties.initialPosition = sf::Vector2f(this->unitOrbit->model->getPosition(PositionRegion::prDefault).x +
                                                                                      this->unitOrbit->model->sprite->getLocalBounds().width / 2.f,
                                                                                      this->unitOrbit->model->getPosition(PositionRegion::prDefault).y +
                                                                                      this->unitOrbit->model->sprite->getLocalBounds().height / 2.f);;

                this->addPreviousPosition(this->model->sprite->getPosition());
                this->movement->moveLoop(this->model->sprite);

                if (this->data.speedIncrease > 0.f)
                    this->movement->setMovementSpeed(this->movement->getMovementSpeed() + this->data.speedIncrease);

                this->checkCircleReset();

                if (this->data.autoRotate && !this->data.rotateOnce && this->model->currentAnimation->angleRotate <= 0.f)
                    this->model->sprite->setRotation(this->movement->getAngle() * -1);

                if (this->data.textureChain != "" && !this->sfxChain)
                    this->sfxChain = this->actionGenerateBeamSfx(this->owner, nullptr);

                if (this->sfxChain)
                {
                    this->sfxChain->timeLimit = 0.f;
                    this->sfxChain->positionEnd = this->model->getPosition(PositionRegion::prDefault);
                }    

                if (this->data.jumpSpeed > 0.f || this->data.jumpSpeedScale > 0.f)
                {          
                    float jumpSpeed = this->data.jumpSpeed + (this->data.jumpSpeedScale * this->data.range * (this->data.speed / 10.f));
                    if (this->model->sprite->getOrigin().y < jumpSpeed && !this->jumpToggle)
                        this->model->sprite->setOrigin(0.f, this->model->sprite->getOrigin().y + 6.f);
                    else if (this->model->sprite->getOrigin().y > 0.f && this->jumpToggle)
                        this->model->sprite->setOrigin(0.f, this->model->sprite->getOrigin().y - 6.f);

                    if (this->model->sprite->getOrigin().y >= jumpSpeed && !this->jumpToggle)
                        this->jumpToggle = true;
                    else if (this->model->sprite->getOrigin().y <= 0.f && this->jumpToggle)
                        this->jumpToggle = false;
                }

                if (this->data.particles && this->data.particlesFrequency > 0.f)
                {
                    this->particlesFrequencyTime += timer;
                    if (this->particlesFrequencyTime >= this->data.particlesFrequency)
                    {
                        this->particlesFrequencyTime = 0.f;
                        this->model->generateParticles(PositionRegion::prCenter, false, this->data.particlesRgba, this->data.particlesCount, this->data.particlesDuration, this->data.particlesSize);
                    }  
                }        

                break;
            }
            case missiles::MissileType::mtBeam:
            {      
                if (this->returnToCasterActive && this->data.returnToCaster)
                    this->finalPosition = this->owner->model->getPosition(PositionRegion::prCenter);

                if (this->unitBeam != nullptr)
                    this->beamPosition = this->unitBeam->model->getPosition(PositionRegion::prCenter);
                
                if (!this->beamAngleCalculate || this->returnToCasterActive)
                    this->beamAngle = this->movement->calculateAngle(this->beamPosition, this->finalPosition);

                sf::Vector2f beamSpeed(1.f * cos(this->beamAngle * M_PI / 180 * -1), 1.f * sin(this->beamAngle * M_PI / 180 * -1));
                sf::Vector2f rangePoint(this->beamPosition);

                rangePoint.x += beamSpeed.x;
                rangePoint.y += beamSpeed.y;

                this->model->sprite->setPosition(rangePoint);
                this->model->sprite->setRotation(this->beamAngle * -1);

                if (!this->beamAngleCalculate)
                {
                    this->beamAngleCalculate = true;
                    this->model->sprite->setOrigin(sf::Vector2f(0.f, this->model->sprite->getGlobalBounds().height / 2.f));
                }            

                this->model->sprite->setScale(this->movement->getMovementSpeed() / (this->model->textureRectOriginal.width * this->data.scale) + this->model->sprite->getScale().x,
                                              this->data.scale);
                break;
            }
        }

    if (this->movement->getMoving())
    {
        if (this->abilityParent != nullptr)
            this->abilityParent->objectChildLastPosition = this->model->getPosition(PositionRegion::prCenter);
        
        switch (this->data.type)
        {
            case (missiles::MissileType::mtProjectile):
            {
                if (this->data.circularLockUnit && this->data.movementType == MovementType::mtCircular)
                    this->movement->circularProperties.initialPosition = this->owner->model->getPosition(PositionRegion::prCenter);

                if (this->data.circularLockUnit && this->data.movementType == MovementType::mtLinear)
                    this->model->sprite->setPosition(this->owner->model->getPositionWeapon(this->movement->getAngle()));           

                if (this->movement->getMovementSpeed() > 0.f)
                    this->range += this->movement->getMovementSpeed();
                else
                    this->range += timer;
                break;
            }
            case (missiles::MissileType::mtBeam):
            {
                this->range = this->model->textureRectOriginal.width * this->model->sprite->getScale().x;
                break;
            }
        }    

        if ((this->boomerangReturning || this->returnToCasterActive) && (this->data.type == missiles::MissileType::mtProjectile))
            this->target(this->owner->model->getPosition(PositionRegion::prCenter));
        else if (this->unitTarget)
            this->target(unitTarget->model->getPosition(PositionRegion::prCenter), false, false);

        if (this->data.homingDelay > 0.f && !this->unitTarget)
            if (this->homingDelay < this->data.homingDelay)
                this->homingDelay += timer;
            else
                this->target(this->finalPosition, false, false);
    }

    this->alive = (this->range < this->data.range || !this->temporary);

    if (this->data.converge && !this->alive )
    {
        this->data.converge = false;
        this->alive = true;
        this->target(this->finalPositionAbility/*MathLib::getPoint(this->model->getPosition(PositionRegion::prCenter), MathLib::getAngle(this->initialPosition, this->finalPositionAbility), this->data.range * 1.2f)*/);
        this->data.range = this->data.range * 2.0f;
    }

    bool missileFailed = !(this->range < this->data.range || !this->temporary);

    if ((!this->alive && this->data.castAbilityEnd && ((this->data.castAbilityPropOnly && this->propCollided) || (!this->data.castAbilityPropOnly))) && ((!missileFailed && this->data.castAbilityEndSuccessful) || !this->data.castAbilityEndSuccessful))
        this->actionCastAbilities(nullptr);

    if (!this->alive)
        this->behaviorDeathAnimation(nullptr);

    this->collided = false;

    return true;
}

bool Missile::behaviorReturnBegin(float timer)
{
    if (!this->data.boomerang && !this->data.bounceOnUser && !this->data.returnToCaster)
        return false;

    if ((!this->alive || (this->delayBoomerangTime > 0.f && this->data.boomerang)) &&
        ((!this->boomerangReturning && this->data.boomerang) || (this->data.returnToCaster && !this->returnToCasterActive && this->damageDealt)))
    { 
        this->alive = true;
        if (this->data.boomerang)
        {
            if (this->data.delayBoomerang > 0.f && this->delayBoomerangTime < this->data.delayBoomerang)
            {
                this->standing = true;
                this->delayBoomerangTime += timer;
                this->model->data.motionTrail = false;
                return true;
            }
            else
            {
                this->model->data.motionTrail = (this->data.motionTrail && this->model->data.motionTrailFrequency > 0.f);
                this->standing = false;
            }
        }  

        this->actionBeamTarget(this->unitBeamTarget, this->owner->model->getPosition(PositionRegion::prCenter));
        this->model->sprite->setPosition(this->model->getPosition(PositionRegion::prCenter));

        if (this->data.smooth)
            this->movement->setMovementSpeedBonus(0.f);

        this->range = 0;
        this->target(this->owner->model->getPosition(PositionRegion::prCenter));

        if (this->data.boomerang)
        {
            this->collidedUnits.clear();
            this->boomerangReturning = true;
        }

        if (this->data.returnToCaster)
        {
            this->collisionEnabled = false;
            this->returnToCasterActive = true;
        }

    }

    return true;
}
bool Missile::behaviorReturnEnd()
{
    if (this->boomerangReturning || this->returnToCasterActive)
    {
        if (this->checkCollisionDirect(this->owner->model))
        {
            bool triggerWaitDeath = false;
            if (this->data.bounceOnUser && !this->data.boomerang && this->boomerangReturning)
            {      
                if (this->data.bounceRepeatTargets && this->collidedUnits.size() >= 1)
                    this->collidedUnits.clear();

                this->collided = true;
                triggerWaitDeath = (this->behaviorBounceUnit(this->owner));
                this->boomerangReturning = false;
            }
            
            if (!triggerWaitDeath)
            {
                this->behaviorDeathAnimation(this->owner);
                this->range = this->data.range;
                this->alive = false;

                if (this->returnToCasterActive)
                {
                    if (this->data.returnLifestealDamageDealt > 0.f)
                        Damage::heal(this->owner->manager,
                                     this->damageTotal * (this->data.returnLifestealDamageDealt / 100.f),
                                     owner->model->getPosition(PositionRegion::prTop),
                                     owner->getId(),
                                     owner);
                }

                if (this->data.castAbilityEnd && this->data.returnToCasterInstant)
                    this->actionCastAbilities(nullptr);
            }    
        }
        else
        {
            this->range = 0;
            this->alive = true;
        }

    }

    return true;
}
bool Missile::behaviorParticles(float timer)
{
    this->castShaders(timer);
    if (this->particleFrequency > 0.f)
        if (this->particleRange >= this->particleFrequency)
        {
            this->particleRange = 0.f;

            if (this->data.sfxExternal)
                for (auto& passive : this->owner->getPassivesList())
                    if (passive->sfxMissiles != "" && passive->available)
                        this->castSfxParticles(passive->sfxMissiles);
          
            this->castSfxParticles(this->data.texture);
        }
        else
            this->particleRange += this->movement->getMovementSpeed();

    return true;
}
bool Missile::behaviorTrail()
{
    if (this->data.trail)
        if (this->trailRange >= this->trailFrequency)
        {
            this->trailRange = 0.f;

            SpecialEffect* specialEffect = nullptr;
            specialEffect = new SpecialEffect(this->owner->manager, true, false);
            specialEffect->propertyType = SpecialEffectProperty::sepCombat;
            specialEffect->animation = "trail";
            specialEffect->load(this->data.texture, this->model->getPosition(PositionRegion::prDefault));
            this->owner->manager->addSpecialEffect(*specialEffect);
            if (this->data.type == missiles::MissileType::mtBeam)
            {
                sf::Vector2f direction = MathLib::getAngleDirection(this->movement->getAngle(), false);

                specialEffect->model->sprite->setScale(sf::Vector2f(this->model->sprite->getScale().y, this->model->sprite->getScale().y));

                specialEffect->model->sprite->setOrigin(sf::Vector2f(specialEffect->model->sprite->getGlobalBounds().width,
                                                                     specialEffect->model->sprite->getGlobalBounds().height));
              
                specialEffect->model->sprite->setPosition(sf::Vector2f(this->model->sprite->getGlobalBounds().left + 
                                                                       this->model->sprite->getGlobalBounds().width * direction.x,
                                                                       this->model->sprite->getGlobalBounds().top + 
                                                                       this->model->sprite->getGlobalBounds().height * direction.y));
            }
            else
            {
                specialEffect->model->sprite->setScale(this->model->sprite->getScale());
                specialEffect->model->moveCenter();
            } 
            specialEffect->model->colorChangeTrigger(this->model->sprite->getColor());
            specialEffect->timeLimitMax = specialEffect->model->getAnimationTime("trail");

            if (this->data.autoRotate)
                specialEffect->model->sprite->setRotation(this->movement->getAngle() * -1);
        }
        else
            this->trailRange += this->movement->getMovementSpeed();

    return true;
}
bool Missile::behaviorMisc(float timer)
{
    this->ghostTime = this->ghostTime > 0.f ? this->ghostTime - timer : 0.f;

    if (this->data.grabItems)
        for (auto& item : this->owner->manager->items)
            if (!item->picked && this->model->sprite->getGlobalBounds().intersects(item->model->sprite->getGlobalBounds()))
                item->move(this->model->getPosition(PositionRegion::prDefault));

    return true;
}
bool Missile::behaviorSmooth()
{
    if (this->data.smooth)
        if (this->range >= this->data.range * 0.65 && this->movement->getMovementSpeedBonus() == 0.f)
            this->movement->setMovementSpeedBonus(-this->movement->getMovementSpeed() * 0.50f);
    return true;
}
bool Missile::behaviorBounceUnit(Unit *unit)
{
    if (this->data.bounce && this->collided)
    {
        if (this->data.bounceReductionPercent > 0.f)
            this->data.damage = this->damageOriginal + -(this->damageOriginal * ((this->data.bounceReductionPercent * (this->bounceTimes)) / 100.f));

        if (this->data.damage < this->damageOriginal * (this->data.bounceReductionMax / 100.f))
            this->data.damage = this->damageOriginal * (this->data.bounceReductionMax / 100.f);

        if (this->bounceTimes < this->data.bounceTargets)
        {
            this->model->sprite->setPosition(unit->model->getPosition(PositionRegion::prCenter));
            bool targetAcquired = false;
            std::list<Unit*> unitListBounce;
            unitListBounce.clear();

            for (auto& unitIndex : this->owner->manager->units)

                if (!targetAcquired || (this->data.bouncePriorizeNewTargets && this->data.bounceRepeatTargets))
                    if (unitIndex->owner != this->owner->owner && unitIndex->alive &&
                        this->owner->movement->getDistance(this->model->getPosition(PositionRegion::prCenter),
                            unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->data.bounceRange)
                    {
                        bool targetFound = false;
                        for (auto& targetIndexId : this->collidedUnits)
                            if (!targetFound)
                            {
                                targetFound = (unitIndex->getId() == targetIndexId);
                                if (targetFound)
                                    break;
                            }
                                
                        targetAcquired = (!targetFound);

                        if (targetAcquired)
                        {                         
                            if (this->data.bouncePriorizeNewTargets)
                            {
                                bool priorizeUnitFound = false;
                                for (auto& targetIndexId : this->priorityUnits)
                                    if (!priorizeUnitFound && (unitIndex->getId() == targetIndexId))
                                    {
                                        priorizeUnitFound = true;
                                        break;
                                    }
                                
                                if (priorizeUnitFound)
                                    unitListBounce.emplace_back(unitIndex);
                                else
                                    unitListBounce.emplace_front(unitIndex);
                            } 
                        }
                        else
                            this->alive = false;
                    }

            if (unitListBounce.size() > 0)
            {
                this->range = 0.f;
                this->alive = true;

                this->target(unitListBounce.front()->model->getPosition(PositionRegion::prCenter));
                this->beamPosition = this->model->getPosition(PositionRegion::prCenter);
                this->actionBeamTarget(unit, unitListBounce.front()->model->getPosition(PositionRegion::prCenter));
                this->bounceTimes++;
                this->priorityUnits.emplace_back(unitListBounce.front()->getId());
            }

            this->alive = (targetAcquired);

            if (!this->alive && !this->boomerangReturning && this->data.bounceOnUser &&
                !this->data.boomerang && this->owner->movement->getDistance(this->model->getPosition(PositionRegion::prCenter), this->owner->model->getPosition(PositionRegion::prCenter)) <= this->data.bounceRange)
            {
                this->alive = true; 
                this->boomerangReturning = true;
                this->range = 0.f;
                this->bounceTimes++;
            }
                
        }
        else
            this->alive = false;

        if (this->data.rangePosHit > 0.f && this->data.bounce && !this->alive)
        {
            this->alive = true;
            this->data.wave = true;
            this->data.singleTarget = true;
            this->damageDealt = true;
            this->range = 0.f;
            this->data.range = this->data.rangePosHit;
        }
    }

    return this->alive;
}
bool Missile::behaviorBounceWall()
{
    if (this->boomerangReturning)
        return false;

    if (this->data.bounceWall)
    {
        if (this->bounceWallTrigger)
        {
            if (this->data.autoRotate)
                this->model->sprite->setRotation(this->movement->calculateAngle(this->getPreviousPosition(false),
                                                                                this->model->getPosition(PositionRegion::prDefault)) * -1);

            if (this->data.bounceWallLimit > 0)
            {
                this->bounceWallCount++;
                this->alive = (this->bounceWallCount <= this->data.bounceWallLimit);
            }

            this->bounceWallTrigger = false;
        }
    }

    if ((this->data.propCollide || (this->data.bounceWall && this->bounceWallAvailable) || this->data.propDestroy) && this->alive)
    {
        if ((this->data.propCollide || (this->data.bounceWall && this->bounceWallAvailable)) && this->alive)
            for (auto& edgeIndex : this->owner->manager->worldMap->edges)
                if (this->alive && this->checkCollisionEdge(edgeIndex.positionBegin, edgeIndex.positionEnd))
                {
                    bool collided = false;
                    if (this->ghostTime <= 0.f)
                    {
                        if (this->data.bounceWall && this->bounceWallAvailable)
                        {
                            this->bounceWallTrigger = true;

                            this->model->sprite->setPosition(this->getPreviousPosition(false));

                            sf::Vector2f point(this->getPreviousPosition(true));

                            point = MathLib::getPoint(point, MathLib::getAngle(this->getPreviousPosition(true), this->initialPosition) + 45.f, 64.f);
                            this->initialPosition = point;

                            this->movement->infiniteRevert = false;

                            this->movement->setLocationPoint(sf::Vector2i((int)point.x, (int)point.y));

                            if (this->data.bounceWallReset && this->data.wave)
                            {
                                this->collidedUnits.clear();
                                if (this->collidedUnitsGroup != nullptr)
                                    this->collidedUnitsGroup->clear();
                            }

                            this->range = this->data.bounceWallResetRange ? 0.f : this->range;

                            collided = true;

                        }
                        if (!collided && this->data.propCollide)
                        {
                            if (this->data.propCollideEdge)
                            {
                                this->propCollided = true;
                                this->alive = false;
                                collided = true;
                            }
                            else for (auto& propEdge : edgeIndex.props)
                                if (Collision::PixelPerfectTestModel(*propEdge->model, *this->model))
                                {
                                    this->propCollided = true;
                                    this->alive = false;
                                    collided = true;
                                    break;
                                }
                        }
                    }
                                 
                    if (collided)
                    {
                        sf::Vector2f regionCollision = MathLib::getLineCollisionPosition(this->model->sprite->getGlobalBounds(), edgeIndex.positionBegin, edgeIndex.positionEnd);

                        if (this->data.propCollideCenter)
                            this->model->sprite->setPosition(regionCollision);

                        if (!this->alive && this->data.castAbilityEnd)
                            this->actionCastAbilities(nullptr);

                        if (!this->alive)
                            this->behaviorDeathAnimation(nullptr);

                        this->beamPositionTarget = regionCollision;
                        if (this->data.propCollide)
                            this->actionGenerateBeamSfx(this->owner, nullptr);
                    }
                    

                    break;
                }

        if (this->data.propDestroy)
            for (auto& propIndex : this->owner->manager->props)
                if (this->alive && this->checkCollisionDirect(propIndex->model))
                {
                    if (this->data.propDestroy && propIndex->destructible)
                        propIndex->active = false;

                    this->prop = propIndex;

                    break;
                }
    }
    this->behaviorInitialWallCollision();
    return true;
}
bool Missile::behaviorDeflect()
{
    if ((this->data.deflect || this->data.absorb) && this->alive)
    {
        std::list<Missile*> missileList;
        missileList.clear();
        for (auto& missile : this->owner->manager->missiles)
            if (this->checkCollisionDirect(missile->model) &&
                missile->alive &&
                missile->owner->getId() != this->owner->getId() &&
                this->owner->owner != missile->owner->owner && !missile->data.immune)
            {
                if (this->data.deflect)
                {
                    missile->target(missile->owner->model->getPosition(PositionRegion::prCenter), true);
                    missile->owner = this->owner;
                    if (this->owner == this->owner->manager->hud->owner)
                        this->owner->manager->achievementData.reflect = true;
                }
                else if (this->data.absorb)
                {
                    missile->alive = false;
                    if (missile->sfxHomingTarget)
                        missile->sfxHomingTarget->active = false;
                    missileList.emplace_back(missile);

                }

                this->alive = (this->data.wave) && (!this->data.impactDestroy);
            }

        for (auto& missile : missileList)
            this->owner->manager->delMissile(*missile);
    }
        

    return true;
}
bool Missile::behaviorDeathAnimation(Unit *unit)
{
    if (!this->deathAnimation || (!unit && !this->data.deathEffect))
        return false;

    sf::Vector2f position = this->model->getPosition(PositionRegion::prDefault);
        
    SpecialEffect *specialEffect = new SpecialEffect(this->owner->manager, true, false);
    specialEffect->propertyType = SpecialEffectProperty::sepCombat;
    specialEffect->setTarget(unit);
    specialEffect->animation = "death";

    if (unit)
        position = unit->model->getPosition(PositionRegion::prCenter);
    else
        position = sf::Vector2f(position.x - this->model->sprite->getGlobalBounds().width / 2.f, position.y - this->model->sprite->getGlobalBounds().height / 2.f);

    specialEffect->load(this->data.texture, position);
    specialEffect->originalScale = MathLib::alwaysPositive(this->data.scaleSfx);
    specialEffect->autoScale = false;

    if (this->data.type == missiles::MissileType::mtBeam)
        specialEffect->model->sprite->setScale(sf::Vector2f(1.f, this->model->sprite->getScale().y));
        
    specialEffect->model->colorChangeTrigger(this->model->sprite->getColor());
    specialEffect->timeLimitMax = specialEffect->model->getAnimationTime("death");

    specialEffect->position = "ground";

    if (!unit)
    {
        specialEffect->model->sprite->setOrigin(sf::Vector2f(specialEffect->model->sprite->getOrigin().x + data.particlesOrigin.x * this->model->sprite->getGlobalBounds().width,
                                                             specialEffect->model->sprite->getOrigin().y + data.particlesOrigin.y * this->model->sprite->getGlobalBounds().height));
            
        if (data.particlesOrigin.x == 0.f && data.particlesOrigin.y == 0.f && data.useParticlesOrigin)
            specialEffect->model->sprite->setOrigin(sf::Vector2f(specialEffect->model->sprite->getOrigin().x + this->model->sprite->getOrigin().x,
                                                                 specialEffect->model->sprite->getOrigin().y + this->model->sprite->getOrigin().y));
    }

    specialEffect->model->playAnimation("death", 0.f, 0.01f, true);
    this->owner->manager->addSpecialEffect(*specialEffect);
    
    return true;
}
bool Missile::actionDealDamage(Unit *unit)
{
    this->beamPositionTarget = unit->model->getPosition(PositionRegion::prCenter);
    this->unitBeamTarget = unit;
    this->checkCollision(unit);

    if (!this->collided)
        return false;

    this->behaviorDeathAnimation(unit);

    this->damageDealt = true;

    float damageValue = this->data.damage;

    if (this->data.boomerang && this->boomerangReturning)
        damageValue = this->data.damageBoomerang; 

    this->checkBuffBonusDamage(unit, damageValue);

    if (this->data.damageReduction > 0.f)
    {
        bool unitFound = false;
        for (auto& index : *this->collidedUnitsGroup)
            if (index == unit->getId())
            {
                unitFound = true;
                damageValue *= this->data.damageReduction;
                break;
            }

        if (!unitFound)
            this->collidedUnitsGroup->emplace_back(unit->getId());
    }
        
    this->actionApplyBuffs(unit);

    this->owner->manager->playSound(this->data.soundNameDamage);

    this->damageTotal += Damage::dealDamage(this->owner->manager,
                                            *unit,
                                            *this->owner,
                                            this->data.damageType,
                                            this->data.lifesteal,
                                            damageValue,
                                            this->data.efficiency,
                                            unit->model->getPosition(PositionRegion::prTop),
                                            this->owner->model->getPosition(PositionRegion::prTop),
                                            unit->getId(),
                                            this->data.criticalChance,
                                            false, 
                                            "", 
                                            false, 
                                            false,
                                            this->data.weaponDamage);

    this->owner->manager->shakeCameraSet(this->data.cameraShakeDamage);

    this->targetsHit++;

    if (this->data.particles)
        unit->model->generateParticles(PositionRegion::prCenter, false, this->data.particlesRgba, this->data.particlesCount, this->data.particlesDuration, this->data.particlesSize);

    if ((!this->data.castAbilityEnd || (this->data.castAbilityEnd && this->data.singleTarget)) && this->data.abilityRecastLoop <= 0.f)
        this->actionCastAbilities(unit);
    this->actionKill(unit);
    
    if (this->checkTargetAlive(unit))
        this->unitBeamTarget = unit;
    else
        this->unitBeamTarget = nullptr;
     
    if (!this->data.bounce || this->bounceTimes >= this->data.bounceTargets || (!this->alive && this->data.bounce && this->bounceTimes < this->data.bounceTargets))
        this->actionGenerateBeamSfx(this->unitBeam, this->unitBeamTarget);

    if (this->unitTarget == unit)
        this->unitTarget = nullptr;

    this->alive = this->data.maxTargets > 0 ? this->data.maxTargets > this->targetsHit : this->alive;
    this->range = this->data.maxTargets > 0 && this->data.maxTargets <= this->targetsHit ? this->data.range : this->range;

    return true;
}
bool Missile::actionApplyBuffs(Unit *unit)
{
    if (!this->data.boomerang || (!this->boomerangReturning && this->data.boomerang))
    {
        for (auto& debuffIndex : this->buffs)
            if (this->checkBuffConditions(debuffIndex, unit))
                debuffIndex->addSession(unit, true, this, this->data.bounceWall && debuffIndex->useCustomPosition ?  this->model->getPosition(PositionRegion::prCenter) : this->initialPosition);
    }
    else if (this->data.boomerang && this->boomerangReturning)
        for (auto &debuffIndex : this->buffsBoomerang)
            if (this->checkBuffConditions(debuffIndex, unit))
                debuffIndex->addSession(unit, true, this, this->initialPosition);

    return true;
}
bool Missile::actionCastAbilities(Unit *unit)
{
    if (!this->abilityActive)
        return false;

    for (auto &abilityIndex : this->abilities)
    {
        if (!unit)
        {
            if (this->data.castMissileMovement)
                abilityIndex->cast(this->owner->stats->energy,
                    this->owner->model->getPosition(PositionRegion::prCenter),
                    this->movement->getPoint());
            else
                abilityIndex->cast(this->owner->stats->energy,
                    this->owner->model->getPosition(PositionRegion::prCenter),
                    this->model->getPosition(PositionRegion::prDefault));
        } 
        else if (this->checkAbilityTriggerKill(abilityIndex, unit) == AbilityFoundCondition::aftAllowed)
        {
            AbilityMemoryData *memoryDataTemp = new AbilityMemoryData;
            memoryDataTemp->target = unit;
            abilityIndex->memoryData = memoryDataTemp;

            abilityIndex->cast(this->owner->stats->energy,
                               this->owner->model->getPosition(PositionRegion::prCenter),
                               unit->model->getPosition(PositionRegion::prCenter));
        }
    }

    return true;
}
bool Missile::actionKill(Unit *unit)
{
    if (!this->checkTargetAlive(unit))
    {
        if (this->data.killEnergyRestore > 0.f)
            this->owner->stats->energy += this->data.killEnergyRestore;

        for (auto &abilityIndex : this->abilities)
            if (this->checkAbilityTriggerKill(abilityIndex, unit) == AbilityFoundCondition::aftFound)
                abilityIndex->cast(this->owner->stats->energy,
                                    this->owner->model->getPosition(PositionRegion::prCenter),
                                    unit->model->getPosition(PositionRegion::prCenter));

    }
    return true;
}
bool Missile::checkTarget(Unit *unit)
{
    return this->alive &&
           unit->owner != this->owner->owner &&
           unit->alive &&
           unit->hiddenTimer <= 0.f &&
           unit->etherealTimer <= 0.f &&
           this->checkCollisionDirect(unit->model) &&
           this->checkTargetBuffs(unit);
}
bool Missile::checkCollision(Unit *unit)
{
    if (this->collisionFirstTime && this->data.target == nullptr)
    {
        this->collisionFirstTime = (!this->checkCollisionDirect(unit->model));
        return false;
    }

    this->collided = (this->checkCollisionDirect(unit->model));

    if (!this->data.wave && !this->data.bounce)
        this->alive = (!this->collided);

    if (this->data.singleTarget && this->collided)
        this->checkCollisionSingleTarget(unit);

    else if (this->collided && (this->data.wave || this->data.bounce))
        this->checkCollisionGroup(unit);

    return true;
}

bool Missile::checkCollisionDirect(Model* model)
{
    if (this->data.target != nullptr)
        return true;

    switch (this->data.type)
    {
        case (missiles::MissileType::mtProjectile):
        {
            return this->model->sprite->getGlobalBounds().intersects(model->sprite->getGlobalBounds());
            break;
        }
        case (missiles::MissileType::mtBeam):
        {
            return Collision::PixelPerfectTestModel(*this->model, *model);
            break;
        }
    }

    return false;
}

bool Missile::checkCollisionEdge(sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (this->data.target != nullptr)
        return true;

    switch (this->data.type)
    {
        case (missiles::MissileType::mtProjectile):
        {
            return MathLib::getLineCollision(this->model->sprite->getGlobalBounds(), positionBegin, positionEnd);
            break;
        }
        case (missiles::MissileType::mtBeam):
        {
            return MathLib::getLineCollision(this->model->sprite->getGlobalBounds(), positionBegin, positionEnd);
            break;
        }
    }

    return false;
}


bool Missile::checkCollisionSingleTarget(Unit *unit)
{
    if (this->checkTargetExceptions)
    {
        this->checkCollisionList(unit);

        if (this->collidedUnitsGroup != nullptr)
        {
            for (auto& index : *this->collidedUnitsGroup)
                if (this->collided)
                    this->collided = (index != unit->getId());

            this->collidedUnitsGroup->emplace_back(unit->getId());
        }
            
    }

    if (this->collided)
    {
        this->collided = (!this->damageDealt);
        if (this->collided)
        { 
            this->damageDealt = true;
            if (this->data.rangePosHit > 0.f)
            {
                this->range = 0.f;
                this->data.range = this->data.rangePosHit;
            }              
        }   
    }
    else
        this->alive = (!this->collided);

    return true;
}
bool Missile::checkCollisionGroup(Unit *unit)
{
    this->checkCollisionList(unit);

    if (this->collided)
    {
        if (this->data.bounceRepeatTargets && this->collidedUnits.size() >= 1)
            this->collidedUnits.pop_back();

        this->collidedUnits.emplace_back(unit->getId());
        this->behaviorBounceUnit(unit);
        
    }

    if (this->group > 0 && this->alive && this->collidedUnitsGroup != nullptr)
    {
        for (auto &index : *this->collidedUnitsGroup)
            if (this->collided)
                this->collided = (index != unit->getId());

        this->collidedUnitsGroup->emplace_back(unit->getId());
    }

    return true;
}
bool Missile::checkCollisionList(Unit *unit)
{
    for (auto& index : this->collidedUnits)
        if (this->collided)
            this->collided = (index != unit->getId());

    return true;
}
bool Missile::checkAlive()
{
    if (!this->alive)
        if (this->data.bounce && this->data.bounceSingleTargetEnergyReduction > 0.f && this->bounceTimes == 0 && this->damageDealt)
            this->owner->stats->energy += this->energyCost * (this->data.bounceSingleTargetEnergyReduction / 100.f);

    if (!this->checkTargetAlive(this->unitBeamTarget))
        this->unitBeamTarget = nullptr;
    if (!this->checkTargetAlive(this->unitBeam))
        this->unitBeam = nullptr;

    if (this->sfxChain && !this->alive)
        this->sfxChain->timeLimit = this->sfxChain->timeLimitMax;

    if (this->sfxHomingTarget && !this->unitTarget)
    {
        this->sfxHomingTarget->active = false;
        this->sfxHomingTarget = nullptr;
    }

    return true;
}

bool Missile::checkBuffBonusDamage(Unit *unit, float &value)
{
    if (this->data.buffBonusDamageValue > 0.f && this->data.buffBonusDamageName != "")
    {
        bool buffFound = false;
        for (auto &session : unit->sessions)
            if (!buffFound && session->parent->getName() == this->data.buffBonusDamageName)
            {
                buffFound = true;
                value *= (1.f + this->data.buffBonusDamageValue);
            }
    }

    return true;
}

void Missile::centralize()
{
    this->model->sprite->setOrigin(sf::Vector2f(this->model->sprite->getGlobalBounds().width / 2.f,
                                                this->model->sprite->getGlobalBounds().height / 2.f));
}

bool Missile::target(sf::Vector2f position, bool useMissileTarget, bool resetRange)
{
    if (this->data.homingAngleSpeed > 0.f && this->unitTarget)
    {
        float newAngle = this->movement->calculateAngle(this->model->getPosition(PositionRegion::prCenter), position);
        float oldAngle = this->initialHomingAngle;
        float angleDif = newAngle - oldAngle;
        float angleDirection = 1.f;
        
        if (angleDif > 0.f)
            angleDirection = 1.f;
        else if (angleDif < 0.f)
            angleDirection = -1.f;

        float finalAngle = oldAngle + (angleDirection * this->data.homingAngleSpeed);
        this->initialHomingAngle = finalAngle;
        if (this->initialHomingAngle > 360.f)
            this->initialHomingAngle -= 360.f;
        position = MathLib::getPoint(this->model->getPosition(PositionRegion::prCenter), finalAngle, 64.f);
        
    }
    
    this->finalPosition = position;

    if (!this->data.casterPositionSpawn && this->data.distance > 0.f && !this->distanceCalculated)
    {
        this->distanceCalculated = true;

        if (this->data.distance > 0.f)
            this->model->sprite->setPosition(this->movement->getPointDistance(
                                             this->model->getPosition(PositionRegion::prCenter), 
                                             sf::Vector2f(this->finalPosition.x * this->data.distanceAxis.x, this->finalPosition.y * this->data.distanceAxis.y),
                                             this->data.distance,
                                             this->data.spawnPoint));

        this->range = 0.f;        
    }

    if (this->data.returnToCasterInstant && !this->returnToCasterActive)
    {   
        this->movement->setPointMissile(this->model->sprite, this->initialPosition, this->owner->model->getPosition(PositionRegion::prCenter));
        this->range = 0.f;
        this->returnToCasterActive = true;
        return false;
    }
        

    if (this->data.movementType == MovementType::mtCircular)
        if (this->data.radiusMax > this->data.radius && MathLib::getDistance(this->initialPosition, this->finalPosition) > this->data.radius)
            this->movement->circularProperties.radius = MathLib::getDistance(this->initialPosition, 
                                                        this->owner->movement->getPointDistance(this->owner->model->getPosition(PositionRegion::prCenter),
                                                                                                this->finalPosition,
                                                                                                this->data.radiusMax,
                                                                                                true));


    this->unitTarget = nullptr;
    float lastDistance = -1.f;
    sf::Vector2f positionHoming = this->finalPosition;

    if (this->data.homingBasePosition)
        positionHoming = this->model->getPosition(PositionRegion::prCenter);

    if (this->data.homing && this->data.movementType == MovementType::mtLinear && this->bounceTimes == 0 && this->homingDelay >= this->data.homingDelay)
        for (auto& unit : this->owner->manager->units)
            if (!unit->invincible && unit->etherealTimer <= 0.f)
            {
                float currentDistance = MathLib::getDistance(positionHoming, unit->model->getPosition(PositionRegion::prCenter));
                if (currentDistance <= this->data.homingRangeCheck && unit->player != this->owner->player && (lastDistance < 0.f || lastDistance > currentDistance))
                {
                    lastDistance = currentDistance;
                    this->unitTarget = unit;
                    this->finalPosition = unit->model->getPosition(PositionRegion::prCenter);

                    if (!this->sfxHomingTarget)
                        this->sfxHomingTarget = sfxlib::add(this->owner->manager,
                            this->data.textureHomingTarget,
                            "",
                            this->unitTarget->model->getPosition(PositionRegion::prCenter),
                            "",
                            0.f,
                            1.f,
                            0.f,
                            false,
                            false,
                            this->unitTarget,
                            false,
                            true,
                            true);
                }
            }      

    if (resetRange)
        this->range = 0.f;

    sf::Vector2f beginPosition = this->owner->model->getPosition(PositionRegion::prCenter);
    if (useMissileTarget)
        beginPosition = this->model->getPosition(PositionRegion::prCenter);

    this->movement->setPointMissile(this->model->sprite, beginPosition, position);

    if (this->data.autoRotate && !this->boomerangReturning)
        this->model->sprite->setRotation(this->movement->getAngle() * -1);

    if (this->data.autoRotate && this->returnToCasterActive && !this->data.casterPositionSpawn && this->data.spawnPoint)
        this->model->sprite->setRotation(-1 * this->movement->calculateAngle(this->model->getPosition(PositionRegion::prCenter), this->owner->model->getPosition(PositionRegion::prCenter)));
     
    if (this->data.pointArea)
        if (this->data.range > MathLib::getDistance(this->initialPosition, this->finalPosition))
            this->data.range = MathLib::getDistance(this->initialPosition, this->finalPosition);

    if (this->data.autoRotate && this->data.bounce)
        this->movement->setAngle(this->movement->calculateAngle(this->model->getPosition(PositionRegion::prCenter), position));  
    else if (this->data.autoRotate && this->data.homing)
        this->model->sprite->setRotation(this->movement->calculateAngle(this->initialPosition, position) * -1);

    if (this->initialHomingAngle == -1.f)
        this->initialHomingAngle = this->movement->getAngle();
        
    return true;
}

AbilityFoundCondition Missile::checkAbilityTriggerKill(Ability *ability, Unit *target)
{
    if (this->abilityTriggerKill.size() == 0)
        return AbilityFoundCondition::aftAllowed;

    for (auto &text : this->abilityTriggerKill)
        if (text == ability->getName())
            return AbilityFoundCondition::aftFound;

    if (!this->checkTargetAlive(target))
        return AbilityFoundCondition::aftNotAllowed;

    return AbilityFoundCondition::aftAllowed;
}

bool Missile::checkTargetAlive(Unit *target)
{
    if (target == nullptr)
        return false;

    return (Stats::getAttribute(Stats::AttributeType::atHealth, target->stats) > 0.f);
}

bool Missile::checkTargetBuffs(Unit *target)
{
    for (auto &text : this->buffExceptList)
        for (auto &session : target->sessions)
            if (session->parent->getName() == text)
                return false;

    return true;
}

bool Missile::checkBuffConditions(Buff *buff, Unit *target)
{
    if (this->data.buffActivateExceptBuffName == "")
        return true;

    if (buff->group == 0)
        return true;

    for (auto &session : target->sessions)
        if (session->parent->getName() == this->data.buffActivateExceptBuffName)
            return false;

    return true;
}
