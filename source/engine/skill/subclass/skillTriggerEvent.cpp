#include "skillTriggerEvent.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillTriggerEvent::SkillTriggerEvent()
{
    this->soundName = "";
    this->gameContext = "";
}

SkillTriggerEvent::~SkillTriggerEvent()
{
    this->manager->log->append("Destroying skillTriggerEvent...");
}

std::string SkillTriggerEvent::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillTriggerEvent::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name",""));
    this->gameContext = Json::getString(jsonFile.value("game-context", ""));

    return true;
}

bool SkillTriggerEvent::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        this->manager->playSound(this->soundName);
        this->manager->gameContext = this->gameContext != "" ? this->gameContext : this->manager->gameContext;
        this->manager->triggerCallEvent = true;
    }

    return true;
}

