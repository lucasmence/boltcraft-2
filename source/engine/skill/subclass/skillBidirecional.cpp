#include "skillBidirecional.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../skillpack.hpp"

SkillBidirecional::SkillBidirecional()
{
    this->castingTimeMax = 0.f;
    this->range = 0.f;
    this->delay = 0.f;
    this->delayMax = 0.10f;
    this->stage = 0;

    this->abilitiesName.clear();
    this->abilities.clear();
}

SkillBidirecional::~SkillBidirecional()
{
    this->manager->log->append("Destroying skillBidirecional...");

    this->abilitiesName.clear();
    for (auto &ability : this->abilities)
        this->manager->delAbility(*ability);
    this->abilities.clear();
}

std::string SkillBidirecional::getField(std::string fieldName)
{

    if (fieldName == "range")
        return boost::lexical_cast<std::string>(this->range);
    if (fieldName == "delay")
        return boost::lexical_cast<std::string>(this->delayMax);

    return AbilityActive::getField(fieldName);

}


bool SkillBidirecional::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities"].size(); fieldIndex++)
        this->abilitiesName.push_back(jsonFile["abilities"][fieldIndex].value("value", ""));

    this->range = jsonFile.value("range",0.f);
    this->delayMax = jsonFile.value("delay", 0.10f);
    
    return true;
}

bool SkillBidirecional::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        if (this->abilitiesName.size() > 0 && this->abilities.size() <= 0)
            for (auto &abilityName : this->abilitiesName)
            {
                Ability *ability;
                ability = SkillPack::load(abilityName);
                ability->manager = this->manager;
                ability->hotkey = this->hotkey;
                ability->unit = this->unit;
                ability->triggerCastEvent = false;
                this->abilities.push_back(ability);
                this->manager->addAbility(*ability);
            }

        this->stage = 1;
        this->triggered = true;

        this->delay = 0.f;


    }

    if (this->active && this->delay >= this->delayMax && this->stage == 1)
    {
        this->active = false;
        this->stage = 0;

        this->positionBegin = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                     this->positionEnd,
                                                                     this->range,
                                                                     true);

        this->positionEnd = this->manager->getMousePosition();

        for (auto &buffIndex : this->buffs)
            buffIndex->addSession(this->unit);

        for (auto &ability : this->abilities)
            ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
    }
    else if (this->active && this->delay < this->delayMax && this->stage == 1)
        this->delay += timer;

    return true;
}

