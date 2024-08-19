#include "portal.hpp"
#include "../manager.hpp"
#include "../library/mathLib.hpp"

Portal::Portal(sf::IntRect region)
{
    this->region = region;
    this->regionFloat.height = region.height;
    this->regionFloat.width = region.width;
    this->regionFloat.top = region.top;
    this->regionFloat.left = region.left;
    this->enabled = true;
    this->defaultPortal = false;
    this->direction = -1;
    this->cooldown = 0.f;
    this->cooldownParticlesMax = 0.10f;
    this->cooldownParticles = 0.f;
    this->walkable = true;
    this->active = true;
    this->speed = sf::Vector2f(0.f, 0.f);
    this->damageValue = 0.f;
    this->type = PortalType::ptNone;
    this->generated = false;
    this->spell = "";
    this->unitDataList.clear();
}

Portal::~Portal()
{

}

bool Portal::update(Manager *manager, float timer)
{
    if (!this->active && !this->enabled)
        return false;

    switch (this->type)
    {
        case PortalType::ptGenerator:
        {
            if (manager->groupCount(this->group) == 0 && this->cooldown < this->cooldownMax)
                this->cooldown += timer;
            else if (manager->groupCount(this->index) == 0 && this->cooldown >= this->cooldownMax)
            {
                Unit* unit = new Unit(this->unitName,
                    sf::Vector2f(this->region.left, this->region.top),
                    this->owner,
                    manager);
                unit->group = this->index;
                unit->summonedPortal = true;
                unit->intelligence->moveAttack = true;
                unit->movePoint(this->target);
                manager->addUnit(*unit);
                this->cooldown = 0.f;

            }

            break;
        }

        case PortalType::ptRail:
        {
            for (auto& unitDataIndex : this->unitDataList)
            {
                unitDataIndex.duration -= timer;
                if (unitDataIndex.duration <= 0.f)
                {
                    if (unitDataIndex.unit && unitDataIndex.unit->railActive)
                    {
                        unitDataIndex.unit->stats->movementSpeedBonus -= manager->globalSettings.railSpeed;
                        unitDataIndex.unit->railActive = false;
                    } 

                    unitDataIndex.unit = nullptr;
                }                    
            }

            this->unitDataList.erase(std::remove_if(this->unitDataList.begin(),
                                                    this->unitDataList.end(),
                                                    [](UnitData unitDataIndex) {return unitDataIndex.duration <= 0.f; }),
                                                    this->unitDataList.end());

            break;
        }
    }

    return true;
}

bool Portal::updateUnitData(Unit* target)
{
    if (!target)
        return false;

    for (auto& unitDataIndex : this->unitDataList)
        if (unitDataIndex.unit == target)
        {
            unitDataIndex.duration = 0.3f;
            return true;
        }

    if (!target->railActive)
    {
        this->unitDataList.emplace_back(UnitData{ target, 0.3f });

        switch (this->type)
        {
            case PortalType::ptRail:
            {
                target->railActive = true;
                target->stats->movementSpeedBonus += target->manager->globalSettings.railSpeed;

                break;
            }
        }
    } 

    return true;
}
