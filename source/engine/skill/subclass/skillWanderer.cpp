#include "skillWanderer.hpp"
#include <time.h>
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillWanderer::SkillWanderer()
{
    this->chance = 0.f;
    this->distanceMax = 0.f;
    this->speedFactor = 0.5f;
    this->originalPosition = sf::Vector2f(-1.f, -1.f);
    this->leashed = true;
    this->unstoppable = false;
    this->ignoresOriginalPosition = false;
}

SkillWanderer::~SkillWanderer()
{
    this->manager->log->append("Destroying skillWanderer...");
}

bool SkillWanderer::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->chance = jsonFile.value("chance", 0.f);
    this->distanceMax = jsonFile.value("distance-max", 0.f);
    this->speedFactor = jsonFile.value("speed-factor", 0.5f);
    this->leashed = jsonFile.value("leashed", true);
    this->unstoppable = jsonFile.value("unstoppable", false);
    this->ignoresOriginalPosition = jsonFile.value("ignores-original-position", false);

    return true;
}

bool SkillWanderer::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active && ((!this->unit->intelligence->triggered && !this->unstoppable) || this->unstoppable) && !this->unit->movement->getMoving() && !this->unit->sleeping)
    {
        if ((this->originalPosition.x == -1 && this->originalPosition.y == -1) || this->ignoresOriginalPosition)
            this->originalPosition = this->unit->model->getPosition(PositionRegion::prDefault);
        
        this->triggered = true;
        this->active = false;

        int chanceValue = rand() % 100;
        if (chanceValue <= this->chance)
        {
            sf::Vector2f point = MathLib::getPointRandom(this->originalPosition, MathLib::getRandomNumber(this->distanceMax, this->distanceMax * 0.1f));

            float distance = MathLib::getDistance(this->originalPosition, point);

            if (distance > this->distanceMax && this->leashed)
                this->unit->movePoint(this->originalPosition, this->speedFactor);
            else
                this->unit->movePoint(point, this->speedFactor);
        }
    }

    return true;
}

