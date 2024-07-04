#include "skillLockpicking.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillLockpicking::SkillLockpicking()
{
    this->soundName = "";
    this->chests.clear();
}

SkillLockpicking::~SkillLockpicking()
{
    this->manager->log->append("Destroying skillLockpicking...");
}

std::string SkillLockpicking::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillLockpicking::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name",""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["chests"].size(); fieldIndex++)
        this->chests.emplace_back(ChestType{ jsonFile["chests"][fieldIndex].value("name", ""), 
                                             jsonFile["chests"][fieldIndex].value("energy-cost", 0.f) });


    return true;
}

bool SkillLockpicking::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        Unit* chest = nullptr;
        ChestType type;

        for (auto& unitIndex : this->manager->units)
        {
            if (unitIndex != this->unit && unitIndex->model->sprite->getGlobalBounds().intersects(this->unit->model->sprite->getGlobalBounds()))
                for (auto& chestIndex : this->chests)
                    if (chestIndex.name == unitIndex->getName())
                    {
                        chest = unitIndex;
                        type = chestIndex;
                        break;
                    }

            if (chest)
                break;
        }

        if (chest)
        {
            if (Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats) >= type.energyCost)
            {
                chest->stats->health = -1.f;
                this->unit->stats->energy -= type.energyCost;
                this->manager->playSound(this->soundName);

                Damage::addFloatingText(this->manager,
                    "-" + TextLib::floatToString(type.energyCost, 0),
                    this->unit->model->getPosition(PositionRegion::prCenter),
                    FloatingTextType::fttEnergy,
                    this->unit->owner);
            }
            else
                Damage::addFloatingText(this->manager,
                    constant::getField(this->manager->constantList, "LOCKPICKING-NO-ENERGY", "HUD"),
                    this->unit->model->getPosition(PositionRegion::prCenter),
                    FloatingTextType::fttDialog,
                    this->unit->owner);                
        }
        else
            Damage::addFloatingText(this->manager,
                                    constant::getField(this->manager->constantList, "LOCKPICKING-NO-CHEST", "HUD"),
                                    this->unit->model->getPosition(PositionRegion::prCenter),
                                    FloatingTextType::fttDialog,
                                    this->unit->owner);
    }

    return true;
}

