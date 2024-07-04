#include "skillAmbush.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillAmbush::SkillAmbush()
{
    this->range = 500.f;
    this->castingTimeMax = 0.f;
    this->buffName = "";
}

SkillAmbush::~SkillAmbush()
{
    this->manager->log->append("Destroying skillAmbush...");
}

std::string SkillAmbush::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillAmbush::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->buffName = Json::getString(jsonFile.value("buff-name", ""));
    this->range = jsonFile.value("range", 500.f);

    return true;
}

bool SkillAmbush::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {

        this->triggered = true;
        this->active = false;

        Unit* target = nullptr;
        float furthestDistance = 0.f;

        if (this->buffName != "")
            for (auto& unitIndex : this->manager->units)
            {
                float distance = MathLib::getDistance(this->unit->model->getPosition(), unitIndex->model->getPosition());
                if (distance == 0.f || (distance <= this->range))
                    for (auto& sessionIndex : unitIndex->sessions)
                        if (sessionIndex->active && sessionIndex->parent->unit == this->unit && sessionIndex->parent->getName() == this->buffName)
                        {
                            target = !target || furthestDistance < distance ? unitIndex : target;
                            furthestDistance = target == unitIndex ? distance : furthestDistance;
                            sessionIndex->active = false;
                            break;
                        }
            }       

        if (target)
        {
            this->positionEnd = target->model->getPosition();

            this->unit->model->sprite->setPosition(sf::Vector2f(this->positionEnd.x - this->unit->model->sprite->getGlobalBounds().width / 2.f,
                this->positionEnd.y - this->unit->model->sprite->getGlobalBounds().height / 2.f));

            if (this->particles.color.a > 0)
                this->unit->model->generateParticles(PositionRegion::prCenter,
                    false,
                    this->particles.color,
                    this->particles.count,
                    this->particles.duration,
                    this->particles.size);

            this->manager->playSound(this->soundName);

            for (auto& debuffIndex : this->buffs)
                debuffIndex->addSession(target, true, nullptr, this->positionBegin);

            if (target->intelligence && target->intelligence->target)
            {
                target->intelligence->target = nullptr;
                target->intelligence->targetDead = true;
                target->movement->setMoving(false);
            }
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
        }
    }

    return true;
}

