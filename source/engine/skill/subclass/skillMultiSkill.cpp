#include "skillMultiSkill.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"

SkillMultiSkill::SkillMultiSkill()
{
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->isCombo = false;
    this->lockCasting = false;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->stage = -1;
    this->iconDefault = "";
    this->captionDefault = "";
    this->descriptionDefault = "";
    this->name = "multi-skill";

}

SkillMultiSkill::~SkillMultiSkill()
{
    this->manager->log->append("Destroying skillMultiSkill...");
}

std::string SkillMultiSkill::getField(std::string fieldName)
{
    if (fieldName == "duration")
        return boost::lexical_cast<std::string>(this->durationMax);

    return AbilityActive::getField(fieldName);
}

bool SkillMultiSkill::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->durationMax = jsonFile.value("duration", 0.f);
    this->isCombo = jsonFile.value("is-combo", false);
    this->lockCasting = jsonFile.value("lock-casting", false);
    this->cooldownMaxDefault = this->cooldownMax;
    this->energyCostDefault = this->energyCost;
    this->iconDefault = this->icon;
    this->captionDefault = this->caption;
    this->descriptionDefault = this->description;

    if (this->isCombo)
        this->reset();

    return true;
}

bool SkillMultiSkill::update(float timer)
{

    AbilityActive::update(timer);
    if (this->active)
    {
        if (this->lockCasting && this->stage >= 0)
            this->available = this->abilities.at(this->stage)->available;

        this->stageUpdate(timer);

        if (!this->triggered)
            this->stageCast();

        if (this->duration < this->durationMax)
            this->duration += timer;

        if (this->cooldownCombo > 0.f)
            this->cooldownCombo -= timer;

        this->active = (this->duration <= this->durationMax && this->stage >= 0);

        this->stageUpdateSkill();

        if (!this->active)
            this->reset();
    }

    return true;
}

bool SkillMultiSkill::stageUpdateSkill()
{
    if (this->stage < 0)
        return false;

    this->icon = this->abilities.at(this->stage)->icon;
    this->caption = this->abilities.at(this->stage)->caption;
    this->description = this->abilities.at(this->stage)->description;
    this->cooldownMax = this->abilities.at(this->stage)->cooldownMax;
    this->energyCost = this->abilities.at(this->stage)->energyCost;
    this->animationWeapon = this->abilities.at(this->stage)->animationWeapon;
    this->animationWeapons = this->abilities.at(this->stage)->animationWeapons;
    this->weaponTrigger = this->abilities.at(this->stage)->weaponTrigger;
    this->updateTooltip = true;

    return true;
}

bool SkillMultiSkill::stageUpdate(float timer)
{
    if (this->stage < 0)
        return false;

    this->abilities.at(this->stage)->update(timer);

    return true;
}

bool SkillMultiSkill::stageCast()
{
    this->triggered = true;

    if (this->stage < 0)
        this->stage = 0;

    if (this->isCombo)
    {
        if (this->abilities.at(this->stage)->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd))
            this->duration = 0.f;
        
        if (this->stage + 1 >= this->abilities.size())
            this->reset();

        return true;
    }

    if (this->abilities.at(this->stage)->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd))
    {
        this->duration = 0.f;
        this->stage++;
    }

    if (this->stage >= this->abilities.size())
        this->reset();

    return true;
}

bool SkillMultiSkill::addStage(int value)
{

    if (this->stage + value < this->abilities.size() && this->cooldownCombo <= 0.f)
    { 
        this->stage += value;
        this->stageUpdateSkill();
        this->cooldownCombo = this->cooldownMax;
    }

    return true;
}

bool SkillMultiSkill::reset()
{
    if (this->isCombo && this->stage == 0)
        return false;

    this->triggered = true;
    this->active = false;
    this->duration = 0.f;
    this->cooldownTime = 0.f;
    this->updateTooltip = true;

    if (this->isCombo && this->abilities.size() > 0)
    {
        this->stage = 0;
        this->icon = this->abilities.at(this->stage)->icon;
        this->caption = this->abilities.at(this->stage)->caption;
        this->description = this->abilities.at(this->stage)->description;
        this->cooldownMax = this->abilities.at(this->stage)->cooldownMax;
        this->energyCost = this->abilities.at(this->stage)->energyCost;
        this->animationWeapon = this->abilities.at(this->stage)->animationWeapon;
        this->animationWeapons = this->abilities.at(this->stage)->animationWeapons;
        this->weaponTrigger = this->abilities.at(this->stage)->weaponTrigger;

        return true;
    }

    this->stage = -1;
    this->icon = this->iconDefault;
    this->caption = this->captionDefault;
    this->description = this->descriptionDefault;
    this->cooldownMax = this->cooldownMaxDefault;
    this->energyCost = this->energyCostDefault;

    return true;
}
