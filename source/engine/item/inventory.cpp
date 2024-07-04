#include "inventory.hpp"
#include "../manager.hpp"

Inventory::Inventory()
{
    this->manager = nullptr;
    this->unit = nullptr;
    this->items.clear();
    this->limit = 1;
    this->canPick = true;
}

Inventory::~Inventory()
{
    this->unit->manager->log->append("Destroying inventory...");

    std::list<Item*> listItem;
    listItem.clear();

    for (auto &item : this->items)
        listItem.emplace_back(item);
    
    for (auto& item : listItem)
        this->manager->delItem(*item);

    listItem.clear();
    this->items.clear();
}

Inventory::Inventory(Unit *unit, Manager *manager)
{
    this->limit = std::stoi(constant::getField(manager->constantList, "INVENTORY-ITEMS-LIMIT"));
    this->manager = manager;
    this->unit = unit;
    this->canPick = true;

    this->items.clear();
}

bool Inventory::autoSortActivateItems()
{
    if (!this->unit->manager->autoSortActivableItems || this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    this->manager->hud->clearInventory();

    std::list<Item*> listItem = this->items;
    this->items.clear();

    for (auto& item : listItem)
        if (item->weapons.size() > 0 && item->ability)
        {
            item->ability->hotkey = this->items.size() + 10;
            this->items.emplace_back(item);
        }

    listItem.erase(std::remove_if(listItem.begin(),
							      listItem.end(),
								  [](Item* itemIndex) {return itemIndex->weapons.size() > 0;}),
								  listItem.end());

    for (auto& item : listItem)
        if (item->ability != nullptr)
        {
            item->ability->hotkey = this->items.size() + 10;
            this->items.emplace_back(item);
        }   

    for (auto& item : listItem)
        if (item->ability == nullptr)
            this->items.emplace_back(item);

    listItem.clear();

    return true;
}

bool Inventory::update(float timer)
{
    return true;
}

bool Inventory::load(std::string filename)
{
    return true;
}

bool Inventory::itemVerifyStack(std::string itemName)
{
    for (auto& item : this->items)
        if (item->getName() == itemName && item->ability != nullptr && item->consumible && item->stack >= 1)
            return true;

    return false;
}

bool Inventory::itemCheckStack()
{
    std::list<Item*> listItem = this->items;
    std::list<Item*> listItemClear;
    this->items.clear();
    listItemClear.clear();

    Item* itemMemory = nullptr;
    for (auto& item : listItem)
    {
        itemMemory = item;
        for (auto& subItem : this->items)
            if (subItem->getName() == item->getName() && item->ability != nullptr && item->consumible && item->stack >= 1 &&
                subItem->ability != nullptr && subItem->consumible && subItem->stack >= 1)
            {
                subItem->stack += item->stack;
                itemMemory = nullptr;
                listItemClear.emplace_back(item);
                break;
            }

        if (itemMemory != nullptr)
            this->items.emplace_back(itemMemory);
    }

    for (auto& item : listItemClear)
    {
        item->drop();
        item->picked = true;
        item->enabled = false;
    }

    listItem.clear();

    return true;
}

bool Inventory::updateCheckWeapon()
{
    for (auto& item : this->items)
        if (this->updateCheckItemWeapon(item))
            return true;

    return false;
}

bool Inventory::updateCheckItemWeapon(Item* item)
{
    if (!this)
        return false;

    if (item->abilityWeapon != "" && item->type != ItemType::itPowerUp && item->picked)
        if (this->unit->weaponAbilityPrimary && this->unit->weapons.size() <= 0)
            return this->unit->addWeapon(item);

    return false;
}
