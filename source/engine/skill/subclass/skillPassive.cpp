#include "skillPassive.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"

SkillPassive::SkillPassive()
{
    this->duration = 0.f;
    this->durationMax = 60.f;
    this->soundName = "";
}

SkillPassive::~SkillPassive()
{
    this->manager->log->append("Destroying skillPassive...");

}

std::string SkillPassive::getField(std::string fieldName)
{
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 2);

    if (fieldName == "passive" && this->passives.size() > 0)
        return "\n" + this->manager->hud->descriptionLoader(nullptr, nullptr, this->passives.at(0));
   
    return AbilityActive::getField(fieldName);
}

bool SkillPassive::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->durationMax = jsonFile.value("duration", 60.f);
    this->soundName = jsonFile.value("sound-name", "");

    return true;
}

bool SkillPassive::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->manager->playSound(this->soundName);
        this->duration = this->durationMax + this->getAttributesValue("duration");
        this->triggered = true;
        for (auto& passive : this->passives)
        {
            passive->cooldownTime = passive->cooldownMax;
            passive->available = true;
        }
    }

    if (this->duration > 0.f)
        this->duration -= timer;

    this->active = (this->duration > 0.f);

    if (!this->active)
    {
        for (auto& passive : this->passives)
            passive->available = false;

        return true;
    }  
    else
        this->cooldownTime = 0.f;    

    return true;
}
