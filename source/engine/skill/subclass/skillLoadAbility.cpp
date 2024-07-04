#include "skillLoadAbility.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillLoadAbility::SkillLoadAbility()
{
    this->stageAbility = true;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->soundName = "";
    this->stage = 0;
    this->stopMovementDefault = false;
    this->stopMovementFinal = false;
    this->autoAngle = true;
    this->disableCancelling = false;
    this->castingTimeDefault = 0.f;
    this->soundNameDefault = "";
    this->animationDefault = "";
    this->resetAttributeTime = 0.f;
    this->resetAttributeTimeMax = 0.5f;
    this->abilityCastLoop = 0.f;
    this->abilityCastLoopTimer = 0.f;
    this->rangeAngle = 0.f;
    this->rangeAngleLoop = 0.f;
    this->rangeAngleCurrent = 0.f;
    this->rangeAngleCenter = 0.f;
    this->rangeAngleDistance = 0.f;
    this->regionAngle = 0.f;
    this->angleSpeed = 0.f;
    this->currentAngle = 0.f;
    this->directionLocked = false;
    this->angleLocked = false;
    this->originalPosition = sf::Vector2f(0.f, 0.f);
}

SkillLoadAbility::~SkillLoadAbility()
{
    this->manager->log->append("Destroying skillLoadAbility...");
}

std::string SkillLoadAbility::getField(std::string fieldName)
{
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 2);
    if (fieldName == "ability-cast-loop")
        return TextLib::floatToString(this->abilityCastLoop, 2);

    return AbilityActive::getField(fieldName);
}

bool SkillLoadAbility::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->durationMax = jsonFile.value("duration", 0.f);
    this->silence = jsonFile.value("silence", true);
    this->keyPressing = jsonFile.value("key-pressing", true);
    this->resetAttributeTimeMax = jsonFile.value("reset-attribute-time", 0.f);
    this->abilityCastLoop = jsonFile.value("ability-cast-loop", 0.f);
    this->rangeAngle = jsonFile.value("range-angle", 0.f);
    this->rangeAngleLoop = jsonFile.value("range-angle-loop", 0.f);
    this->angleSpeed = jsonFile.value("angle-speed", 0.f);
    this->stopMovementFinal = jsonFile.value("stop-movement-final", false);
    this->autoAngle = jsonFile.value("auto-angle", true);
    this->disableCancelling = jsonFile.value("disable-cancelling", false);
    this->directionLocked = jsonFile.value("direction-locked", false);
    this->angleLocked = jsonFile.value("angle-locked", false);

    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->attributeLoad = Json::getString(jsonFile.value("attribute-load", ""));

    this->cooldownTime = this->cooldownMax;

    this->stopMovementDefault = this->stopMovement;
    this->castingTimeDefault = this->castingTime;
    this->soundNameDefault = this->soundName;
    this->animationDefault = this->animation;

    return true;
}

bool SkillLoadAbility::update(float timer)
{
    AbilityActive::update(timer);

    if (!this->unit->alive)
        return false;

    if (this->active)
    {
        switch (this->stage)
        {
            case 0:
            {
                this->initialCast();
                break;
            }

            case 1:
            {
                this->finalCast(timer);
                break;
            }  
        }

        if (this->active && this->duration < this->durationMax + this->getAttributesValue("duration") && this->stage == 1)
            this->duration += timer;

        this->updateLoadCharge(timer);
        
        this->active = ((this->duration < this->durationMax + this->getAttributesValue("duration") || this->durationMax <= 0.f) && this->stage == 1 && ((this->silence && this->unit->chargingAbility == this && this->unit->active) || (!this->silence)) && !this->unit->enchanted);

        if (!this->active)
        {
            if (this->abilityCastLoop <= 0.f && this->disableCancelling)
                this->triggerAbility();

            this->reset();
            this->cooldownTime = 0.f;
            this->duration = 0.f;
            this->stage = 0;
            for (auto& weaponIndex : this->unit->weapons)
                if (weaponIndex.model)
                    weaponIndex.model->animationName = "";
        }
    }
    else
        if (this->resetAttributeTimeMax > 0.f && this->resetAttributeTime < this->resetAttributeTimeMax)
        {
            this->resetAttributeTime += timer;
            if (this->resetAttributeTime >= this->resetAttributeTimeMax)
            {
                this->resetAttributeTime = this->resetAttributeTimeMax;
                this->abilities.at(0)->setAttributeUpdateLock(false);
            }
        }

    return true;
}

bool SkillLoadAbility::updateLoadCharge(float timer)
{
    if (this->loadTimeMax + this->getAttributesValue("load-time") <= this->duration || !this->active || this->stage != 1)
        return true;

    this->loadValue += 100.f * timer / (this->loadTimeMax + this->getAttributesValue("load-time"));
    this->loadTime += timer;

    if (this->animationWeapon != "")
    {
        for (auto& weaponIndex : this->unit->weapons)
            if (weaponIndex.model)
            {
                weaponIndex.model->playAnimation(this->animationWeapon, this->unit->movement->getAngle(), timer, true);
                weaponIndex.model->animationName = this->animationWeapon;
            }  
    }
        
    if (this->attributeLoad == "")
        return true;

    Stats::addOrSetAttribute(Stats::AttributeType::atAttribute, this->unit->stats, int(this->loadValue), this->attributeLoad, false);

    return true;
}

bool SkillLoadAbility::initialCast()
{
    if (this->triggered || this->abilities.size() <= 0)
        return false;

    this->reset();

    if (this->directionLocked)
    {
        this->originalPosition = this->getPosition(false, true);
        if (this->rangeAngle != 0.f)
            this->rangeAngleCurrent = -this->rangeAngle / 2.f;
        this->rangeAngleCenter = this->unit->movement->calculateAngle(this->positionBegin, this->originalPosition);
        this->rangeAngleDistance = MathLib::getDistance(this->positionBegin, this->originalPosition);
    }

    this->currentAngle = this->unit->movement->calculateAngle(this->positionBegin, this->positionEnd);
    if (this->angleLocked)
        this->regionAngle = this->currentAngle;
        
    if (this->disableCancelling)
        this->available = false;

    this->manager->playSound(this->soundName);

    this->abilities.at(0)->setAttributeUpdateLock(false);
    this->abilities.at(0)->updateAttributes();
    
    if (!this->subAbility)
    {
        this->icon = this->abilities.at(0)->icon;
        this->caption = this->abilities.at(0)->caption;
        this->description = this->abilities.at(0)->description;

        this->updateTooltip = true;
    } 

    this->energyCost = 0.f;
    this->cooldownMax = this->abilities.at(0)->cooldownMax;

    this->triggered = true;
    this->stage = 1;
    this->cooldownTime = 0.f;
    this->triggerCastEvent = false;

    for (auto& buff : this->buffs)
        buff->addSession(this->unit);

    if (this->silence)
        this->unit->chargingAbility = this;

    this->stopMovement = false;
    this->castingTime = 0.f;
    this->soundName = "";
    if (this->animationDefault == "")
        this->animation = "none";

    return true;
}

bool SkillLoadAbility::finalCast(float timer)
{
    if (this->autoAngle && this->unit == this->manager->hud->owner)
        this->unit->movement->setAngle(this->unit->movement->calculateAngle(this->unit->model->getPosition(PositionRegion::prCenter), this->getPosition()));

    if (this->abilityCastLoop > 0.f)
    {
        this->abilityCastLoopTimer += timer;
        if (this->abilityCastLoopTimer >= this->abilityCastLoop)
        {
            this->triggerAbility();
            this->abilityCastLoopTimer = 0.f;
        }
    }

    if (!this->keyPressing && !this->triggered && !this->silence)
    {
        this->reset();
        return true;
    }  

    if (this->triggered && !this->keyPressing)
        return false;

    if ((this->keyPressing && 
        ((this->unit->player->control->hotkeyPressed == this->hotkey && this->unit->player->control->controlMode == ControlMode::cmDefault) ||
         (this->unit->player->control->controlMode == ControlMode::cmJoystick && 
             (this->unit->player->control->hotkeyPressed == this->hotkey || this->unit->player->control->hotkeyPressedMouse == this->hotkey))) &&
        !this->unit->intelligence->active) ||
        (this->unit->intelligence->active && this->duration < this->loadTimeMax + this->getAttributesValue("load-time")))
    {
        this->cooldownTime = this->cooldownMax;
        return false;
    }
      
    if (this->abilityCastLoop <= 0.f)
        this->triggerAbility();

    this->reset();
    return true;
}

sf::Vector2f SkillLoadAbility::getPosition(bool updateAngle, bool firstCast)
{
    sf::Vector2f position = this->getPositionMath(updateAngle, firstCast);

    if (this->angleSpeed > 0.f)
    {
        float angleNormal = MathLib::getAngle(this->unit->model->getPosition(PositionRegion::prCenter), position),
            angleInverted = MathLib::alwaysPositive(angleNormal - 360.f),
              angleFinal = MathLib::alwaysPositive(angleNormal - this->currentAngle) > 180.f && MathLib::alwaysPositive(angleNormal - this->currentAngle) > MathLib::alwaysPositive(angleInverted - this->currentAngle) ? -1 : 1;

        if (angleNormal > this->currentAngle)
            this->currentAngle += (this->angleSpeed * angleFinal);
        else
            this->currentAngle -= (this->angleSpeed * angleFinal);

        this->currentAngle = this->currentAngle >= 360.f ? this->currentAngle - 360.f : (this->currentAngle < 0.f ? this->currentAngle + 360.f : this->currentAngle);

        return MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), this->currentAngle, MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), position));
    }

    return position;
}

sf::Vector2f SkillLoadAbility::getPositionMath(bool updateAngle, bool firstCast)
{
    if (this->directionLocked && !firstCast)
    {
        if (this->rangeAngle > 0.f && this->rangeAngleLoop > 0.f)
        {
            sf::Vector2f resultPosition = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), this->rangeAngleCenter + this->rangeAngleCurrent, this->rangeAngleDistance);

            if (!updateAngle)
                return resultPosition;

            this->rangeAngleCurrent += this->rangeAngleLoop;
            
            if ((this->rangeAngleCurrent > this->rangeAngle / 2.f && this->rangeAngleLoop > 0.f) || (this->rangeAngleCurrent < -this->rangeAngle / 2.f && this->rangeAngleLoop < 0.f))
                this->rangeAngleCurrent = -this->rangeAngle / 2.f;

            return resultPosition;
        }
        else
            return this->originalPosition;
    }

    if (this->angleLocked)
        return MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), this->regionAngle, 100.f);

    if (this->unit->intelligence->target && this->unit->intelligence->active && (!this->unit->hero || this->unit->player->type != playerType::ptHuman))
        return this->unit->intelligence->target->model->getPosition(PositionRegion::prCenter);

    return this->manager->getMousePosition();
}

bool SkillLoadAbility::triggerAbility()
{
    this->abilities.at(0)->setAttributeUpdateLock(false);
    this->abilities.at(0)->setAttributeUpdate(true);
    this->abilities.at(0)->updateAttributes();
    this->abilities.at(0)->setAttributeUpdateLock(true);
    this->abilities.at(0)->cast(this->unit->stats->energy, this->unit->model->getPosition(PositionRegion::prCenter), this->getPosition(true));
    this->unit->setInvisibility(false);

    if (this->abilities.at(0)->getEnergyCost() > 0.f && Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats) < this->abilities.at(0)->getEnergyCost())
        this->reset();

    return true;
}

bool SkillLoadAbility::reset()
{
    if (!this->subAbility)
    {
        this->icon = this->iconDefault;
        this->caption = this->captionDefault;
        this->description = this->descriptionDefault;
       
        this->updateTooltip = true;
    }

    this->cooldownMax = this->cooldownMaxDefault;
    this->energyCost = this->energyCostDefault;
      
    this->stage = 0;
    this->duration = 0.f;
    this->cooldownTime = 0.f;
    this->loadValue = 1.f;
    this->loadTime = 0.f;
    this->triggerCastEvent = true;

    Stats::addOrSetAttribute(Stats::AttributeType::atAttribute, this->unit->stats, 0, this->attributeLoad, false);
    
    this->triggered = true;
    this->active = false;   

    for (auto& buff : this->buffs)
        buff->removeAllSessions();

    if (this->silence)
        this->unit->chargingAbility = nullptr;

    this->stopMovement = this->stopMovementDefault;
    this->castingTime = this->castingTimeDefault;
    this->soundName = this->soundNameDefault;
    this->animation = this->animationDefault;
    this->resetAttributeTime = 0.f;
    this->abilityCastLoopTimer = this->abilityCastLoop;

    if (this->stopMovementFinal)
        this->unit->movement->setMoving(false);

    if (this->disableCancelling)
        this->available = true;

    return true;
}
