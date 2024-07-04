#include "skillSummonMove.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillSummonMove::SkillSummonMove()
{
    this->unitName = "";
    this->specialEffectTexture = "";
}

SkillSummonMove::~SkillSummonMove()
{
    this->manager->log->append("Destroying skillSummonMove...");
}

std::string SkillSummonMove::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillSummonMove::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->unitName = Json::getString(jsonFile.value("unit", ""));

    return true;
}

bool SkillSummonMove::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        bool moved = false;
        int index = 0;

        for (auto& unitIndex : this->manager->units)
            if (unitIndex->player == this->unit->player && unitIndex->getName() == this->unitName)
            {
                unitIndex->intelligence->target = nullptr;
                unitIndex->intelligence->targetDead = true;

                sf::Vector2f finalPosition = this->positionEnd;
                
                if (index > 0)
                    finalPosition = MathLib::getPointRandom(this->positionEnd, 96.f, 32.f, 360.f, unitIndex->movement->getAngle());

                if (MathLib::getDistance(unitIndex->model->getPosition(), unit->model->getPosition()) >= 600.f)
                {
                    sf::Vector2f positionSpawn = MathLib::getPointRandom(this->unit->model->getPosition(), 96.f, 32.f, 360.f, unitIndex->movement->getAngle());

                    unitIndex->model->sprite->setPosition(sf::Vector2f(positionSpawn.x - unitIndex->model->sprite->getGlobalBounds().width * 0.5f,
                                                                       positionSpawn.y - unitIndex->model->sprite->getGlobalBounds().height * 0.5f));
                    unitIndex->movement->setMoving(false);
                }

                unitIndex->movePoint(finalPosition);

                moved = true;
                index++; 
            }

        if (moved && this->specialEffectTexture != "")
            sfxlib::add(this->manager,
                        this->specialEffectTexture,
                        "",
                        this->positionEnd,
                        "",
                        0.f,
                        1.f,
                        0.f,
                        false,
                        false,
                        nullptr,
                        true,
                        true,
                        true);

       
    }

    return true;
}

