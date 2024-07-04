#include "player.hpp"
#include <iostream>

Player::Player(int id, std::string name, playerType type, Manager* manager)
{
    this->gold = 0;
    this->id = id;
    this->multiplayerId = -1;
    this->name = name;
    this->type = type;
    this->control = new Control(this->id, manager);
    this->storage = new Storage(manager, this);
    this->canControl = true;
    this->statistics.customData.clear();
}

Player::~Player()
{
    delete this->control;
    delete this->storage;
}

bool Statistics::addDamage(float value, Damage::DamageType damageType, statisticsDamageCondition damageCondition, bool critical)
{
    switch (damageType)
    {
    case Damage::DamageType::dtMagical:
        {
            if (damageCondition == statisticsDamageCondition::sdcDealt)
            {
                this->magicalDamageDealt += value;
                if (critical)
                    this->magicalDamageCriticalDealt += value;
            }
            else
                this->magicalDamageTaken += value;

            break;
        }

        case Damage::DamageType::dtPhysical:
        {
            if (damageCondition == statisticsDamageCondition::sdcDealt)
            {
                this->physicalDamageDealt += value;
                if (critical)
                    this->physicalDamageCriticalDealt += value;
            }
            else
                this->physicalDamageTaken += value;

            break;
        }

        case Damage::DamageType::dtPure:
        {
            if (damageCondition == statisticsDamageCondition::sdcDealt)
                this->pureDamageDealt += value;
            else
                this->pureDamageTaken += value;

            break;
        }
    }

    if (damageCondition == statisticsDamageCondition::sdcDealt)
    {
        this->damageDealt += value;
        if (critical)
            this->damageCriticalDealt += value;
    }
    else
        this->damageTaken += value;

    return true;
}
bool Statistics::addCustomField(std::string field, float value)
{
    for (auto& data : this->customData)
        if (data.field == field)
        {
            data.value += value;
            return true;
        }
    
    this->customData.emplace_back(StatisticsCustomData{field, value});
    return true;
}
