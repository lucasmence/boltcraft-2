#include <list>
#include "item.hpp"

#pragma once

#ifndef INVENTORY_HPP
#define INVENTORY_HPP

struct WeaponInfo
{
    std::string abilityName = "";
    std::string weaponName = "";
    bool angle = false;
    sf::Vector2i flip = sf::Vector2i(0, 0);
    float rotation = 0.f;
    sf::Vector2f scale = sf::Vector2f(1.f, 1.f);
};

struct WeaponData
{
    std::vector<WeaponInfo> weapons = {};
    float weaponSfxDistance = 0.5f;
};

class Manager;

class Unit;

class Inventory: public Object
{
    public:
        int limit;
        bool canPick;

        Manager *manager;
        Unit *unit;
        std::list <Item*> items;

        Inventory(Unit *unit, Manager *manager);

        bool update(float timer);
        bool load(std::string filename);
        bool autoSortActivateItems();
        bool itemCheckStack();
        bool itemVerifyStack(std::string itemName);
        bool updateCheckWeapon();
        bool updateCheckItemWeapon(Item* item);

        Inventory();
        ~Inventory();
};

#endif

