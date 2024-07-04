#include "passiveChestAlarm.hpp"
#include "../../manager.hpp"

PassiveChestAlarm::PassiveChestAlarm()
{
    this->range = 500.f;
}
PassiveChestAlarm::~PassiveChestAlarm()
{
    this->destroyAbilities();
}

std::string PassiveChestAlarm::getField(std::string fieldName)
{
    return Passive::getField(fieldName);
}

bool PassiveChestAlarm::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->range = jsonFile.value("range", 500.f);
    
    return true;
}
bool PassiveChestAlarm::update(float timer)
{
    return Passive::update(timer);
}
bool PassiveChestAlarm::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    for (auto& unitIndex : this->manager->units)
        if (this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->range && unitIndex->owner == this->unit->owner)
            unitIndex->movePoint(this->unit->model->getPosition(PositionRegion::prCenter));       

    return true;
}