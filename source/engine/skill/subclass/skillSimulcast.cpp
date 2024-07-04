#include "skillSimulcast.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillSimulcast::SkillSimulcast()
{
    this->soundName = "";
    this->times = 1;
    this->rangeAngle = 0.f;
}

SkillSimulcast::~SkillSimulcast()
{
    this->manager->log->append("Destroying skillSimulcast...");

}

std::string SkillSimulcast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}


bool SkillSimulcast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = jsonFile.value("sound-name", "");
    this->rangeAngle = jsonFile.value("range-angle", 0.f);
    this->times = jsonFile.value("times", 1);

    return true;
}

bool SkillSimulcast::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;
        this->manager->playSound(this->soundName);

        float rangeAngleCurrent = 0.f;
        float rangeAngleCenter = this->unit->movement->calculateAngle(this->positionBegin, this->positionEnd);
        float rangeAngleDistance = MathLib::getDistance(this->positionBegin, this->positionEnd);

        for (int i = 0; i < this->times; i++)
        {
            sf::Vector2f resultPosition = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), rangeAngleCenter + rangeAngleCurrent, rangeAngleDistance);

            rangeAngleCurrent += this->rangeAngle;

            if ((rangeAngleCurrent > 360.f / 2.f && rangeAngle > 0.f) || (rangeAngleCurrent < -360.f / 2.f && rangeAngle < 0.f))
                rangeAngleCurrent = -360.f / 2.f;

            for (auto& ability : this->abilities)
                ability->cast(this->unit->stats->energy, this->positionBegin, resultPosition);
        }     
    }

    return true;
}
