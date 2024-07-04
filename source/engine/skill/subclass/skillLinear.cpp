#include "skillLinear.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillLinear::SkillLinear()
{
    this->missile = nullptr;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->childrenActivation = false;
    this->triggerAbilityOnCast = false;
    this->buffActivateExceptList.clear();
    this->abilityTriggerKill.clear();
}

SkillLinear::~SkillLinear()
{
    this->manager->log->append("Destroying skillLinear...");

    this->abilityTriggerKill.clear();
    this->buffActivateExceptList.clear();
}

std::string SkillLinear::getField(std::string fieldName)
{
    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);
}

bool SkillLinear::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->triggerAbilityOnCast = jsonFile.value("trigger-ability-on-cast", false);

    if (jsonFile["ability-trigger-kill"].size() > 0)
    {
        this->abilityTriggerKill.clear();

        for (int fieldIndex = 0; fieldIndex < jsonFile["ability-trigger-kill"].size(); fieldIndex++)
            this->abilityTriggerKill.push_back(jsonFile["ability-trigger-kill"][fieldIndex].value("value", ""));
    }

    if (this->missileData.buffActivateExceptBuffName != "" && jsonFile["buff-activate-except-list"].size() > 0)
    {
        this->buffActivateExceptList.clear();

        for (int fieldIndex = 0; fieldIndex < jsonFile["buff-activate-except-list"].size(); fieldIndex++)
            this->buffActivateExceptList.push_back(jsonFile["buff-activate-except-list"][fieldIndex].value("value", ""));
    }

    return true;
}

bool SkillLinear::update(float timer)
{
    AbilityActive::update(timer);
    
    if ((!this->triggered) && this->active)
    {
        this->manager->playSound(this->soundName);

        this->triggered = true;
        this->updateBuffsExceptionGroup();

        this->generateParticles(this->unit);

        Missile *missile =  new Missile(this->missileData, this->positionBegin, this->unit);
        missile->target(this->positionEnd, this->missileData.selfAngle);
        missile->data.efficiency = this->efficiency;
        missile->data.weaponDamage = this->weaponDamage;
        missile->energyCost = this->energyCost;
        missile->abilityTriggerKill = this->abilityTriggerKill;
        missile->origin = this->getName();
        missile->abilityOwner = this;

        missile->buffs = this->buffs;
        missile->abilities = this->abilities;

        manager->addMissile(*missile);

        this->missile = missile;

        if (this->useBonus)
            missile->data.damage += missile->data.damage * this->unit->stats->attackDamageBonus;

        if (this->memoryData != nullptr)
        {
            missile->data.target = this->memoryData->target;
            missile->reloadBeamPosition();
        }  

        this->active = (this->childrenActivation);

        if (this->triggerAbilityOnCast)
        {
            missile->actionCastAbilities(nullptr);
            missile->abilityActive = false;
        }

    }

    if (this->useBonus && this->unit->stats)
        this->cooldownMaxBonus = this->unit->stats->attackSpeedBonus;

    return true;
}

bool SkillLinear::updateBuffsExceptionGroup()
{
    for (auto &text : this->buffActivateExceptList)
        for (auto &buffIndex : this->buffs)
            if (buffIndex->getName() == text)
                buffIndex->group = 1;

    this->buffActivateExceptList.clear();

    return false;
}

bool SkillLinear::setAttributeUpdateLock(bool value)
{
    AbilityActive::setAttributeUpdateLock(value);
    this->missileData.updateAttributeLock = value;

    return true;
}

bool SkillLinear::updateAttributes(int chargeValue)
{
    AbilityActive::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    missiles::updateAttributes(this->missileData, this->unit->stats);

    return true;
}

