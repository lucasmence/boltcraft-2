#include "skillSubstitution.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillSubstitution::SkillSubstitution()
{
    this->range = 500.f;
    this->castingTimeMax = 0.f;
    this->cameraShakeTrigger = 0.f;
}

SkillSubstitution::~SkillSubstitution()
{
    this->manager->log->append("Destroying skillSubstitution...");
}

std::string SkillSubstitution::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillSubstitution::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->range = jsonFile.value("range", 500.f);
    this->cameraShakeTrigger = jsonFile.value("camera-shake-trigger", 0.f);

    return true;
}

bool SkillSubstitution::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {

        this->triggered = true;
        this->active = false;

        Unit* target = nullptr;

        if (MathLib::getDistance(this->positionBegin, this->positionEnd) <= this->range)
            for (auto& unitIndex : this->manager->units)
                if (unitIndex->alive && unitIndex != this->unit  && unitIndex->model->sprite->getGlobalBounds().contains(this->positionEnd))
                {
                    target = unitIndex;
                    break;
                }      

        if (target)
        {
            this->positionBegin = this->unit->model->getPosition();
            this->positionEnd = target->model->getPosition();

            this->unit->model->sprite->setPosition(sf::Vector2f(this->positionEnd.x - this->unit->model->sprite->getGlobalBounds().width / 2.f,
                                                                this->positionEnd.y - this->unit->model->sprite->getGlobalBounds().height / 2.f));

            target->model->sprite->setPosition(sf::Vector2f(this->positionBegin.x - this->unit->model->sprite->getGlobalBounds().width / 2.f,
                                                            this->positionBegin.y - this->unit->model->sprite->getGlobalBounds().height / 2.f));

            if (this->particles.color.a > 0)
            {
                this->unit->model->generateParticles(PositionRegion::prCenter,
                                                     false,
                                                     this->particles.color,
                                                     this->particles.count,
                                                     this->particles.duration,
                                                     this->particles.size);

                target->model->generateParticles(PositionRegion::prCenter,
                                                 false,
                                                 this->particles.color,
                                                 this->particles.count,
                                                 this->particles.duration,
                                                 this->particles.size);
            }

            this->manager->playSound(this->soundName);

            this->manager->shakeCameraSet(this->cameraShakeTrigger);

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

