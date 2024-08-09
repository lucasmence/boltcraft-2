#include <typeinfo>
#include "storage.hpp"
#include "player.hpp"
#include "../manager.hpp"
#include "../skill/skillpack.hpp"
#include "../passive/passivepack.hpp"
#include "../item/item.hpp"
#include "../unit/unit.hpp"
#include "../library/sfxLib.hpp"

Storage::Storage(Manager* manager, Player* player)
{
	this->manager = manager;
	this->player = player;

	this->listItems.clear();
	this->listAbilities.clear();
	this->listPassives.clear();

	this->itemsLimit = std::stoi(constant::getField(this->manager->constantList, "STORAGE-ITEMS-LIMIT"));
}

Storage::~Storage()
{
	this->unload();
}

bool Storage::unload()
{
	this->listItems.clear();

	for (auto& ability : this->listAbilities)
		this->manager->delAbility(*ability);
	this->listAbilities.clear();

	for (auto& passive : this->listPassives)
		this->manager->delPassive(*passive);
	this->listPassives.clear();

	return true;
}

Object* Storage::loadItem(std::string filename, StorageItemType itemType)
{
	if (filename == "")
		return nullptr;

	switch (itemType)
	{
		case (StorageItemType::sitItem):
		{
			Item* item = new Item(filename, sf::Vector2f(0.f, 0.f), this->manager);
			this->listItems.emplace_back(item);
			item->picked = true;
			this->manager->addItem(*item);
			return item;
			break;
		}

		case (StorageItemType::sitAbility):
		{
			Ability* ability = SkillPack::load(filename, this->manager);
			this->listAbilities.emplace_back(ability);
			this->manager->addAbility(*ability);
			return ability;
			break;
		}

		case (StorageItemType::sitPassive):
		{
			Passive* passive = PassivePack::load(filename, this->manager);
			this->listPassives.emplace_back(passive);
			this->manager->addPassive(*passive);
			return passive;
			break;
		}
	}

	return nullptr;
}

bool Storage::load(json jsonFile)
{
	return true;
}

bool Storage::updateHud()
{
	if (this->manager->hud->owner->player->storage != this)
		return false;

	this->manager->hud->showAvailableKey();
	this->manager->hud->updateStorageList();

	return true;
}

bool Storage::itemCheckStack()
{
	std::list<Item*> listItem = this->listItems;
	std::list<Item*> listItemClear;
	this->listItems.clear();
	listItemClear.clear();

	Item* itemMemory = nullptr;
	for (auto& item : listItem)
	{
		itemMemory = item;
		for (auto& subItem : this->listItems)
			if (subItem->getName() == item->getName() && item->ability != nullptr && item->consumible && item->stack >= 1 &&
				subItem->ability != nullptr && subItem->consumible && subItem->stack >= 1)
			{
				subItem->stack += item->stack;
				itemMemory = nullptr;
				listItemClear.emplace_back(item);
				break;
			}

		if (itemMemory != nullptr)
			this->listItems.emplace_back(itemMemory);
	}

	for (auto& item : listItemClear)
	{
		item->picked = false;
		item->drop();
		item->picked = true;
		item->enabled = false;

		this->listItems.erase(std::remove_if(this->listItems.begin(),
											 this->listItems.end(),
											 [item](Object* objectIndex) {return item == objectIndex;}),
											 this->listItems.end());
	}

	listItem.clear();

	return true;
}

bool Storage::addItem(Item* item, Ability* ability, Passive* passive, Unit *unit)
{
	if (item != nullptr && this->manager->hud->owner)
	{
		if (this->listItems.size() >= this->itemsLimit)
			return false;

		if (!item->storageAllowed)
		{
			item->model->sprite->setPosition(sf::Vector2f(-100.f, -100.f));
			item->enabled = false;
			item->setBounce();
			return false;
		}

		for (auto& itemIndex : this->listItems)
			if (itemIndex == item)
				return false;

		item->oldOwner = nullptr;
		item->dropped = false;
		this->listItems.emplace_back(item);
		
		this->itemCheckStack();

		this->autoSortActivateItems();
		this->updateHud();
		this->manager->playSound("hud/bag-pick");

		if (!this->manager->hud->sfxStorageButtonBinded)
		{
			SpecialEffect* sfx = sfxlib::add(this->manager,
										 "interface/hud-flash",
										 "",
										 sf::Vector2f(0.f, 0.f),
										 "",
										 0.f,
										 1.f,
										 0.f,
										 false,
										 false,
										 nullptr,
										 true,
										 true,
										 true);

			sfx->hudCanvas = true;
			sfx->hudBinded = true;
			this->manager->hud->sfxStorageButtonBinded = sfx;
		}	

		return true;
	}

	if (ability != nullptr)
	{
		if (ability->permanent || ability->cooldownTime < ability->cooldownMax)
			return false;

		for (auto& abilityIndex : this->listAbilities)
			if (abilityIndex->getName() == ability->getName())
				return false;

		if (unit != nullptr)
			for (auto& abilityIndex : unit->abilities)
				if (abilityIndex->getName() == ability->getName())
					return false;

		ability->available = false;
		this->listAbilities.emplace_back(ability);

		this->updateHud();
		return true;
	}

	if (passive != nullptr)
	{
		if (passive->permanent || passive->cooldownTime < passive->cooldownMax)
			return false;

		for (auto& passiveIndex : this->listPassives)
			if (passiveIndex->getName() == passive->getName())
				return false;

		if (unit != nullptr)
			for (auto& passiveIndex : unit->passives)
				if (passiveIndex->getName() == passive->getName())
					return false;

		passive->available = false;
		this->listPassives.emplace_back(passive);

		this->updateHud();
		return true;
	}

	return false;
}

bool Storage::removeItem(Item* item, Ability* ability, Passive* passive, Unit *unit)
{
	if (item != nullptr)
	{
		this->listItems.erase(std::remove_if(this->listItems.begin(),
											 this->listItems.end(),
											 [item](Item* itemIndex) {return item == itemIndex;}),
											 this->listItems.end());

		this->updateHud();
		return true;
	}

	if (ability != nullptr)
	{
		if (unit == nullptr)
			return false;

		bool abilitySuccessful = unit->addAbility(ability, -1, true);

		if (abilitySuccessful)
			this->manager->hud->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));

		if (!abilitySuccessful)
			return false;

		ability->available = true;
		this->listAbilities.erase(std::remove_if(this->listAbilities.begin(),
												 this->listAbilities.end(),
												 [ability](Ability* abilityIndex) {return ability == abilityIndex;}),
												 this->listAbilities.end());

		this->updateHud();
		return true;
	}

	if (passive != nullptr)
	{
		if (unit == nullptr)
			return false;

		bool passiveSuccessful = unit->addPassive(passive, true);

		if (passiveSuccessful)
			this->manager->hud->loadPassives(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));

		if (!passiveSuccessful)
			return false;

		passive->available = true;
		this->listPassives.erase(std::remove_if(this->listPassives.begin(),
												this->listPassives.end(),
												[passive](Passive* passiveIndex) {return passive == passiveIndex;}),
												this->listPassives.end());

		this->updateHud();
		return true;
	}

	return false;
}

bool Storage::autoSortActivateItems()
{
	if (this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
		return false;

	std::list<Item*> listItem = this->listItems;
	this->listItems.clear();

	for (auto& item : listItem)
		if (item->weapons.size() > 0 && item->ability)
			this->listItems.emplace_back(item);

	listItem.erase(std::remove_if(listItem.begin(),
								  listItem.end(),
								  [](Item* itemIndex) {return itemIndex->weapons.size() > 0; }),
								  listItem.end());

	for (auto& item : listItem)
		if (item->ability != nullptr)
			this->listItems.emplace_back(item);

	for (auto& item : listItem)
		if (item->ability == nullptr)
			this->listItems.emplace_back(item);

	listItem.clear();

	return true;
}