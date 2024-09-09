#include "abilityActive.hpp"
#include "../manager.hpp"
#include "skillpack.hpp"

AbilityActive::AbilityActive()
{
    this->buffsName.clear();
    this->buffs.clear();
    this->abilitiesName.clear();
    this->abilities.clear();
    this->objectChild = nullptr;
    this->objectChildLastPosition = sf::Vector2f(0.f, 0.f);
    this->objectChildCollided = false;
    this->permanent = false;
    this->firstCast = false;
    this->abilityPreviewName = "";
    this->abilityPreview = nullptr;
}

AbilityActive::~AbilityActive()
{
    this->clearMemoryData();

    this->buffsName.clear();
    for (auto &debuffIndex : this->buffs)
        this->manager->delAbility(*debuffIndex);
    this->buffs.clear();

    this->abilitiesName.clear();
    for (auto &ability : this->abilities)
        this->manager->delAbility(*ability);
    this->abilities.clear();

    if (this->abilityPreview)
        this->manager->delAbility(*this->abilityPreview);

    if (this->passives.size() > 0)
        for (auto& passive : this->passives)
            this->manager->delPassive(*passive);
    this->passives.clear();
}

std::string AbilityActive::getField(std::string fieldName)
{
    this->subAbilitiesAvailable();

    if (fieldName == "abilities-count")
        if (this->abilities.size() >= 0)
            return boost::lexical_cast<std::string>(this->abilities.size());
    if (fieldName == "buffs-count")
        if (this->buffs.size() >= 0)
            return boost::lexical_cast<std::string>(this->buffs.size());

    return Ability::getField(fieldName);
}


bool AbilityActive::load(json& jsonFile)
{
    Ability::load(jsonFile);

    for (int fieldIndex = 0; fieldIndex < jsonFile["buff"].size(); fieldIndex++)
        this->buffsName.push_back(jsonFile["buff"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities"].size(); fieldIndex++)
        this->abilitiesName.push_back(jsonFile["abilities"][fieldIndex].value("value", ""));

    this->abilityPreviewName = jsonFile.value("ability-preview", "");

    return true;
}

bool AbilityActive::setAttributeUpdate(bool value)
{
    Ability::setAttributeUpdate(value);
    if (this->abilityPreview)
        this->abilityPreview->setAttributeUpdate(value);
    for (auto &ability : this->abilities)
        ability->setAttributeUpdate(value);
    for (auto &buff : this->buffs)
        buff->setAttributeUpdate(value);
    return true;
}

bool AbilityActive::updateAbilities()
{
    if (this->updateSubAbilities)
    {
        this->updateSubAbilities = false;

        for (auto& buff : this->buffs)
        {
            buff->unit = this->unit;
            buff->available = (this->unit != nullptr);
            buff->updateSubAbilities = true;
            buff->attributeUpdate = true;
        }

        for (auto& ability : this->abilities)
        {
            ability->unit = this->unit;
            ability->available = (this->unit != nullptr);
            ability->updateSubAbilities = true;
            ability->attributeUpdate = true;
        }

        if (this->abilityPreview)
        {
            this->abilityPreview->unit = this->unit;
            this->abilityPreview->available = (this->unit != nullptr);
            this->abilityPreview->updateSubAbilities = true;
            this->abilityPreview->attributeUpdate = true;
        }
    }

    if (!this->abilityPreview && this->abilityPreviewName != "")
    {
        Ability* ability;
        ability = SkillPack::load(this->abilityPreviewName);
        ability->manager = this->manager;
        ability->hotkey = this->hotkey;
        ability->unit = this->unit;
        ability->subAbility = true;
        ability->triggerCastEvent = false;
        this->abilityPreview = ability;
        this->manager->addAbility(*ability);
    }

    if (this->abilitiesName.size() > 0 && this->abilities.size() <= 0)
        for (auto& abilityName : this->abilitiesName)
        {
            Ability* ability;
            ability = SkillPack::load(abilityName);
            ability->manager = this->manager;
            ability->hotkey = this->hotkey;
            ability->unit = this->unit;
            ability->subAbility = true;
            ability->triggerCastEvent = false;
            this->abilities.push_back(ability);
            this->manager->addAbility(*ability);
        }

    if (this->buffsName.size() > 0 && this->buffs.size() <= 0)
        for (auto& debuffNameIndex : this->buffsName)
        {
            Buff* debuffIndex = (Buff*)SkillPack::load(debuffNameIndex);
            this->buffs.push_back(debuffIndex);

            Ability* ability;
            ability = debuffIndex;

            debuffIndex->manager = this->manager;
            debuffIndex->hotkey = this->hotkey;
            debuffIndex->unit = this->unit;
            debuffIndex->abilityParent = this;
            debuffIndex->triggerCastEvent = false;

            this->manager->addAbility(*ability);
        }

    return true;
}

bool AbilityActive::update(float timer)
{
    bool activated = Ability::update(timer);

    this->updateAbilities();

    return activated;
}

bool AbilityActive::cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (!this->firstCast)
    {
        this->firstCast = false;
        for (auto& ability : this->abilities) 
        {
            ability->available = true;
            ability->unit = this->unit;
            ability->blocked = false;
        }
        for (auto& buff : this->buffs)
        {
            buff->available = true;
            buff->unit = this->unit;
            buff->blocked = false;
        }
    }
    bool castSuccessful = Ability::cast(energyMax, positionBegin, positionEnd);
    if (castSuccessful && this->abilityPreview)
        this->abilityPreview->cast(energyMax, positionBegin, positionEnd);
    return castSuccessful;
}

bool AbilityActive::setAttributeUpdateLock(bool value)
{
    this->attributeUpdateLock = value;
    if (this->abilityPreview)
        this->abilityPreview->setAttributeUpdateLock(value);
    for (auto& ability : this->abilities)
        ability->setAttributeUpdateLock(value);
    for (auto& buff : this->buffs)
        buff->setAttributeUpdateLock(value);
    return true;
}

bool AbilityActive::updateAttributes(int chargeValue)
{
    Ability::updateAttributes(chargeValue);

    if (this->abilityPreview)
        this->abilityPreview->updateAttributes();
    for (auto& ability : this->abilities)
        ability->updateAttributes();
    for (auto& buff : this->buffs)
        buff->updateAttributes();

    return true;
}

bool AbilityActive::subAbilitiesAvailable()
{
    Ability::subAbilitiesAvailable();

    this->updateSubAbilities = true;
    this->attributeUpdate = true;
    if (this->abilityPreview)
        this->abilityPreview->attributeUpdate = true;
    for (auto& ability : this->abilities)
        ability->attributeUpdate = true;
    for (auto& buff : this->buffs)
        buff->attributeUpdate = true;

    this->updateAbilities();
    this->updateAttributes();

    for (auto& ability : this->abilities)
    {
        if (dynamic_cast<AbilityActive*>(ability) == 0)
            continue;

        dynamic_cast<AbilityActive*>(ability)->subAbilitiesAvailable();
    }

    if (this->abilityPreview)
        this->abilityPreview->subAbilitiesAvailable();

    return true;
}