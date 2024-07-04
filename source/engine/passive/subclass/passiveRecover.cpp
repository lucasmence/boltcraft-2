#include "passiveRecover.hpp"
#include "../../combat/damage.hpp"

PassiveRecover::PassiveRecover()
{
    this->intervalTimeMax = 1.f;
    this->intervalTime = 0.f;
    this->healthPerSecond = 0.f;
    this->healthPercentage = true;
}
PassiveRecover::~PassiveRecover()
{
    this->destroyAbilities();
}

std::string PassiveRecover::getField(std::string fieldName)
{
    if (fieldName == "health-per-second")
        return TextLib::floatToString(this->healthPerSecond, 2);
    if (fieldName == "interval")
        return TextLib::floatToString(this->intervalTimeMax, 2);

    return Passive::getField(fieldName);
}

bool PassiveRecover::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->healthPerSecond = jsonFile.value("health-per-second", 0.f);
    this->healthPercentage = jsonFile.value("health-percentage", true);
    this->intervalTimeMax = jsonFile.value("interval", 1.f);
    
    return true;
}
bool PassiveRecover::update(float timer)
{
    if (this->active)
    {
        this->intervalTime += timer;
        if (this->intervalTime < this->intervalTimeMax)
            return Passive::update(timer);
        
        this->intervalTime = 0.f;

        if (Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats) <= this->unit->stats->health)
            return false;

        float value = this->healthPerSecond * this->intervalTimeMax;
        if (this->healthPercentage)
            value = (Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats) * (value / 100.f));
        
        Damage::heal(this->manager,
                     value,
                     this->unit->model->getPosition(PositionRegion::prTop),
                     this->unit->getId(),
                     this->unit);
    }

    return Passive::update(timer);
}
bool PassiveRecover::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;


    return true;
}
