#include "intelligence.hpp"
#include "../unit/unit.hpp"
#include "../library/json.hpp"
#include "../library/mathLib.hpp"
#include "../manager.hpp"
#include <cmath>

Intelligence::Intelligence()
{
    this->unit = nullptr;
    this->target = nullptr;
    this->targetFollow = nullptr;
    this->minRange = 500.f;
    this->minRangeDefault = this->minRange;
    this->maxRange = 0.f;
    this->chaseTime = 0.f;
    this->chaseTimeMax = 0.f;
    this->resetTime = 0.f;
    this->resetTimeMax = 0.f;
    this->resetTimeTeleport = 0.f;
    this->resetTimeFollower = 0.f;
    this->defaultRange = 200.f;
    this->followerRange = 200.f;
    this->followerRangeTeleport = 200.f;
    this->kiteRange = 0.f;
    this->kiteDistance = 0.f;
    this->kiteInterval = 0.f;
    this->kiteCooldownMax = 1.f;
    this->kiteAngle = 0.f;
    this->forcedMove = 0.f;
    this->energyCostLimit = 0.f;
    this->alertCooldown = 0.f;
    this->alertCooldownMax = 5.f;
    this->engaged = 0.f;
    this->surpriseTime = 0.f;
    this->engagedTimeMax = 5.f;
    this->kitePositionTarget = sf::Vector2f(0.f, 0.f);
    this->resetChaseWhenAttacks = true;
    this->triggered = false;
    this->active = false;
    this->isReseting = false;
    this->follower = false;
    this->moveAttack = false;
    this->targetDead = false;
    this->taunted = false;
    this->noTarget = false;
    this->resetPositionWhenCollides = true;
    this->namedata = "none";
}

Intelligence::~Intelligence()
{
    this->unit->manager->log->append("Destroying intelligence...");
    this->intelligenceAbilities.clear();

}

bool Intelligence::load(std::string filename, Unit *unit, sf::Vector2f originalPosition)
{
    this->unit = unit;
    this->originalPosition = originalPosition;
    this->namedata = filename;

    if (filename != "none")
    {
        json jsonFile = Json::loadFromFile("data/intelligence/"+filename+".json");

        this->minRange = jsonFile.value("min-range", 0.f);
        this->maxRange = jsonFile.value("max-range", 0.f);
        this->defaultRange = jsonFile.value("default-range", 0.f);
        this->chaseTimeMax = jsonFile.value("chase-time", 10.f);
        this->resetTimeMax = jsonFile.value("reset-time-chase", 60.f);
        this->resetTimeFollower = jsonFile.value("reset-time-follower", 0.5f);
        this->kiteRange = jsonFile.value("kite-range", 0.f);
        this->kiteDistance = jsonFile.value("kite-distance", this->kiteRange);
        this->kiteCooldownMax = jsonFile.value("kite-cooldown-max", 1.f);
        this->followerRange = jsonFile.value("follower-range", 0.f);
        this->followerRangeTeleport = jsonFile.value("follower-range-teleport", this->followerRange * 1.5f);
        this->resetChaseWhenAttacks = jsonFile.value("reset-chase-when-attacks", true);
        this->resetPositionWhenCollides = jsonFile.value("reset-position-when-collides", true);
        this->noTarget = jsonFile.value("no-target", false);

        this->minRangeDefault = this->minRange;

        int lastIndex = 0;
        for (int index = 0; index < jsonFile["skill-range"].size(); index++)
        {
            lastIndex = index;
            IntelligenceAbility intelligenceAbility;
            intelligenceAbility.key = index;
            intelligenceAbility.range = jsonFile["skill-range"][index].value("value", 0.f);
            intelligenceAbility.minimumRange = jsonFile["skill-range"][index].value("minimum", -1.f);
            intelligenceAbility.healthLesserThan = jsonFile["skill-range"][index].value("health-lesser-than", -1.f);

            intelligenceAbilities.push_back(intelligenceAbility);
        }

        if (lastIndex > 0)
            lastIndex++;

        this->configureSkillList(lastIndex);

        this->active = true;

        if (!this->unit->hero && this->unit->player->type == playerType::ptCpu)
        {
            this->unit->light.setRange(this->minRange * 1.5f);
            this->unit->sight->color = sf::Color(255, 0, 0, 33);
            this->unit->sight->edgeCollision = jsonFile.value("sight", "") != "free";
        }

        jsonFile.clear();
    }

    return true;
}

bool Intelligence::configureSkillList(int index)
{
    for (int subIndex = index; subIndex < 6; subIndex++)
        for (auto& ability : this->unit->abilities)
            if (subIndex == ability->hotkey)
            {
                intelligenceAbilities.push_back({ ability->getRange(this->minRangeDefault), ability->getAIAttributesValue("health-lesser-than", -1.f), -1.f, subIndex });
                break;
            }

    return true;
}

bool Intelligence::changeRange(float range)
{
    if (this->minRange == range)
        return false;

    this->targetDead = true;
    this->minRange = range;
    return true;
}

bool Intelligence::resetRange()
{
    this->minRange = this->minRangeDefault;
    return true;
}

bool Intelligence::update(Manager &manager, float timer)
{
    if (timer >= 0.f && this->active && !this->unit->channeling && this->unit->hiddenTimer <= 0.f && !this->unit->enchanted && !this->unit->sleeping)
    {            

        if (this->forcedMove > 0.f)
        {
            this->forcedMove -= timer;
            return false;
        } 

        this->surpriseTime = this->surpriseTime > 0.f ? this->surpriseTime - timer : 0.f;

        if ((this->targetDead || !this->target) && this->taunted)
            this->taunted = false;

        if (this->isReseting)
        {
            if (!this->follower && !this->moveAttack && this->chaseTimeMax > 0.f)
                unit->reset();

            float distance = calculateDistance(this->unit->model->getPosition(PositionRegion::prDefault), this->originalPosition);
            this->isReseting = ((distance > 50.f && !this->follower) ||
                                (distance > this->followerRange && this->follower))
                                 && !this->moveAttack;

            if (this->isReseting && !this->unit->movement->getMoving() && (this->follower || !this->moveAttack))
                this->unit->movePoint(this->originalPosition);      
                
            if (this->isReseting && !this->follower && !this->moveAttack && this->chaseTimeMax > 0.f)
            {
                this->resetTimeTeleport += timer;
                if (this->resetTimeTeleport >= this->resetTimeMax)
                {
                    sf::FloatRect unitBounds = this->unit->model->sprite->getGlobalBounds();
                    sf::Vector2f position = this->originalPosition;

                    if (!this->unit->manager->worldMap->checkAreaWalkable(sf::FloatRect(position.x, position.y, unitBounds.width, unitBounds.height), false, true))
                        position = this->unit->manager->findNearestSafePosition(this->unit);

                    this->unit->movement->pathTerrain.clear();
                    this->unit->movement->setMoving(false);
                    this->unit->model->sprite->setPosition(position);
                    this->resetTimeTeleport = 0.f;
                    this->isReseting = false;
                }
                else if (!this->unit->movement->getMoving())
                {
                    this->unit->movement->pathTerrain.clear();
                    this->resetTimeTeleport = this->resetTimeMax;
                }
                    
            }
        }

        if (this->follower)
        {
            float followerDistance = calculateDistance(this->targetFollow->model->getPosition(PositionRegion::prCenter),
                                                       this->unit->model->getPosition(PositionRegion::prCenter));
            if (!this->isReseting)
            {
                if (followerDistance > this->followerRange)
                {  
                    this->originalPosition = MathLib::getPointRandom(this->targetFollow->model->getPosition(PositionRegion::prCenter), this->followerRange * 0.5f, 0.f, 360.f, this->targetFollow->movement->getAngle());
                    this->isReseting = true;
                    this->target = nullptr;
                    this->targetDead = true;
                }
            }
            else
                this->originalPosition = MathLib::getPointRandom(this->targetFollow->model->getPosition(PositionRegion::prCenter), this->followerRange * 0.5f, 0.f, 360.f, this->targetFollow->movement->getAngle());

            if (!this->unit->movement->getMoving() && followerDistance > this->followerRange && this->isReseting && this->unit->movement->pathTerrain.size() <= 0 &&
                followerDistance >= this->followerRangeTeleport && !this->triggered)
                this->unit->model->sprite->setPosition(this->targetFollow->model->getPosition(PositionRegion::prCenter));
        }

        if (!this->triggered && !this->isReseting)
            findNewTarget(manager);

        if (this->triggered)
        {
            this->chaseTime += timer;

            float targetDistance = 0.f;

            if (!this->targetDead)
                targetDistance = calculateDistance(this->target->model->getPosition(PositionRegion::prCenter),
                                                   this->unit->model->getPosition(PositionRegion::prCenter));

            if (this->follower)
                this->originalPosition = MathLib::getPointRandom(this->targetFollow->model->getPosition(PositionRegion::prCenter), this->followerRange * 0.5f, 0.f, 360.f, this->targetFollow->movement->getAngle());

            float originalDistance = calculateDistance(this->originalPosition,
                                                       this->unit->model->getPosition(PositionRegion::prCenter));
            bool targetSighted = !this->targetDead; 
            if (targetSighted)
                targetSighted = this->unit->sight->targetSighted(this->target, this->unit->model->getPosition(PositionRegion::prSight));

            if (((!targetSighted || !this->targetDead) && targetDistance > this->defaultRange && !this->noTarget) || (!targetSighted && !this->targetDead))
                this->unit->movePoint(this->target->model->getPosition(PositionRegion::prCenter));

            if (this->kiteRange <= 0.f && targetDistance < this->defaultRange && targetSighted)
                this->unit->movement->setMoving(false);

            if (!this->targetDead)
                this->targetDead = (!this->target->alive || this->target->invisible || this->target->hiddenTimer > 0.f || 
                                   (this->minRange < this->minRangeDefault && targetDistance > this->minRange));

            this->engaged = (this->targetDead) ? 0.f : this->engaged;

            if ((((this->chaseTime >= this->chaseTimeMax ||
                ((originalDistance > this->maxRange && this->maxRange > 0.f) && !this->moveAttack) ||
                this->targetDead) && this->chaseTimeMax > 0.f) || (this->chaseTimeMax == 0.f && this->targetDead)) && this->engaged <= 0.f)
            {
                if (this->targetDead && this->resetTime < this->resetTimeFollower)
                {
                    findNewTarget(manager);
                    this->resetTime += timer;
                }
                else
                {
                    if (this->follower)
                        this->originalPosition = MathLib::getPointRandom(this->targetFollow->model->getPosition(PositionRegion::prCenter), this->followerRange * 0.5f, 0.f, 360.f, this->targetFollow->movement->getAngle());

                    this->triggered = false;
                    if (this->chaseTimeMax > 0.f && this->unit->manager->resetUnitChase)
                        this->isReseting = true;

                    this->resetTime = 0.f;
                    this->resetTimeTeleport = 0.f;

                    if ((this->follower || !this->moveAttack) && this->chaseTimeMax > 0.f)
                        this->unit->movePoint(this->originalPosition);

                    if (this->unit->useDialog)
                        this->unit->dialog->encounter = true;
                }
            }
            else if (!this->targetDead)
            {
                if (!this->unit->disabled && this->target->invulnerabilityTimer <= 0.f)
                    for (auto& intelligenceAbility : this->intelligenceAbilities)
                    {
                        if (intelligenceAbility.range >= targetDistance && targetSighted &&
                            (intelligenceAbility.minimumRange == -1.f || intelligenceAbility.minimumRange <= targetDistance) &&
                            ((intelligenceAbility.healthLesserThan <= 0) || (intelligenceAbility.healthLesserThan / 100.f > Stats::statsPercentual(this->unit->stats, Stats::ValueType::vtHealth))))
                        {
                            this->unit->movement->exceptions.clear();
                            this->unit->onKeyPress(this->target->model->getPosition(PositionRegion::prCenter), intelligenceAbility.key);
                            this->engaged = this->engagedTimeMax;
                            this->chaseTime = (this->resetChaseWhenAttacks) ? 0.f : this->chaseTime;
                        }
                    }

                if (this->kiteRange > 0.f)
                {
                    if (this->kiteInterval > 0.f)
                        this->kiteInterval -= timer;
                    else
                        this->kiteInterval = 0.f;

                    if (!this->unit->movement->getMoving())
                    {
                        float targetDistance = calculateDistance(this->target->model->getPosition(PositionRegion::prCenter), this->unit->model->getPosition(PositionRegion::prCenter));
                        if (this->kiteRange >= targetDistance)
                        {
                            if (this->kiteCooldownMax == 0.f || (this->kiteCooldownMax > 0.f && this->kiteInterval == 0.f))
                            {
                                this->kiteInterval = this->kiteCooldownMax;
                                this->kiteAngle = this->unit->movement->calculateAngle(this->target->model->getPosition(PositionRegion::prDefault), this->unit->model->getPosition(PositionRegion::prDefault));
                                sf::Vector2f kitePositionTargetNew = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prDefault), this->kiteAngle, this->kiteDistance);
                                if (targetDistance < calculateDistance(this->target->model->getPosition(PositionRegion::prCenter), kitePositionTargetNew))
                                    this->kitePositionTarget = kitePositionTargetNew;
                            }
                            this->unit->movePoint(this->kitePositionTarget);
                        }
                    }
                }    
            }
        }
    }

    this->alertCooldown = (this->alertCooldown > 0.f) ? this->alertCooldown - timer : 0.f;
    this->engaged = (this->engaged > 0.f) ? this->engaged - timer : 0.f;

    return true;
}

float Intelligence::calculateDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition)
{
    sf::Vector2f position(beginPosition.x - endPosition.x, beginPosition.y - endPosition.y);

    if (position.y < 0.f)
        position.y = position.y * (-1.f);
    if (position.x < 0.f)
        position.x = position.x * (-1.f);

    return sqrt((position.y * position.y) + (position.x * position.x));
}

bool Intelligence::findNewTarget(Manager &manager)
{
    Unit *target = nullptr;
    float distance = 0.f;

    for (auto &unitIndex : manager.units)
    {
        float currentDistance = calculateDistance(unitIndex->model->getPosition(PositionRegion::prCenter),
                                                  this->unit->model->getPosition(PositionRegion::prCenter));

        bool targetSighted = this->unit->sight->targetSighted(unitIndex, this->unit->model->getPosition(PositionRegion::prSight));
     
        if (unitIndex->hiddenTimer <= 0.f && !unitIndex->invisible && targetSighted &&
            unitIndex->owner != this->unit->owner && unitIndex->alive && !unitIndex->npc && currentDistance <= this->minRange && unitIndex != this->unit)
            if (currentDistance < distance || target == nullptr)
            {
                distance = currentDistance;
                target = unitIndex;
            }
    }

    if (target != nullptr)
        this->lockTarget(*target);

    return true;
}

bool Intelligence::lockTarget(Unit &target)
{
    if (target.etherealTimer > 0.f || target.sliding > 0.f || target.getId() == this->unit->getId() || this->taunted || this->unit->owner == target.owner)
        return false;

    if (this->target && this->target->aggroPriority < target.aggroPriority)
        return false;

    if (!this->isReseting && this->active)
    {
        this->chaseTime = 0.f; 
        this->engaged = this->engagedTimeMax;

        if (MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), target.model->getPosition(PositionRegion::prCenter)) > this->minRange && !this->unit->snared)
        {
            this->unit->movePoint(target.model->getPosition(PositionRegion::prCenter));
            return true;
        }
        else if (!this->unit->sight->targetSighted(&target, this->unit->model->getPosition(PositionRegion::prSight)))
            return false;

        if (!this->unit->silent && !this->triggered && this->alertCooldown <= 0.f && this->unit->hiddenTimer <= 0.f && !this->unit->checkInvisibility())
        {
            SpecialEffect* specialEffect = new SpecialEffect(this->unit->manager);
            specialEffect->load(constant::getField(this->unit->manager->constantList, "HUD-ALERT-TARGET-SFX"), this->unit->model->getPosition(PositionRegion::prDefault));
            specialEffect->setTarget(this->unit);
            specialEffect->position = "overhead";
            specialEffect->propertyType = SpecialEffectProperty::sepCombat;
            specialEffect->limitedTime = true;
            specialEffect->timeLimitMax = specialEffect->model->getAnimationTime("stand");
            this->unit->manager->addSpecialEffect(*specialEffect);
            this->unit->manager->playSound(constant::getField(this->unit->manager->constantList, "HUD-ALERT-TARGET-SOUND"));
            this->alertCooldown = this->alertCooldownMax;
        }  
        
        this->surpriseTime = !this->triggered ? 0.5f : this->surpriseTime;
        this->target = &target;
        this->triggered = true;
        this->targetDead = false;
        if (this->unit->useDialog)
            if (this->unit->dialog->encounter)
                this->unit->dialog->showMessage("ATTACK", -1);
    }

    return true;

}

bool Intelligence::isSurpriseAttack(Unit* unit)
{
    return (this->surpriseTime > 0.f);
}
