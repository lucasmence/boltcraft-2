#include "skillDash.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../library/sfxLib.hpp"
#include "../../combat/damage.hpp"

SkillDash::SkillDash()
{
    this->castingTimeMax = 0.f;
    this->damage = 0.f;
    this->lifesteal = 0.f;
    this->criticalChance = 0.f;
    this->distance = 0.f;
    this->speed = 0.f;
    this->targetDistance = 0.f;
    this->particleRange = 0.f;
    this->particleFrequency = 0.f;
    this->timeLimit = 0.f;
    this->timeLimitMax = 10.f;
    this->allowCollide = true;
    this->collided = false;
    this->useSpecialEffect = true;
    this->collisionFirstTime = false;
    this->damageType = 1;
    this->wallCollide = true;
    this->motionTrail = false;
    this->useMotionTrail = true;
    this->autoForward = false;
    this->useAbilityOnCast = false;
    this->onlyBuffsOnCast = false;
    this->targetProp = false;
    this->targetUnit = false;
    this->useTarget = false;
    this->targetPoint = false;
    this->autoReturn = false;
    this->returning = false;
    this->backward = false;
    this->sfxBehind = false;
    this->forceCast = false;
    this->cursorDirection = false;
    this->surpriseCritical = false;
    this->specialEffectMotionTrail = false;
    this->wallDetectionEnd = false;
    this->castAbilityWall = false;
    this->unitTarget = nullptr;
    this->specialEffectEndTexture = "";
    this->specialEffectTexture = "";
    this->specialEffectPosition = "ground";

    Movement *movement = new Movement();
    this->movement = movement;
    this->movement->setMovementSpeed(0.f);
    this->movement->setInfiniteMove(true);
    this->movement->usePath = false;

    this->collidedUnits.clear();
}

SkillDash::~SkillDash()
{
    this->manager->log->append("Destroying skillDash...");

    delete this->movement;
    this->collidedUnits.clear();
}

std::string SkillDash::getField(std::string fieldName)
{
    int chargeValue = -1;
    this->getFieldChargeValue(fieldName, chargeValue);

    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage", chargeValue), 0, true, this->manager);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->criticalChance);
    if (fieldName == "distance")
        return TextLib::floatToString(this->distanceMax + this->getAttributesValue("distance", chargeValue), 0);
    if (fieldName == "lifesteal")
        return boost::lexical_cast<std::string>(this->lifesteal);
    if (fieldName == "speed")
        return boost::lexical_cast<std::string>(this->speed + this->getAttributesValue("speed"));
    if (fieldName == "cooldown-reduction")
        return boost::lexical_cast<std::string>(this->cooldownReduction);

    return AbilityActive::getField(fieldName);

}

bool SkillDash::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->specialEffectEndTexture = Json::getString(jsonFile.value("special-effect-end-texture", ""));
    this->specialEffectPosition = Json::getString(jsonFile.value("special-effect-position", "ground"));
    this->useSpecialEffect = (this->specialEffectTexture != "");

    float movementSpeed = jsonFile.value("speed", 0.f);
    this->movement->setMovementSpeed(movementSpeed / 100);

    this->distanceMax = jsonFile.value("distance", 0.f);
    this->damage = jsonFile.value("damage", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->speed = jsonFile.value("speed", 0.f);
    this->cooldownReduction = jsonFile.value("cooldown-reduction", 0.f);
    this->timeLimitMax = jsonFile.value("time-limit", 10.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->allowCollide = jsonFile.value("allow-collide", false);
    this->wallCollide = jsonFile.value("wall-collide", true);
    this->damageType = jsonFile.value("damage-type", 1);
    this->useMotionTrail = jsonFile.value("motion-trail", true);
    this->autoForward = jsonFile.value("auto-forward", false);
    this->useAbilityOnCast = jsonFile.value("use-ability-on-cast", false);
    this->onlyBuffsOnCast = jsonFile.value("only-buffs-on-cast", false);
    this->targetProp = jsonFile.value("target-prop", false);
    this->targetUnit = jsonFile.value("target-unit", false);
    this->targetPoint = jsonFile.value("target-point", false);
    this->autoReturn = jsonFile.value("auto-return", false);
    this->backward = jsonFile.value("backward", false);
    this->sfxBehind = jsonFile.value("sfx-behind", false);
    this->surpriseCritical = jsonFile.value("surprise-critical", false);
    this->specialEffectMotionTrail = jsonFile.value("special-effect-motion-trail", false);
    this->castAbilityWall = jsonFile.value("cast-ability-wall", false);
    this->forceCast = jsonFile.value("force-cast", false);
    this->cursorDirection = jsonFile.value("cursor-direction", false);
    this->wallDetectionEnd = jsonFile.value("wall-detection-end", false);
    return true;
}

bool SkillDash::behaviorParticles()
{
    if (this->particleFrequency > 0.f)
        if (this->particleRange >= this->particleFrequency)
        {
            this->particleRange = 0.f;
            this->castSfxParticles(this->specialEffectTexture);
        }
        else
            this->particleRange += this->movement->getMovementSpeed();

    return true;
}

bool SkillDash::castSfxParticles(std::string texture)
{
    if (!this->specialEffect)
        return false;

    std::string animation = "particle";

    if (texture != this->specialEffectTexture)
        animation = "stand";

    SpecialEffect* specialEffect = new SpecialEffect(this->manager, true, false);
    specialEffect->propertyType = SpecialEffectProperty::sepCombat;
    specialEffect->animation = animation;
    specialEffect->load(texture, this->specialEffect->model->getPosition(PositionRegion::prDefault));
    specialEffect->behind = this->sfxBehind;
    this->manager->addSpecialEffect(*specialEffect);
    specialEffect->model->sprite->setScale(this->specialEffect->model->sprite->getScale());
    specialEffect->model->colorChangeTrigger(this->specialEffect->model->sprite->getColor());
    specialEffect->timeLimitMax = specialEffect->model->getAnimationTime(animation);

    return true;
}

bool SkillDash::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active && ((this->unit->movement->getMovementSpeedTotal() > 0.f && !this->unit->snared) || this->forceCast))
    {
        this->manager->playSound(this->soundName);
        this->triggered = true;
        this->timeLimit = 0.f;
        
        if (useMotionTrail)
            this->unit->setMotionTrail();

        this->unit->model->playAnimation(this->animation, this->unit->movement->getAngle(), timer, true);
        this->unitTarget = nullptr;
        this->useTarget = false;
        this->targetDistance = 64.f;
        if (this->targetProp)
            for (auto& prop : this->manager->props)
                if (prop->model->sprite->getGlobalBounds().contains(this->positionEnd))
                {
                    this->useTarget = true;
                    this->targetDistance += (prop->model->sprite->getGlobalBounds().width + prop->model->sprite->getGlobalBounds().height) / 4.f;
                    break;
                }

        if (!this->useTarget && this->targetUnit)
            for (auto& unit : this->manager->units)
                if (unit != this->unit && unit->model->sprite->getGlobalBounds().contains(this->positionEnd))
                {
                    this->unitTarget = unit;
                    this->useTarget = true;
                    break;
                }

        if (this->targetPoint && !this->useTarget)
        {
            this->useTarget = true;
            this->targetDistance = 24.f;
        }   

        if (this->distance <= 0.f)
        {
            float direction = this->cursorDirection ? MathLib::getAngle(this->positionBegin, this->positionEnd) : this->unit->movement->getAngle();
            if (this->autoForward)
                this->positionEnd = MathLib::getPoint(this->positionBegin, direction, 100.f);
            if (this->backward)
                this->positionEnd = MathLib::getPoint(this->positionBegin, direction - 180.f, 100.f);
            this->movement->unit = this->unit;
            this->movement->manager = manager;
            this->movement->propCollided = false;
            this->movement->setPoint(this->unit->model->sprite, this->positionEnd);

            if (this->useSpecialEffect)
            {
                SpecialEffect *specialEffect = new SpecialEffect(this->manager);
                specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                specialEffect->behind = this->sfxBehind;
                specialEffect->load(this->specialEffectTexture, this->unit->model->getPosition(PositionRegion::prDefault));
                specialEffect->model->data.motionTrail = (this->specialEffectMotionTrail && specialEffect->model->data.motionTrailFrequency > 0.f);
                specialEffect->model->motionTrailInitialTimer = 0.f;
                specialEffect->model->motionTrailCinematic = false; 
                this->specialEffect = specialEffect;
                this->specialEffect->position = this->specialEffectPosition;
                this->specialEffect->setTarget(this->unit);
                this->manager->addSpecialEffect(*this->specialEffect);

                for (auto& animation : this->specialEffect->model->animations)
                    if (this->particleFrequency == 0.f && animation->animationName == "particle")
                    {
                        this->particleFrequency = animation->frequency;
                        break;
                    }
            }
        }

        this->returning = false;
        this->collided = false;
        this->collidedUnits.clear();
        this->distance = 0.f;
        this->collisionFirstTime = false;
        this->movement->setMovementSpeed((this->speed + this->getAttributesValue("speed")) / 100.f);

        if (!this->allowCollide)
            this->generateParticles(this->unit);

        if ((this->useAbilityOnCast && !this->onlyBuffsOnCast) || (!this->useAbilityOnCast && this->onlyBuffsOnCast))
            for (auto& buffIndex : this->buffs)
                buffIndex->addSession(this->unit);

        if (this->useAbilityOnCast)
            for (auto& ability : this->abilities)
                ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);        
    }
    else if (this->triggered && this->active)
    {
        this->behaviorParticles();
        bool wallCollided = false;
        this->timeLimit += timer;

        if (useMotionTrail)
            this->unit->setMotionTrail();

        this->distance += this->movement->getMovementSpeed();
        if (!this->wallCollide || this->useTarget)
            this->unit->ethereal = true;
        this->movement->moveLoop(this->unit->model->sprite);
        this->unit->model->playAnimation(this->animation, this->unit->movement->getAngle(), timer, true);
        this->manager->environmentsDestroy(this->unit->model->sprite->getGlobalBounds());

        this->unit->pause = 1.f;
        this->unit->updateSegments(timer);

        if (this->useTarget)
        {
            this->distance = -1.f;
            if (this->unitTarget)
            {
                if (this->unitTarget->alive)
                    this->positionEnd = this->unitTarget->model->getPosition(PositionRegion::prCenter);
            }
            else
                this->unitTarget = nullptr;

            this->unit->ethereal = true;
            if (MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), this->positionEnd) <= this->targetDistance)
            {
                this->targetDistance = 0.f;
                this->useTarget = false;
                this->unit->ethereal = false;
            }
        }

        for (auto& unit : this->manager->units)
        {
            if (unit->owner != this->unit->owner && unit->alive && !this->collided)
            {
                this->collided = (this->unit->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds()));

                for (auto& index : this->collidedUnits)
                    if (this->collided)
                        this->collided = (index != unit->getId());

                if (this->collided)
                {
                    this->collidedUnits.emplace_back(unit->getId());

                    Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

                    if (this->allowCollide)
                        this->distance = this->distanceMax + this->getAttributesValue("distance");

                    this->generateParticles(unit);

                    Damage::dealDamage(
                        this->manager,
                        *unit,
                        *this->unit,
                        damageType,
                        this->lifesteal,
                        this->damage + this->getAttributesValue("damage"),
                        this->efficiency,
                        unit->model->getPosition(PositionRegion::prTop),
                        this->unit->model->getPosition(PositionRegion::prTop),
                        unit->getId(),
                        this->surpriseCritical && unit->intelligence->isSurpriseAttack(this->unit) ? 100.f : this->criticalChance,
                        false, 
                        "", 
                        false, 
                        false,
                        this->weaponDamage);

                    if (!this->useAbilityOnCast && !this->onlyBuffsOnCast)
                        for (auto& debuffIndex : this->buffs)
                            debuffIndex->addSession(unit);

                    if (!this->allowCollide && this->collided)
                        this->collided = false;
                }
            }
        }

        if (this->allowCollide && this->collided)
            this->cooldownTime += this->cooldownReduction;

        if (this->distance >= (this->distanceMax + this->getAttributesValue("distance")) ||
            !this->unit->alive || this->unit->stunned || this->unit->movement->getMovementSpeedTotal() <= 0.f ||
            (this->unit->movement->propCollided && this->wallCollide))
        {
            wallCollided = this->unit->movement->propCollided;

            if (this->unit->movement->propCollided)
                this->unit->movement->propCollided = false;

            if (this->useSpecialEffect)
                manager->delSpecialEffect(*this->specialEffect);

            this->distance = 0.f;

            if (!this->unit->stunned)
                this->unit->pause = 0.f;

            if (!this->wallCollide)
                this->unit->ethereal = false;   

            this->active = false;
            this->unit->resetMotionTrail();
            this->unit->movement->setMoving(false);
            this->unit->movement->clearPathNode();

            if (this->specialEffectEndTexture != "")
                sfxlib::add(this->manager,
                            this->specialEffectEndTexture,
                            "",
                            this->unit->model->getPosition(PositionRegion::prCenter),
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

            if (!this->allowCollide && !this->collided && !this->autoReturn)
                this->generateParticles(this->unit);

            if (!this->useAbilityOnCast && !this->onlyBuffsOnCast)
                for (auto& buffIndex : this->buffs)
                    buffIndex->addSession(this->unit);

            if (this->wallDetectionEnd)
            {
                wallCollided = false;
                sf::Vector2f positionCollision = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), MathLib::getAngle(this->positionBegin, this->positionEnd), this->unit->model->sprite->getGlobalBounds().width);
                for (auto& propIndex : this->manager->props)
                    if (propIndex->model->sprite->getGlobalBounds().contains(positionCollision))
                    {
                        wallCollided = true;
                        break;
                    }
            }

            if ((!this->useAbilityOnCast) && (!this->castAbilityWall || (this->castAbilityWall && wallCollided && this->wallCollide)))
                for (auto& ability : this->abilities)
                    ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);

            if (!this->returning && this->autoReturn)
            {
                this->returning = true;
                this->active = true;
                this->unit->movement->propCollided = false;
                this->collided = false;

                sf::Vector2f positionBeginNew = this->positionEnd;
                this->positionEnd = this->positionBegin;
                this->positionBegin = positionBeginNew;

                this->movement->setPoint(this->unit->model->sprite, this->positionEnd);
            }
        }

        this->active = this->active && this->timeLimit >= this->timeLimitMax ? false : this->active;
    }
    else
    {
        this->active = false;

        if (this->targetDistance > 0.f && this->useTarget)
        {
            this->targetDistance = 0.f;
            this->unit->ethereal = false;
        }
    }       

    return true;
}
