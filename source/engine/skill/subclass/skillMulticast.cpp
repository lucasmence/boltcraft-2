#include "skillMulticast.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"

SkillMulticast::SkillMulticast()
{
    this->soundName = "";
}

SkillMulticast::~SkillMulticast()
{
    this->manager->log->append("Destroying skillMulticast...");

}

std::string SkillMulticast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}


bool SkillMulticast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = jsonFile.value("sound-name", "");

    return true;
}

bool SkillMulticast::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        if (this->particles.color.a > 0)
            this->unit->model->generateParticles(PositionRegion::prCenter,
                                                 false,
                                                 this->particles.color,
                                                 this->particles.count,
                                                 this->particles.duration,
                                                 this->particles.size);
        this->triggered = true;
        this->active = false;
        this->manager->playSound(this->soundName);
        for (auto& ability : this->abilities)
            ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
    }

    return true;
}
