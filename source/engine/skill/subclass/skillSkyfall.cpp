#include "skillSkyfall.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../skillpack.hpp"

SkillSkyfall::SkillSkyfall()
{
    this->castingTimeMax = 0.f;
    this->distance = 0.f;
    this->scale = 0.f;
    this->delay = 0.f;
    this->airTime = 0.f;
    this->stage = 0;
    this->specialEffectTextureBegin = "";
    this->specialEffectTextureAirTime = "";
    this->specialEffectTextureEnd = "";
    this->soundNameBegin = "";
    this->soundNameEnd = "";

    this->abilitiesName.clear();
    this->abilities.clear();
}

SkillSkyfall::~SkillSkyfall()
{
    this->manager->log->append("Destroying skillSkyfall...");

    this->abilitiesName.clear();
    for (auto &ability : this->abilities)
        this->manager->delAbility(*ability);
    this->abilities.clear();
}

std::string SkillSkyfall::getField(std::string fieldName)
{

    if (fieldName == "distance")
        return boost::lexical_cast<std::string>(this->distance);
    if (fieldName == "delay")
        return boost::lexical_cast<std::string>(this->delay);
    if (fieldName == "air-time")
        return boost::lexical_cast<std::string>(this->airTime);

    return AbilityActive::getField(fieldName);

}

bool SkillSkyfall::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTextureBegin = Json::getString(jsonFile.value("special-effect-texture-begin",""));
    this->specialEffectTextureAirTime = Json::getString(jsonFile.value("special-effect-texture-air-time",""));
    this->specialEffectTextureEnd = Json::getString(jsonFile.value("special-effect-texture-end",""));

    this->soundNameBegin = Json::getString(jsonFile.value("sound-name-begin",""));
    this->soundNameEnd = Json::getString(jsonFile.value("sound-name-end",""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities"].size(); fieldIndex++)
        this->abilitiesName.push_back(jsonFile["abilities"][fieldIndex].value("value", ""));

    this->distance = jsonFile.value("distance",0.f);
    this->scale = jsonFile.value("scale", 1.f);
    this->delay = jsonFile.value("delay", 0.f);
    this->airTime = jsonFile.value("air-time", 1.f);

    return true;
}

bool SkillSkyfall::update(float timer)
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
                this->abilities.push_back(ability);
                this->manager->addAbility(*ability);
            }

        this->stage = 0;
        this->triggered = true;

        this->positionEnd = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                   this->positionEnd,
                                                                   this->distance,
                                                                   true);

        bool teleportSuccess = false;

        for (auto &terrain : manager->terrain)
            if (!teleportSuccess && terrain->allowTeleport && terrain->model->sprite->getGlobalBounds().contains(this->positionEnd))
                teleportSuccess = true;

        if (teleportSuccess)
            for (auto &prop : manager->props)
                if (teleportSuccess && prop->model->sprite->getGlobalBounds().contains(this->positionEnd))
                    teleportSuccess = false;

        teleportSuccess = (this->unit->movement->getMovementSpeedTotal() > 0.f && !this->unit->snared && !this->manager->blockMapTeleport);

        if (teleportSuccess)
        {
            this->manager->playSound(this->soundNameBegin);

            Ability::specialEffect(this->specialEffectTextureBegin, "",
                                   this->unit->model->getPosition(PositionRegion::prCenter),
                                   0.5f,
                                   this->scale);

            this->unit->pause = this->delay + this->airTime;
            this->stage = 1;
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
            this->active = false;
        }
    }

    if (this->active && this->unit->pause <= this->airTime && this->stage == 1)
    {
        Ability::specialEffect(this->specialEffectTextureAirTime, "",
                               this->unit->model->getPosition(PositionRegion::prCenter),
                               0.5f,
                               this->scale);

        this->unit->hiddenTimer = this->airTime;

        this->unit->model->sprite->setPosition(this->positionEnd);
        this->unit->model->safePosition = this->positionEnd;

        this->stage = 2;
    }

    if (this->active && this->unit->hiddenTimer == 0.f && this->stage == 2)
    {
        this->active = false;
        this->stage = 0;

        for (auto &buffIndex : this->buffs)
            buffIndex->addSession(this->unit);

        this->manager->playSound(this->soundNameEnd);

        Ability::specialEffect(this->specialEffectTextureEnd, "",
                               this->unit->model->getPosition(PositionRegion::prCenter),
                               0.5f,
                               this->scale);

        for (auto &ability : this->abilities)
            ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
    }

    return true;
}

