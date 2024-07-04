#include "skillSacrifice.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillSacrifice::SkillSacrifice()
{
    this->castingTimeMax = 0.f;
    this->distance = 0.f;
    this->random = false;
    this->missileSource = "";
    this->triggerValueList.clear();
    this->unitMap.clear();
}

SkillSacrifice::~SkillSacrifice()
{
    this->manager->log->append("Destroying skillSacrifice...");
    this->triggerValueList.clear();
}

std::string SkillSacrifice::getField(std::string fieldName)
{
    if (fieldName == "distance")
        return TextLib::floatToString(this->distance + this->getAttributesValue("distance"), 0);

    for (auto& triggerValue : this->triggerValueList)
        if (fieldName == "trigger-value-" + triggerValue.field)
            return TextLib::floatToString((triggerValue.value + this->getAttributesValue(triggerValue.field)) * 100.f, 2);

    return AbilityActive::getField(fieldName);
}

bool SkillSacrifice::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->useSpecialEffect = (this->specialEffectTexture != "none");

    this->distance = jsonFile.value("distance", 0.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->random = jsonFile.value("random", false);

    for (int fieldIndex = 0; fieldIndex < jsonFile["unit-map"].size(); fieldIndex++)
        this->unitMap.emplace_back(UnitMap { jsonFile["unit-map"][fieldIndex].value("unit", ""), jsonFile["unit-map"][fieldIndex].value("energy-restore", 0.f) });

    this->loadTriggerValue(jsonFile);

    return true;
}

bool SkillSacrifice::loadTriggerValue(json& jsonFile)
{
    for (int fieldIndex = 0; fieldIndex < jsonFile["trigger-value"].size(); fieldIndex++)
        this->triggerValueList.emplace_back(SacrificeTriggerValue{ jsonFile["trigger-value"][fieldIndex].value("field", ""),
                                                                   jsonFile["trigger-value"][fieldIndex].value("data", ""),
                                                                   jsonFile["trigger-value"][fieldIndex].value("value", 1.f) });

    return true;
}

bool SkillSacrifice::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {

        this->triggered = true;
        this->active = false;
        bool missileFound = false;
        float energyRestore = 0.f;

        Unit* target = nullptr;

        if (random)
        {
            std::vector<Unit*> targetList;
            targetList.clear();

            for (auto& unit : manager->units)
                if (!target && unit->alive && unit->owner == this->unit->owner && !unit->hero && unit != this->unit && unit->etherealTimer <= 0.f &&
                    MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter)),
                        0.f, this->distance))
                    targetList.emplace_back(unit);

            if (targetList.size() > 0)
                target = targetList.at(MathLib::getRandomNumber(0, targetList.size() - 1));
            targetList.clear();
        }
        else
            for (auto& unit : manager->units)
                if (!target && unit->alive && unit->owner == this->unit->owner && !unit->hero && unit != this->unit && unit->etherealTimer <= 0.f &&
                    unit->model->sprite->getGlobalBounds().contains(this->positionEnd.x, this->positionEnd.y) && 
                    MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter)),
                    0.f, this->distance))
                {
                    bool unitFound = this->unitMap.size() <= 0;
                    
                    if (!unitFound)
                        for (auto& unitMap : this->unitMap)
                            if (unitMap.unit == unit->getName())
                            {
                                energyRestore = unitMap.energyRestore;
                                unitFound = true;
                                break;
                            }

                    if (!unitFound)
                        break;

                    target = unit;
                    break;
                }

        if (target)
        {
            for (auto& triggerValue : this->triggerValueList)
            {
                float dataValue = 0.f;

                if (triggerValue.data == "max-health")
                    dataValue = Stats::getAttribute(Stats::AttributeType::atHealthMax, target->stats);
                else if (triggerValue.data == "health")
                    dataValue = Stats::getAttribute(Stats::AttributeType::atHealth, target->stats);

                for (auto& abilityIndex : this->abilities)
                    abilityIndex->setField(triggerValue.field, Data{ 0, dataValue * (triggerValue.value + this->getAttributesValue(triggerValue.field)), "", false });

                for (auto& buffIndex : this->buffs)
                    buffIndex->setField(triggerValue.field, Data{ 0, dataValue * (triggerValue.value + this->getAttributesValue(triggerValue.field)), "", false });
            }

            this->positionEnd = target->model->getPosition(PositionRegion::prCenter);
            target->stats->health = 0.f;
            target = nullptr;

            for (auto& buffIndex : this->buffs)
                buffIndex->addSession(this->unit);

            for (auto& ability : this->abilities)
                ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);

            this->manager->playSound(this->soundName);

            Ability::specialEffect(this->specialEffectTexture, "",
                                   this->positionEnd,
                                   0.f,
                                   1.f);

            this->generateParticles(this->unit);

            if (energyRestore > 0.f)
                this->unit->stats->energy += energyRestore;
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
        }
    }

    return true;
}

