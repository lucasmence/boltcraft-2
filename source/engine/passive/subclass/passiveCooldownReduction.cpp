#include "passiveCooldownReduction.hpp"

PassiveCooldownReduction::PassiveCooldownReduction()
{
	this->cooldownReductionValue = 0.f;
    this->cooldownReductionAbilityMinimum = 0.f;
    this->abilitiesDataLogic = true;
    this->abilitiesData.clear();
}
PassiveCooldownReduction::~PassiveCooldownReduction()
{
    this->destroyAbilities();
}

std::string PassiveCooldownReduction::getField(std::string fieldName)
{
    if (fieldName == "cooldown-reduction-value")
        return TextLib::floatToString(this->cooldownReductionValue, 2);
    if (fieldName == "cooldown-reduction-ability-minimum")
        return TextLib::floatToString(this->cooldownReductionAbilityMinimum, 2);

    return Passive::getField(fieldName);
}

bool PassiveCooldownReduction::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->abilitiesDataLogic = jsonFile.value("abilities-data-logic", true);
    this->cooldownReductionValue = jsonFile.value("cooldown-reduction-value", 0.f);
    this->cooldownReductionAbilityMinimum = jsonFile.value("cooldown-reduction-ability-minimum", 0.f);

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities-data"].size(); fieldIndex++)
        this->abilitiesData.push_back(jsonFile["abilities-data"][fieldIndex].value("value", ""));
    
    return true;
}
bool PassiveCooldownReduction::update(float timer)
{
    return Passive::update(timer);
}
bool PassiveCooldownReduction::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    for (auto& ability : this->unit->abilities)
        if ((ability->cooldownMax + ability->cooldownMaxBonus >= this->cooldownReductionAbilityMinimum) && this->checkAbilitiesData(ability->getName()))
            ability->cooldownTime += this->cooldownReductionValue;

    return true;
}

bool PassiveCooldownReduction::checkAbilitiesData(std::string name)
{
    if (this->abilitiesData.size() <= 0)
        return true;

    for (auto& abilityName : this->abilitiesData)
        if (abilityName == name && abilityName != this->data.source)
            return this->abilitiesDataLogic;

    return !this->abilitiesDataLogic;
}
