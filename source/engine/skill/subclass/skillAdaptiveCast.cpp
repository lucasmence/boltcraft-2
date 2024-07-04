#include "skillAdaptiveCast.hpp"
#include "../skillpack.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillAdaptiveCast::SkillAdaptiveCast()
{
    this->range = 0.f;
    this->radius = 0.f;
    this->health = 0.f;
    this->weaponColorTrigger = false;
    this->cooldownCheckMax = 0.5f;
    this->cooldownCheck = 0.f;
    this->abilitiesPreview.clear();
    this->abilitiesPreviewName.clear();
}

SkillAdaptiveCast::~SkillAdaptiveCast()
{
    this->manager->log->append("Destroying skillAdaptiveCast...");

    this->abilitiesPreviewName.clear();
    for (auto& ability : this->abilitiesPreview)
        this->manager->delAbility(*ability);
    this->abilitiesPreview.clear();
}

std::string SkillAdaptiveCast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillAdaptiveCast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->range = jsonFile.value("range", 0.f);
    this->radius = jsonFile.value("radius", 0.f);
    this->health = jsonFile.value("health", 0.f);
    this->cooldownCheckMax = jsonFile.value("cooldown-check", 0.15f);
    this->weaponColorTrigger = jsonFile.value("weapon-color-trigger", false);  

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities-preview"].size(); fieldIndex++)
        this->abilitiesPreviewName.push_back(jsonFile["abilities-preview"][fieldIndex].value("value", ""));

    return true;
}

bool SkillAdaptiveCast::updateAbilities()
{
    if (this->updateSubAbilities)
    {
        for (auto& ability : this->abilitiesPreview)
        {
            ability->unit = this->unit;
            ability->available = (this->unit != nullptr);
            ability->updateSubAbilities = true;
            ability->attributeUpdate = true;
        }
    }

    if (this->abilitiesPreviewName.size() > 0 && this->abilitiesPreview.size() <= 0)
        for (auto& abilityName : this->abilitiesPreviewName)
        {
            Ability* ability;
            ability = SkillPack::load(abilityName);
            ability->manager = this->manager;
            ability->hotkey = this->hotkey;
            ability->unit = this->unit;
            ability->subAbility = true;
            ability->triggerCastEvent = false;
            this->abilitiesPreview.push_back(ability);
            this->manager->addAbility(*ability);
        }

    AbilityActive::updateAbilities();

    return true;
}

bool SkillAdaptiveCast::update(float timer)
{
    AbilityActive::update(timer);

    if (this->weaponColorTrigger)
    {
        this->cooldownCheck += timer;
        if (this->cooldownCheck >= this->cooldownCheckMax)
        {
            this->cooldownCheck = 0.f;
            for (auto& weaponIndex : this->unit->weapons)
            {
                if (weaponIndex.model)
                {
                    if (this->checkRange(this->unit->getMousePosition()) && weaponIndex.model)
                        weaponIndex.model->colorChangeTrigger(sf::Color(255, 100, 100, 255));
                    else
                        weaponIndex.model->colorChangeTrigger(sf::Color(255, 255, 255, 255));
                }
            }     
        }
    }

    if (!this->triggered && this->active && this->abilities.size() > 0)
    {
        this->triggered = true;
        this->active = false;

        Ability* abilitySelected = this->getAbility(this->abilities);

        if (this->range > 0.f && this->radius > 0.f)
            abilitySelected = this->checkRange(this->positionEnd) ? this->abilities.front() : abilitySelected;
        else if (this->health > 0.f)
            abilitySelected = this->checkHealth() ? this->abilities.front() : abilitySelected;

        abilitySelected->triggerCastEvent = !this->triggerCastEvent;
        abilitySelected->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);

        if (abilitySelected->animationWeapon != "")
            for (auto& weaponIndex : this->unit->weapons)
                if (weaponIndex.model)
                    weaponIndex.model->playAnimation(abilitySelected->animationWeapon, this->unit->movement->getAngle(), 0.01f, true);
    }

    return true;
}

bool SkillAdaptiveCast::cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    bool castSuccessful = AbilityActive::cast(energyMax, positionBegin, positionEnd);
    if (castSuccessful && this->abilitiesPreview.size() > 0)
        this->getAbility(this->abilitiesPreview)->cast(energyMax, positionBegin, positionEnd);
    return castSuccessful;
}

Ability* SkillAdaptiveCast::getAbility(std::vector<Ability*> list)
{
    if (list.size() <= 0)
        return nullptr;

    Ability* abilitySelected = list.back();

    if (this->range > 0.f && this->radius > 0.f)
        abilitySelected = this->checkRange(this->positionEnd) ? list.front() : abilitySelected;
    else if (this->health > 0.f)
        abilitySelected = this->checkHealth() ? list.front() : abilitySelected;

    return abilitySelected;
}

bool SkillAdaptiveCast::checkRange(sf::Vector2f position)
{
    sf::Vector2f positionRange = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), MathLib::getAngle(this->unit->model->getPosition(PositionRegion::prCenter), position), this->range);

    for (auto& unitIndex : this->manager->units)
        if (unitIndex->owner != this->unit->owner && unitIndex->alive)
            if (MathLib::getDistance(positionRange, unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->radius)
            {
                return true;
                break;
            }

    return false;
}

bool SkillAdaptiveCast::checkHealth()
{
    return (Stats::getAttribute(Stats::AttributeType::atHealth, this->unit->stats) > Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats) * this->health);
}
