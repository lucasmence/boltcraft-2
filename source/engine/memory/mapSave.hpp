#include <SFML/Graphics.hpp>
#include <string>
#include <list>
#include <vector>
#include "../combat/stats.hpp"

#pragma once

#ifndef MAPSAVE_HPP
#define MAPSAVE_HPP

class MapUnit
{
    public:
        std::string name;
        sf::Vector2f position;
        std::vector<std::string> itemDrops;
        float health;
        int owner;

        MapUnit();
        ~MapUnit();

};

class MapMerchant
{
    public:
        std::string name;
        sf::Vector2f position;
        std::list<std::string> stock;
        int gold;
        int itemsBrought;

        MapMerchant();
        ~MapMerchant();

};

class MapItem
{
    public:
        std::string name;
        sf::Vector2f position;
        int stack;
        float cooldown;

        MapItem();
        ~MapItem();

};

class MapSave
{
    public:
        bool enabled;
        std::string name;
        std::list<MapUnit*> units;
        std::list<MapItem*> items;
        std::list<MapMerchant*> merchants;
        std::list<bool> activatedTriggers;
        float time;
        float timeMax;

        MapSave();
        ~MapSave();

};

class AbilityCooldown
{
    public:
        float cooldownTime;
        int hotkey;

        AbilityCooldown();
        ~AbilityCooldown();
};

class StatsTransition
{
    public:
        int index;
        Stats::Stats *stats;
        std::list<AbilityCooldown> cooldown;
        std::list<std::string> itemsData;

        StatsTransition();
        ~StatsTransition();
};

#endif
