#include <string>
#include <list>
#include "../library/json.hpp"
#include "../object/object.hpp"

#pragma once

#ifndef STORAGE_HPP
#define STORAGE_HPP

enum class StorageItemType {sitItem, sitAbility, sitPassive};

class Manager;
class Player;
class Ability;
class Passive;
class Item;
class Unit;

class Storage
{
    public:
        Manager* manager;
        Player* player;

        std::list<Item*> listItems;
        std::list<Ability*> listAbilities;
        std::list<Passive*> listPassives;

        int itemsLimit;

        Storage(Manager* manager, Player* player);
        ~Storage();

        bool load(json jsonFile);
        bool addItem(Item* item, Ability* ability, Passive* passive, Unit* unit = nullptr);
        bool removeItem(Item *item, Ability* ability, Passive* passive, Unit* unit = nullptr);
        Object* loadItem(std::string filename, StorageItemType itemType);
        bool updateHud();
        bool itemCheckStack();
        bool unload();
        bool autoSortActivateItems();
};

#endif

