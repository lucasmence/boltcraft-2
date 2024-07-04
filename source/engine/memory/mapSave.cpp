#include "mapSave.hpp"
#include <iostream>

MapUnit::MapUnit()
{
    this->name = "";
    this->position = sf::Vector2f(0.f, 0.f);
    this->health = 0.f;
    this->owner = 0;
    this->itemDrops.clear();
}

MapUnit::~MapUnit()
{

}

MapMerchant::MapMerchant()
{
    this->name = "";
    this->position = sf::Vector2f(0.f, 0.f);
    this->stock.clear();
    this->gold = 0;
    this->itemsBrought = 0;
}

MapMerchant::~MapMerchant()
{

}


MapItem::MapItem()
{
    this->name = "";
    this->position = sf::Vector2f(0.f, 0.f);
    this->cooldown = 0.f;
    this->stack = 1;
}

MapItem::~MapItem()
{

}

MapSave::MapSave()
{
    this->enabled = true;
    this->name = "";
    this->units.clear();
    this->items.clear();
    this->merchants.clear();
    this->activatedTriggers.clear();
    this->time = 0.f;
    this->timeMax = 180.f;
}

MapSave::~MapSave()
{
    this->units.clear();
    this->items.clear();
    this->merchants.clear();
}

AbilityCooldown::AbilityCooldown()
{
    this->cooldownTime = 0.f;
    this->hotkey = 0;
}

AbilityCooldown::~AbilityCooldown()
{

}

StatsTransition::StatsTransition()
{
    Stats::Stats *stats = new Stats::Stats;
    this->stats = stats;
    this->index = 0;
    this->cooldown.clear();
    this->itemsData.clear();
}

StatsTransition::~StatsTransition()
{
    delete this->stats;

    this->cooldown.clear();
    this->itemsData.clear();
}
