#include "skillTeleport.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillWormHole::SkillWormHole()
{
    this->castingTimeMax = 0.f;
    this->distance = 0.f;
    this->scale = 0.f;
    this->duration = 0.f;
    this->sfxActive = false;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->abilityDash = "";
    this->specialEffectBeam = "";
    this->specialEffectOwnerAnimation = "";
    this->beam = nullptr;
    this->specialEffect = nullptr;
    this->owner = nullptr;
}

SkillWormHole::~SkillWormHole()
{
    this->manager->log->append("Destroying skillWormHole...");
}

std::string SkillWormHole::getField(std::string fieldName)
{
    if (fieldName == "distance")
        return TextLib::floatToString(this->distance + this->getAttributesValue("distance"), 0);
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 2);

    return AbilityActive::getField(fieldName);
}

bool SkillWormHole::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->distance = jsonFile.value("distance", 0.f);
    this->scale = jsonFile.value("scale", 1.f);
    this->soundName = Json::getString(jsonFile.value("sound-name",""));
    this->durationMax = jsonFile.value("duration", 0.f);
    this->abilityDash = Json::getString(jsonFile.value("ability-dash", ""));
    this->specialEffectBeam = Json::getString(jsonFile.value("special-effect-beam", ""));
    this->specialEffectOwnerAnimation = Json::getString(jsonFile.value("special-effect-owner-animation", ""));

    return true;
}

bool SkillWormHole::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {

        this->triggered = true;

        this->positionBegin = this->unit->model->getPosition(PositionRegion::prCenter);

        this->positionEnd = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                   this->positionEnd,
                                                                   this->distance + this->getAttributesValue("distance"),
                                                                   true);

        bool teleportSuccess = true;

        teleportSuccess = (this->unit->movement->getMovementSpeedTotal() > 0.f && !this->unit->snared);

        if (teleportSuccess)
        {
            this->duration = 0;

            this->positionBegin = this->unit->model->getPosition(PositionRegion::prDefault);

            Ability::specialEffect(this->specialEffectTexture, this->soundName,
                                   this->unit->model->getPosition(PositionRegion::prCenter),
                                   0.f,
                                   this->scale);

            if (this->specialEffectBeam != "")
            {
                SpecialEffect* specialEffect = new SpecialEffect(this->manager, false, false);
                specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                specialEffect->load(this->specialEffectBeam, this->unit->model->getPosition(PositionRegion::prDefault));
                specialEffect->setTarget(this->unit);
                specialEffect->position = "";
                specialEffect->model->sprite->setScale(1.f, 1.f);
                specialEffect->scale = 1.f;

                specialEffect->isBeam = true;
                specialEffect->positionBegin = this->positionBegin;
                specialEffect->unitEnd = this->unit;

                this->beam = specialEffect;
                this->manager->addSpecialEffect(*specialEffect);
            }

            if (this->specialEffectOwnerAnimation != "")
            {
                SpecialEffect* specialEffect = new SpecialEffect(this->manager, false, false);
                specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                specialEffect->load(this->unit->model->filename, this->unit->model->getPosition(PositionRegion::prDefault));
                specialEffect->model->sprite->setScale(this->unit->model->sprite->getScale().x , this->unit->model->sprite->getScale().y);
                specialEffect->scale = this->unit->model->sprite->getScale().x;
                specialEffect->animation = this->specialEffectOwnerAnimation;
                specialEffect->model->moveCenter();

                this->owner = specialEffect;
                this->manager->addSpecialEffect(*specialEffect);
            }

            for (auto &buffIndex : this->buffs)
                buffIndex->addSession(this->unit);

            for (auto& ability : this->abilities)
                if (ability->getName() == this->abilityDash)
                {
                    ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
                    break;
                }

            this->cooldownTime = this->cooldownMax - (this->durationMax + this->getAttributesValue("duration"));
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
            this->duration = 0.f;
            this->active = false;
            return false;
        }
    }

    if (this->active && this->duration < this->durationMax + this->getAttributesValue("duration"))
        this->duration += timer;  
        
    else if (this->active && this->duration >= this->durationMax + this->getAttributesValue("duration"))
    {
        Ability::specialEffect(this->specialEffectTexture, this->soundName,
                               this->unit->model->getPosition(PositionRegion::prCenter),
                               0.f,
                               this->scale);

        for (auto& ability : this->abilities)
            if (ability->getName() == this->abilityDash)
            {
                ability->cast(this->unit->stats->energy, this->positionEnd, this->positionBegin);
                break;
            }

        this->duration = 0.f;
        this->active = false;
        this->sfxActive = true;
        this->cooldownTime = 0.f;
    }

    if (this->sfxActive && !this->active)
    {
        for (auto& ability : this->abilities)
            if (ability->getName() == this->abilityDash && !ability->active && ability->triggered)
            {
                for (auto& buffIndex : this->buffs)
                    buffIndex->deactivateAllSessions();

                if (this->beam)
                {
                    this->beam->active = false;
                    this->beam = nullptr;
                }

                if (this->owner)
                {
                    this->owner->active = false;
                    this->owner = nullptr;
                }

                this->sfxActive = false;
                break;
            }

        this->unit->ethereal = false;
    }
        

    return true;
}

