#include "passiveSmartBag.hpp"
#include "../../combat/damage.hpp"
#include "../../manager.hpp"

PassiveSmartBag::PassiveSmartBag()
{
    this->healthMinimum = 0.1f;
    this->energyMinimum = 0.1f;
}
PassiveSmartBag::~PassiveSmartBag()
{
    this->destroyAbilities();
}

std::string PassiveSmartBag::getField(std::string fieldName)
{
    if (fieldName == "health-minimum")
        return TextLib::floatToString(this->healthMinimum * 100.f, 2);
    if (fieldName == "energy-minimum")
        return TextLib::floatToString(this->energyMinimum * 100.f, 2);

    return Passive::getField(fieldName);
}

bool PassiveSmartBag::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->healthMinimum = jsonFile.value("health-minimum", 0.1f);
    this->energyMinimum = jsonFile.value("energy-minimum", 0.1f);
    
    return true;
}

bool PassiveSmartBag::update(float timer)
{
    return Passive::update(timer);
}
bool PassiveSmartBag::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    if (this->unit != this->manager->hud->owner)
        return false;

    std::list<Item*> itemMemory;
    itemMemory.clear();
    
    if (Stats::statsPercentual(this->unit->stats, Stats::ValueType::vtHealth) <= this->healthMinimum)
    {
        for (auto& item : this->manager->hud->owner->player->storage->listItems)
            if ((item->potionType == "health" || item->potionType == "both") && item->useAbility)
            {
                item->ability->unit = this->unit;
                item->ability->available = true;
                item->ability->subAbility = true;

                if (item->ability->cast(this->unit->stats->energy, this->unit->model->getPosition(PositionRegion::prCenter), this->unit->model->getPosition(PositionRegion::prCenter)))
                    item->stack--;

                item->ability->available = false;
                item->ability->subAbility = false;

                if (item->stack <= 0)
                {
                    if (this->manager->hud->storageEnabled)
                        this->manager->hud->closeStorage();

                    item->drop();
                    item->oldOwner = this->unit;
                    item->picked = true;
                    item->deathrattle = true;
                    this->manager->hud->owner->player->storage->listItems.remove(item);
                }

                break;
            }
    }

    if (Stats::statsPercentual(this->unit->stats, Stats::ValueType::vtEnergy) <= this->energyMinimum)
    {
        for (auto& item : this->manager->hud->owner->player->storage->listItems)
            if ((item->potionType == "energy" || item->potionType == "both") && item->useAbility)
            {
                item->ability->unit = this->unit;
                item->ability->available = true;
                item->ability->subAbility = true;

                bool success = (item->ability->cast(this->unit->stats->energy, this->unit->model->getPosition(PositionRegion::prCenter), this->unit->model->getPosition(PositionRegion::prCenter)));

                if (item->consumible && success)
                    item->stack--;

                item->ability->available = false;
                item->ability->subAbility = false;

                if (item->stack <= 0)
                {
                    if (this->manager->hud->storageEnabled)
                        this->manager->hud->closeStorage();

                    item->drop();
                    item->picked = true;
                    item->deathrattle = true;
                    this->manager->hud->owner->player->storage->listItems.remove(item);
                }    

                if (success)
                    break;
            }
    }        

    itemMemory.clear();


    return true;
}
