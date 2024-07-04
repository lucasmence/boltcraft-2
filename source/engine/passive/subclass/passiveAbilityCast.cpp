#include "passiveAbilityCast.hpp"
#include "../../library/mathLib.hpp"
#include "../../manager.hpp"

PassiveAbilityCast::PassiveAbilityCast()
{
    this->autoCastLoop = 0.f;
    this->autoCastLoopCurrent = 0.f;
    this->rangeMinimum = 0.f;
    this->rangeProp = 0.f;
    this->targetSelf = true;
    this->targetEnemy = true;
    this->targetAlly = true;
    this->targetPoint = false;
    this->triggerValueList.clear();
}
PassiveAbilityCast::~PassiveAbilityCast()
{
    this->triggerValueList.clear();
    this->destroyAbilities();
}

std::string PassiveAbilityCast::getField(std::string fieldName)
{
    if (fieldName == "auto-cast-loop")
        return TextLib::floatToString(this->autoCastLoop, 2);
    
    if (fieldName == "abilities-count")
        if (this->abilities.size() >= 0)
            return boost::lexical_cast<std::string>(this->abilities.size());

    if (fieldName == "buffs-count")
        if (this->buffs.size() >= 0)
            return boost::lexical_cast<std::string>(this->buffs.size());

    for (auto& triggerValue : this->triggerValueList)
        if (fieldName == "trigger-value-" + triggerValue.field)
            return TextLib::floatToString(triggerValue.value * 100.f, 2);

    return Passive::getField(fieldName);
}

bool PassiveAbilityCast::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->autoCastLoop = jsonFile.value("auto-cast-loop", 0.f);
    this->rangeMinimum = jsonFile.value("range-minimum", 0.f);
    this->rangeProp = jsonFile.value("range-prop", 0.f);
    this->targetSelf = jsonFile.value("target-self", true);
    this->targetAlly = jsonFile.value("target-ally", true);
    this->targetEnemy = jsonFile.value("target-enemy", true);
    this->targetPoint = jsonFile.value("target-point", false);

    for (int fieldIndex = 0; fieldIndex < jsonFile["buff"].size(); fieldIndex++)
        this->buffsName.push_back(jsonFile["buff"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities"].size(); fieldIndex++)
        this->abilitiesName.push_back(jsonFile["abilities"][fieldIndex].value("value", ""));

    this->loadTriggerValue(jsonFile);

    return true;
}

bool PassiveAbilityCast::loadTriggerValue(json& jsonFile)
{
    for (int fieldIndex = 0; fieldIndex < jsonFile["trigger-value"].size(); fieldIndex++)
        this->triggerValueList.emplace_back(AbilityTriggerValue{jsonFile["trigger-value"][fieldIndex].value("field", ""),
                                                                jsonFile["trigger-value"][fieldIndex].value("value", 1.f)});
        
    return true;
}

bool PassiveAbilityCast::update(float timer)
{
    if (!Passive::update(timer) || !this->available)
        return false;

    if (this->autoCastLoop <= 0.f)
        return true;

    this->autoCastLoopCurrent += timer;
    if (this->autoCastLoopCurrent >= this->autoCastLoop)
    {
        if (this->rangeProp > 0.f && !this->manager->worldMap->checkForNearbyProp(this->unit, this->rangeProp))
            return false;

        this->autoCastLoopCurrent = 0.f;
        this->data.unitValue = this->unit;
        this->abilityCast();
    }

    return true;
}

bool PassiveAbilityCast::checkTarget()
{
    for (auto& ability : this->abilities)
        if (ability->getName() == this->data.source)
            return false;

    for (auto& buff : this->buffs)
        if (buff->getName() == this->data.source)
            return false;

    if (this->data.unitValue != this->unit && this->targetSelf && !this->targetAlly && !this->targetEnemy)
        this->data.unitValue = this->unit;

    if (this->data.unitValue == nullptr)
        return false;

    if (this->data.unitValue == this->unit && !this->targetSelf)
        return false;

    if (this->data.unitValue->owner == this->unit->owner && this->data.unitValue != this->unit && !this->targetAlly)
        return false;

    if (this->data.unitValue->owner != this->unit->owner && !this->targetEnemy)
        return false;

    if (this->rangeMinimum > 0.f && MathLib::getDistance(this->data.unitValue->model->getPosition(), this->unit->model->getPosition()) < this->rangeMinimum)
        return false;

    if (this->rangeProp > 0.f && !this->manager->worldMap->checkForNearbyProp(this->unit, this->rangeProp))
        return false;

    return true;
}

bool PassiveAbilityCast::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    if (!this->checkTarget())
        return false;

    for (auto& triggerValue : this->triggerValueList)
    {
        for (auto& abilityIndex : this->abilities)
            abilityIndex->setField(triggerValue.field, Data{ 0, data.floatValue * triggerValue.value, "", false });            

        for (auto& buffIndex : this->buffs)
            buffIndex->setField(triggerValue.field, Data{ 0, data.floatValue * triggerValue.value, "", false });
    }  

    this->abilityCast();

    return true;
}

bool PassiveAbilityCast::abilityCast()
{
    for (auto& abilityIndex : this->abilities)
    {
        AbilityMemoryData* memoryDataTemp = new AbilityMemoryData;
        memoryDataTemp->target = this->data.unitValue;
        abilityIndex->memoryData = memoryDataTemp;

        sf::Vector2f position = this->data.unitValue->model->getPosition(PositionRegion::prCenter);
        if (this->targetPoint)
            position = this->unit->getMousePosition();

        abilityIndex->available = true;
        abilityIndex->cast(this->unit->stats->energy,
                           this->unit->model->getPosition(PositionRegion::prCenter),
                           position);
    }

    for (auto& buffIndex : this->buffs)
    {
        buffIndex->available = true;
        buffIndex->addSession(this->data.unitValue);
    }      

    return true;
}
