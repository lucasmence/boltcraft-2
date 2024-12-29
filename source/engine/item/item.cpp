#include <iostream>
#include <boost/lexical_cast.hpp>
#include "item.hpp"
#include "../manager.hpp"
#include "../library/json.hpp"
#include "../library/playerLib.hpp"
#include "../library/sfxLib.hpp"
#include "../library/mathLib.hpp"
#include "../library/achievements.hpp"
#include "../skill/skillpack.hpp"
#include "../passive/passivepack.hpp"

Item::Item(std::string filename, sf::Vector2f position, Manager *manager, ItemType type)
{
    Model *model = new Model(manager);
    this->model = model;

    this->modelBackground = nullptr;

    Stats::Stats *stats = new Stats::Stats;
    this->stats = stats;

    this->type = type;
    this->picked = false;
    this->dropped = false;
    this->useAbility = false;
    this->triggerCastEvent = false;
    this->consumible = false;
    this->deathrattle = false;
    this->enabled = true;
    this->saveAllowed = true;
    this->achievement = false;
    this->pickable = true;
    this->activeTooltip = true;
    this->inventoryAllowed = true;
    this->naturalSpawn = false;
    this->potion = false;
    this->worthless = false;
    this->storageAllowed = true;
    this->manager = manager;

    this->ability = nullptr;
    this->inventory = nullptr;
    this->modelSfx = nullptr;
    this->oldOwner = nullptr;
    this->passives.clear();
    this->powerUps.clear();
    this->weapons.clear();

    this->icon = "";
    this->caption = "";
    this->texture = "";
    this->description = "";
    this->sfx = "";
    this->potionType = "";
    this->abilityWeapon = "";
    this->abilityWeaponSecondary = "";
    this->itemType = "";
    this->sfxPosition = "ground";
    this->filename = filename;
    this->stack = 1;
    this->adrenalineCost = 0;
    this->adrenalineValue = 0;
    this->priority = 0;
    this->bounceDuration = 0.f;
    this->bounceTimes = 0;
    this->weaponSfxDistance = 0.5f;
    this->bounceSpeed = 8.f;
    this->bounceDistance = 1.f;
    this->originalPosition = position;

    this->movement = new Movement();
    this->movement->manager = this->manager;
    this->movement->setMovementSpeed(0.f);
    this->movement->setInfiniteMove(true);
    this->movement->usePath = true;

    this->load(filename, position);
}

Item::~Item()
{
    this->manager->log->append("Destroying item...");

    if (this->modelSfx)
        this->modelSfx->active = false;

    delete this->model;
    if (this->modelBackground)
        delete this->modelBackground;
    delete this->stats;
    delete this->movement;
    
    if (this->ability != nullptr)
        if ((this->type == ItemType::itAbility && this->ability->unit == nullptr) || this->type != ItemType::itAbility)
            this->manager->delAbility(*this->ability);

    this->ability = nullptr;
    
    if (this->passives.size() > 0)
        if ((this->type == ItemType::itPassive && this->passives.at(0)->unit == nullptr) || this->type != ItemType::itPassive)
            for (auto& passive : this->passives)
                this->manager->delPassive(*passive);
    
    this->passives.clear();  
    this->powerUps.clear();
    this->weapons.clear();
}

bool Item::move(sf::Vector2f position)
{
    this->model->sprite->setPosition(position);
    if (this->modelBackground)
    {
        this->modelBackground->sprite->setPosition(position);
        this->modelBackground->sprite->move(-this->model->sprite->getGlobalBounds().width / 2,
                                            -this->model->sprite->getGlobalBounds().height / 2);
    }
    return true;
}

bool Item::load(std::string filename, sf::Vector2f position)
{
    json jsonFile = Json::loadFromFile("data/" + filename + ".json");

    jsonFile["filename"] = filename;

    this->filename = filename;

    this->icon = jsonFile.value("icon", "");
    this->itemType = jsonFile.value("item-type", "");
    this->stats->level = jsonFile.value("level", 1);
    this->buyValue = jsonFile.value("buy-value", 0);
    this->sellValue = jsonFile.value("sell-value", 0);
    this->adrenalineCost = jsonFile.value("adrenaline-cost", 0);
    this->priority = jsonFile.value("priority", 0);
    this->bounceDistance = jsonFile.value("bounce-distance", 1.0);
    this->saveAllowed = jsonFile.value("save-allowed", true);
    this->achievement = jsonFile.value("achievement", false); 
    this->activeTooltip = jsonFile.value("active-tooltip", true);
    this->inventoryAllowed = jsonFile.value("inventory-allowed", true);
    this->potion = jsonFile.value("potion", false);
    this->setName(Json::getString(jsonFile.value("name", "unknown-item")));
    this->sfx = Json::getString(jsonFile.value("sfx", ""));
    this->abilityWeapon = Json::getString(jsonFile.value("ability-weapon", ""));
    this->abilityWeaponSecondary = Json::getString(jsonFile.value("ability-weapon-secondary", ""));
    this->sfxPosition = Json::getString(jsonFile.value("sfx-position", "ground"));
    this->potionType = Json::getString(jsonFile.value("potion-type", ""));

    this->weaponSfxDistance = jsonFile.value("weapon-sfx-distance", 0.5f);

    this->buyValueDefault = this->buyValue;
    this->sellValueDefault = this->sellValue;

    std::string group = "weapon-sfx";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        this->weapons.emplace_back(ItemWeapon{
            jsonFile[group][fieldIndex].value("weapon-sfx-rotation-value", 0.f),
            jsonFile[group][fieldIndex].value("weapon-sfx-angle", false),
            jsonFile[group][fieldIndex]["weapon-sfx-scale"].size() > 0 ? sf::Vector2f(jsonFile[group][fieldIndex]["weapon-sfx-scale"].value("x", 1.f), jsonFile[group][fieldIndex]["weapon-sfx-scale"].value("y", 1.f)) : sf::Vector2f(1.f, 1.f),
            jsonFile[group][fieldIndex]["weapon-sfx-flip"].size() > 0 ? sf::Vector2i(jsonFile[group][fieldIndex]["weapon-sfx-flip"].value("x", 0), jsonFile[group][fieldIndex]["weapon-sfx-flip"].value("y", 0)) : sf::Vector2i(0, 0),
            jsonFile[group][fieldIndex].value("weapon-sfx", "")
            });
    }

    switch (this->type)
    {
        case (ItemType::itItem):
        {
            this->loadItemTypeItem(jsonFile, position);
            break;
        }
        case (ItemType::itAbility):
        {
            this->loadItemTypeAbility(jsonFile, position);
            break;
        }
        case (ItemType::itPassive):
        {
            this->loadItemTypePassive(jsonFile, position);
            break;
        }
    }

    jsonFile.clear();

    return true;
}

bool Item::loadItemTypePassive(json& jsonFile, sf::Vector2f position)
{
    this->caption = this->manager->language->getField("PASSIVES", jsonFile.value("caption", ""));
    this->description = "";

    this->model->manager = this->manager;
    this->model->load(Json::getString(jsonFile.value("icon", "")), position);
    this->model->sprite->setScale(jsonFile.value("scale-item", 0.5f), jsonFile.value("scale-item", 0.5f));

    this->loadModelBackground(jsonFile, position, "scale-item-background");

    this->loadPassive("", jsonFile);

    return true;
}

bool Item::loadItemTypeAbility(json& jsonFile, sf::Vector2f position)
{
    this->caption = this->manager->language->getField("SKILLS", jsonFile.value("caption", ""));
    this->description = "";

    this->model->manager = this->manager;
    this->model->load(Json::getString(jsonFile.value("icon", "")), position);
    this->model->sprite->setScale(jsonFile.value("scale-item", 0.5f), jsonFile.value("scale-item", 0.5f));

    this->loadModelBackground(jsonFile, position, "scale-item-background");
    
    this->loadAbility("", jsonFile);

    return true;
}

bool Item::loadItemTypeItem(json& jsonFile, sf::Vector2f position)
{
    std::string typeString = jsonFile.value("type", "");
    if (typeString == "power-up")
        this->type = ItemType::itPowerUp;

    this->caption = this->manager->language->getField("ITEMS", jsonFile.value("caption", ""));
    this->description = this->manager->language->getField("ITEMS", jsonFile.value("description", "")) == jsonFile.value("description", "") ? "" : this->manager->language->getField("ITEMS", jsonFile.value("description", ""));

    this->model->manager = this->manager;
    this->model->load(Json::getString(jsonFile.value("texture", "")), position);
    this->model->sprite->setScale(jsonFile.value("scale-item", jsonFile.value("scale", 1.f)), jsonFile.value("scale-item", jsonFile.value("scale", 1.f)));

    this->loadModelBackground(jsonFile, position);

    this->loadStats(jsonFile);
    this->loadAbilityItem(jsonFile);
    this->loadPassives(jsonFile);
    this->loadPowerUps(jsonFile);

    return true;
}

bool Item::loadStats(json& jsonFile)
{
    this->stats->healthMaxBonus = jsonFile.value("health", 0.f);
    this->stats->healthRegenerationBonus = jsonFile.value("health-regeneration", 0.f);
    this->stats->energyMaxBonus = jsonFile.value("energy", 0.f);
    this->stats->energyRegenerationBonus = jsonFile.value("energy-regeneration", 0.f);
    this->stats->armorPhysicalBonus = jsonFile.value("armor-physical", 0.f);
    this->stats->armorMagicalBonus = jsonFile.value("armor-magical", 0.f);
    this->stats->movementSpeedBonus = jsonFile.value("movement-speed", 0.f);
    this->stats->tenacityBonus = jsonFile.value("tenacity", 0.f);
    this->stats->sightRadius = jsonFile.value("sight-radius", 0.f);
    this->stats->criticalChance = jsonFile.value("critical-chance", 0.f);

    this->loadAttributes(jsonFile);

    return true;
}
bool Item::loadModelBackground(json& jsonFile, sf::Vector2f position, std::string field)
{
    if (jsonFile.value("texture-background", "") != "")
    {
        if (!this->modelBackground)
            this->modelBackground = new Model(manager);

        this->modelBackground->manager = this->manager;
        this->modelBackground->load(Json::getString(jsonFile.value("texture-background", "")), position);
        this->modelBackground->sprite->setScale(jsonFile.value(field, 1.f), jsonFile.value(field, 1.f));
        this->modelBackground->sprite->move(-this->model->sprite->getGlobalBounds().width / 2,
                                            -this->model->sprite->getGlobalBounds().height / 2);
    }  

    return true;
}

bool Item::loadAbility(std::string abilityName, json& jsonFile)
{
    Ability* ability = nullptr;
    
    if (abilityName == "")
        ability = SkillPack::load(jsonFile);
    else
        ability = SkillPack::load(abilityName);

    if (ability == nullptr)
        return false;

    ability->manager = this->manager;
    ability->hotkey = 0;
    ability->available = false;
    ability->loadLanguage();
    ability->useBonus = false;
    ability->triggerCastEvent = (this->triggerCastEvent || this->type == ItemType::itAbility);

    this->useAbility = true;
    this->ability = ability;
    this->manager->addAbility(*ability);

    return true;
}

bool Item::loadPassive(std::string passivename, json& jsonFile)
{
    Passive* passive = nullptr;

    if(passivename == "")
        passive = PassivePack::load(jsonFile);
    else
        passive = PassivePack::load(passivename);

    if (passive == nullptr)
        return false;

    passive->manager = this->manager;
    passive->unit = nullptr;
    passive->available = false;
    passive->loadLanguage();

    this->passives.push_back(passive);
    this->manager->addPassive(*passive);

    return true;
}

bool Item::loadAbilityItem(json& jsonFile)
{
    this->useAbility = false;
    this->triggerCastEvent = jsonFile.value("trigger-cast-event", false);
    this->consumible = jsonFile.value("consumible", false);
    this->stack = jsonFile.value("stack", 1);

    std::string abilityName = jsonFile.value("ability", "");
    if (abilityName != "")
        this->loadAbility(abilityName, jsonFile);
    else
        this->consumible = false;

    return true;
}

bool Item::loadPowerUps(json& jsonFile)
{
    std::string group = "power-ups";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        PowerUpData powerUp;
        std::string type = jsonFile[group][fieldIndex].value("type", "");
        if (type == "")
            continue;
        else if (type == "gold")
            powerUp.effect = PowerUpEffect::pueGold;

        powerUp.value = jsonFile[group][fieldIndex].value("value", 0);
        
        this->powerUps.emplace_back(powerUp);
    }
    return true;
}

bool Item::loadPassives(json& jsonFile)
{
    std::string group = "passives";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        std::string passiveName = jsonFile[group][fieldIndex].value("value", "");
        if (passiveName != "")
            this->loadPassive(passiveName, jsonFile);
    }

    return true;
}

std::string Item::getField(std::string fieldName)
{

    if (fieldName == "level")
        return boost::lexical_cast<std::string>(this->stats->level);
    if (fieldName == "buy-value")
        return boost::lexical_cast<std::string>(this->buyValue);
    if (fieldName == "sell-value")
        return boost::lexical_cast<std::string>(this->sellValue);
    if (fieldName == "health")
        return boost::lexical_cast<std::string>(this->stats->healthMaxBonus);
    if (fieldName == "health-regeneration")
        return boost::lexical_cast<std::string>(this->stats->healthRegenerationBonus);
    if (fieldName == "energy")
        return boost::lexical_cast<std::string>(this->stats->energyMaxBonus);
    if (fieldName == "energy-regeneration")
        return boost::lexical_cast<std::string>(this->stats->energyRegenerationBonus);
    if (fieldName == "armor-physical")
        return boost::lexical_cast<std::string>(this->stats->armorPhysicalBonus);
    if (fieldName == "armor-magical")
        return boost::lexical_cast<std::string>(this->stats->armorMagicalBonus);
    if (fieldName == "movement-speed")
        return boost::lexical_cast<std::string>(this->stats->movementSpeedBonus);
    if (fieldName == "sight-radius")
        return boost::lexical_cast<std::string>(this->stats->sightRadius);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->stats->criticalChance);
    if (fieldName == "stack")
        return boost::lexical_cast<std::string>(this->stack);

    return "";

}

bool Item::update(float timer)
{
    if (timer >= 0.f)
    {
        if (!this->picked)
        {
            this->model->playAnimation("stand", 0.f, timer);
            if (this->modelBackground)
                this->modelBackground->playAnimation("stand", 0.f, timer);
            this->updateBounce(timer);
            this->updateGravity();
        }

        this->updateAbility();
    }

    return true;
}

bool Item::updateAbility()
{
    if (!this->consumible || !this->deathrattle || this->ability == nullptr || this->stack > 0)
        return false;

    if (typeid(*this->ability) == typeid(Buff))
    {
        Buff* buff = (Buff*)this->ability;
        this->enabled = (buff->sessions.size() > 0);
        buff = nullptr;
    }
    else if (typeid(*this->ability) == typeid(AbilityActive))
    {
        AbilityActive* abilityActive = (AbilityActive*)this->ability;
        this->enabled = (!abilityActive->active);
        abilityActive = nullptr;
    }

    return true;
}

bool Item::loadAttributes(json& jsonFile)
{
    std::string group = "attributes";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        Stats::Attribute attribute;
        attribute.reset();
        attribute.name = jsonFile[group][fieldIndex].value("name", "");
        attribute.base = jsonFile[group][fieldIndex].value("value", 0.f);
        this->stats->attributes.emplace_back(attribute);
    }
    return true;
}

bool Item::powerUpTrigger(Inventory* inventory)
{
    for (auto& powerUp : this->powerUps)
        switch (powerUp.effect)
        {
            case PowerUpEffect::pueGold:
            {
                float goldGathering = Stats::getAttribute(Stats::AttributeType::atGoldGathering, inventory->unit->stats);
                int goldValue = (int)trunc(goldGathering > 0.f ? powerUp.value * (1.f + goldGathering) : powerUp.value);

                playerLib::addGold(this->manager, inventory->unit->owner, goldValue);
                sfxlib::addPowerUp(manager, "special/gold-coin", "hud/sell", inventory->unit->model->getPosition(PositionRegion::prTop), "", 0, 1.f, 1.f, false, true,
                                  "+" + boost::lexical_cast<std::string>(goldValue), FloatingTextType::fttGold, inventory->unit->owner, goldValue);
                break;
            }
        }
    return true;
}

bool Item::abilityTrigger(Inventory* inventory)
{
    if (this->type != ItemType::itAbility || this->ability == nullptr)
        return false;

    bool abilitySuccessful = inventory->unit->addAbility(this->ability);

    if (abilitySuccessful)
        this->manager->hud->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
    else
    {
        abilitySuccessful = playerLib::getPlayer(this->manager, inventory->unit->owner)->storage->addItem(nullptr, this->ability, nullptr, inventory->unit);
        if (abilitySuccessful)
        {
            this->ability->hotkey = -1;
            this->ability->unit = inventory->unit;
            this->ability->loadLanguage();
            this->ability->available = false;
            this->ability->updateSubAbilities = true;
        }
    }
        
    return abilitySuccessful;
}

bool Item::passiveTrigger(Inventory* inventory)
{
    if (this->type != ItemType::itPassive || this->passives.size() <= 0)
        return false;

    bool passiveSuccessful = inventory->unit->addPassive(this->passives.at(0));

    if (passiveSuccessful)
        this->manager->hud->loadPassives(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
    else
    {
        passiveSuccessful = playerLib::getPlayer(this->manager, inventory->unit->owner)->storage->addItem(nullptr, nullptr, this->passives.at(0), inventory->unit);
        if (passiveSuccessful)
        {
            this->passives.at(0)->unit = inventory->unit;
            this->passives.at(0)->available = false;
        }
    }

    return passiveSuccessful;
}

bool Item::setPicked(bool value)
{
    this->bounceTimes = 0;
    this->adrenalineValue = 0;
    this->picked = value;

    if (this->picked)
    {
        if (this->achievement)
        {
            this->manager->temporaryContext = this->getName();
            achievements::checkAchievements(this->manager, achievements::achievementType::atItem);
        }

        if (this->inventory)
        {
            this->inventory->updateCheckItemWeapon(this);
            this->eventTrigger();
        }
        
    }
    
    return true;
}

bool Item::eventTrigger(Inventory* inventory)
{
    if (this->naturalSpawn)
    {
        this->naturalSpawn = false;
        Inventory* currentInventory = inventory ? inventory : this->inventory;
        if (currentInventory)
            currentInventory->unit->eventListener(UnitListenerEvent::uleGetItem, currentInventory->unit, 0, 0.f, this->getName());
    }

    return true;
}

bool Item::setWorthless()
{
    this->worthless = true;

    this->sellValue = 0;
    this->sellValueDefault = 0;
    this->buyValue = 0;
    this->buyValueDefault = 0;

    return true;
}

bool Item::pick(Inventory *inventory)
{
    if (!this->pickable)
        return false;

    this->powerUpTrigger(inventory);

    if (this->manager->worldMap->quest.active && !this->manager->worldMap->quest.itemGot && this->manager->worldMap->quest.getItemName != "" && this->manager->worldMap->quest.getItemName == this->getName())
    {
        this->manager->worldMap->quest.itemTotalGet++;
        this->manager->worldMap->quest.itemGot = this->manager->worldMap->quest.itemTotalGet >= this->manager->worldMap->quest.itemTotal;
        this->manager->worldMap->updateQuest();
    }

    if (this->type == ItemType::itPowerUp || this->abilityTrigger(inventory) || this->passiveTrigger(inventory))
    {
        if (this->type == ItemType::itPowerUp)
            inventory->unit->player->statistics.itemsPicked++;
        this->enabled = false;
        this->setPicked();
        this->eventTrigger(inventory);
        return true;
    }

    if (!inventory->canPick)
        return false;

    if ((((this->dropped && inventory->unit != this->oldOwner) || (!this->dropped)) && (!this->picked)) && (this->type == ItemType::itItem))
    {
        inventory->unit->player->statistics.itemsPicked++;
        if (this->inventoryAllowed && (inventory->items.size() < inventory->limit) || (inventory->itemVerifyStack(this->getName())))
        {             
            this->inventory = inventory;
            this->setPicked();

            this->inventory->unit->lastPickedItem = this->getName();
            this->manager->updateTrigger(0.01f, EventTriggered::etgItemPicked, this->inventory->unit->getId());

            this->inventory->unit->stats->armorMagicalBonus += this->stats->armorMagicalBonus;
            this->inventory->unit->stats->armorPhysicalBonus += this->stats->armorPhysicalBonus;
            this->inventory->unit->stats->energyMaxBonus += this->stats->energyMaxBonus;
            this->inventory->unit->stats->energyRegenerationBonus += this->stats->energyRegenerationBonus;
            this->inventory->unit->stats->healthMaxBonus += this->stats->healthMaxBonus;
            this->inventory->unit->stats->healthRegenerationBonus += this->stats->healthRegenerationBonus;
            this->inventory->unit->stats->movementSpeedBonus += (this->stats->movementSpeedBonus / 100.f);
            this->inventory->unit->stats->tenacityBonus += this->stats->tenacityBonus;
            this->inventory->unit->stats->criticalChance += this->stats->criticalChance;
            this->inventory->unit->stats->sightRadius += this->stats->sightRadius;
            Stats::copyAttributes(this->stats, this->inventory->unit->stats, false);

            if (this->stats->attributes.size() > 0)
                for (auto& ability : this->inventory->unit->abilities)
                    ability->setAttributeUpdate(true);

            if (this->useAbility)
            {
                this->ability->hotkey = this->inventory->items.size() + 10;
                this->ability->unit = this->inventory->unit;
                this->ability->available = true;
            }

            for (auto& passive : this->passives)
            {
                passive->unit = this->inventory->unit;
                passive->available = true;

                for (auto& ability : passive->abilities)
                {
                    ability->unit = this->inventory->unit;
                    ability->available = true;
                }
                for (auto& buff : passive->buffs)
                {
                    buff->unit = this->inventory->unit;
                    buff->available = true;
                }
            }

            this->inventory->items.push_back(this);

            this->inventory->autoSortActivateItems();
            this->inventory->itemCheckStack();

            if (!this->modelSfx)
                this->modelSfx = sfxlib::add(this->manager,
                                             this->sfx,
                                             "",
                                             this->inventory->unit->model->getPosition(PositionRegion::prCenter),
                                             "",
                                             0.f,
                                             1.f,
                                             0.f,
                                             false,
                                             false,
                                             inventory->unit,
                                             false,
                                             true,
                                             true,
                                             this->sfxPosition);

            if (!this->manager->getLoading() && this->inventory->unit == this->manager->hud->owner)
                this->manager->playSound("hud/item-pickup");
            return true;
        }
        else if (inventory->unit->player->storage->addItem(this, nullptr, nullptr))
        {
            inventory->unit->lastPickedItem = this->getName();
            this->manager->updateTrigger(0.01f, EventTriggered::etgItemPicked, inventory->unit->getId());
            this->setPicked();
            return true;
        }
        else 
            this->setBounce();
    }

    return false;        
}

void Item::removeStats()
{
    this->inventory->unit->stats->armorMagicalBonus -= this->stats->armorMagicalBonus;
    this->inventory->unit->stats->armorPhysicalBonus -= this->stats->armorPhysicalBonus;
    this->inventory->unit->stats->energyMaxBonus -= this->stats->energyMaxBonus;
    this->inventory->unit->stats->energyRegenerationBonus -= this->stats->energyRegenerationBonus;
    this->inventory->unit->stats->healthMaxBonus -= this->stats->healthMaxBonus;
    this->inventory->unit->stats->healthRegenerationBonus -= this->stats->healthRegenerationBonus;
    this->inventory->unit->stats->movementSpeedBonus -= (this->stats->movementSpeedBonus / 100.f);
    this->inventory->unit->stats->tenacityBonus -= this->stats->tenacityBonus;
    this->inventory->unit->stats->criticalChance -= this->stats->criticalChance;
    this->inventory->unit->stats->sightRadius -= this->stats->sightRadius;
    Stats::takeAttributes(this->stats, this->inventory->unit->stats, false);
}

Item* Item::drop(bool split)
{
    this->manager->updateTrigger(0.01f, EventTriggered::etgItemDropped);

    if (split && this->stack > 1 && this->consumible)
    {
        Item* itemTemp = nullptr;
        if (this->inventory)
        {
            itemTemp = new Item(this->filename,
                                  this->inventory->unit->model->getPosition(PositionRegion::prCenter),
                                  this->inventory->unit->manager);
            itemTemp->oldOwner = this->inventory->unit;
            this->inventory->unit->manager->addItem(*itemTemp);
        }
        else
        {
            itemTemp = new Item(this->filename,
                            this->model->getPosition(PositionRegion::prCenter),
                            this->manager);
            itemTemp->oldOwner = nullptr;
            this->manager->addItem(*itemTemp);
        }
            
        itemTemp->stack = 1;
        itemTemp->dropped = true;
                 
        this->stack--;
        return itemTemp;
    }

    if (this->picked)
    {
        this->stack = 1;
        this->picked = false;
        this->dropped = true;
        this->oldOwner = nullptr;
        this->adrenalineValue = 0;

        if (this->inventory)
        {
            if (this->abilityWeapon != "")
                if (this->inventory->unit->weaponNameCurrent == this->abilityWeapon)
                    this->inventory->unit->removeWeapon();

            this->inventory->updateCheckWeapon();

            this->oldOwner = this->inventory->unit;

            this->inventory->items.remove(this);
            this->model->sprite->setPosition(this->inventory->unit->model->getPosition(PositionRegion::prCenter));
            
            this->removeStats();

            if (this->stats->attributes.size() > 0)
                for (auto& ability : this->inventory->unit->abilities)
                    ability->setAttributeUpdate(true);
        }

        if (this->modelBackground)
        {
            this->modelBackground->sprite->setPosition(this->model->getPosition(PositionRegion::prDefault));
            this->modelBackground->sprite->move(-this->model->sprite->getGlobalBounds().width / 2,
                                                -this->model->sprite->getGlobalBounds().height / 2);
        }

        if (this->useAbility)
            this->ability->available = false;

        for (auto& passive : this->passives)
        {
            passive->unit = nullptr;
            passive->available = false;
            
            for (auto& ability : passive->abilities)
            {
                ability->unit = nullptr;
                ability->available = false;

                if (dynamic_cast<AbilityActive*>(ability) != 0)
                    for (auto& buff : dynamic_cast<AbilityActive*>(ability)->buffs)
                        buff->removeAllSessions();
                else if (dynamic_cast<Buff*>(ability) != 0)
                    dynamic_cast<Buff*>(ability)->removeAllSessions();                
            }
            for (auto& buff : passive->buffs)
            {
                buff->unit = nullptr;
                buff->available = false;
                buff->removeAllSessions();
            }
                
        }         

        if (this->inventory)
        {
            int hotkeyIndex = 0;
            for (auto& item : this->inventory->items)
            {
                if (item->useAbility)
                    item->ability->hotkey = hotkeyIndex + 10;
                hotkeyIndex++;
            }
        }

        if (this->modelSfx)
        {
            this->modelSfx->active = false;
            this->modelSfx = nullptr;
        }     

        return this;
    }

    return this;
}

bool Item::checkItemAbility()
{
    if (this->ability == nullptr || !this->consumible || !this->picked)
        return false;

    this->stack--;

    if (this->inventory)
        this->inventory->unit->eventListener(this->potion ? UnitListenerEvent::uleUsePotion : UnitListenerEvent::uleUseConsumible, this->inventory->unit, 0, 0.f, this->getName());

    if (this->stack > 0)
        return false;

    this->drop();
    this->picked = true;
    this->deathrattle = true;    

    return true;
}

bool Item::setBounce(float speed, float duration)
{
    if (!this->manager->globalSettings.itemsBounce || this->picked)
        return false;

    this->bounceSpeed = speed * this->bounceDistance;

    this->bounceTimes++;
    this->bounceDuration = duration * this->bounceDistance;
    this->movePoint(MathLib::getPointRandom(this->model->getPosition(PositionRegion::prCenter), 256.f, 128.f), 500.f);
    this->pickable = false;

    return true;
}

bool Item::updateBounce(float timer)
{
    if (!this->manager->globalSettings.itemsBounce || this->bounceDuration <= 0.f)
        return false;

    this->bounceDuration -= timer;

    if (this->movement->getMoving())
        this->movement->moveLoop(this->model->sprite);

    if (this->bounceDuration >= 0.25f)
        this->model->sprite->setOrigin(sf::Vector2f(this->model->sprite->getOrigin().x, this->model->sprite->getOrigin().y + this->bounceSpeed));
    else
        this->model->sprite->setOrigin(sf::Vector2f(this->model->sprite->getOrigin().x, this->model->sprite->getOrigin().y - this->bounceSpeed));

    if (this->bounceDuration <= 0.f)
    {
        this->pickable = true;
        this->model->sprite->setOrigin(sf::Vector2f(0.f, 0.f));
        this->move(this->model->getPosition(PositionRegion::prDefault));

        if (!this->manager->worldMap->checkAreaWalkable(this->model->sprite->getGlobalBounds()))
        {
            if (this->bounceTimes <= 1)
                this->setBounce();
            else
            {
                this->bounceTimes = 0.f;
                this->move(this->originalPosition);
            }

        } 
        else
        {
            this->originalPosition = this->model->getPosition(PositionRegion::prDefault);
            this->bounceTimes = 0;
        }       
    } 
    
    return true;
}

bool Item::movePoint(sf::Vector2f position, float speed)
{
    if (speed <= 0.f)
        return false;

    this->movement->setMovementSpeed(speed / 100.f);
    this->movement->setPoint(this->model->sprite, position);
    this->movement->setMoving(true);

    return true;
}

bool Item::addAdrenalineValue(const float value)
{
    this->adrenalineValue = this->adrenalineValue + value > this->adrenalineCost ? this->adrenalineCost : this->adrenalineValue + value;
    return true;
}

sf::Vector2f Item::knockback(float speed, sf::Vector2f anglePoint)
{
    if (speed != 0.f)
    {
        sf::Vector2f position = this->movement->getPointDistance(anglePoint,
                                                                 this->model->getPosition(PositionRegion::prDefault),
                                                                 this->movement->getDistance(anglePoint, this->model->getPosition(PositionRegion::prDefault)) + (speed / 100.f),
                                                                 false);
        this->move(position);
    }

    return this->model->getPosition(PositionRegion::prCenter);
}

bool Item::updateGravity()
{
    if (!this->manager->globalSettings.itemsGravity || !this->pickable || !this->manager->hud || this->manager->getLoading())
        return false;

    if (!this->manager->hud->loaded || !this->manager->hud->owner)
        return false;

    if (MathLib::getDistance(this->manager->hud->owner->model->getPosition(PositionRegion::prCenter), this->model->getPosition(PositionRegion::prCenter)) > 128.f || 
        !this->manager->hud->owner->sight->entitySighted(this->model->sprite->getGlobalBounds(), this->manager->hud->owner->model->getPosition(PositionRegion::prSight)))
        return false;

    if ((this->manager->hud->owner->inventory->items.size() >= this->manager->hud->owner->inventory->limit && this->manager->hud->owner->player->storage->listItems.size() >= this->manager->hud->owner->player->storage->itemsLimit) ||
        (this->manager->hud->owner->player->storage->listItems.size() >= this->manager->hud->owner->player->storage->itemsLimit && this->manager->hud->owner->inventory->items.size() < this->manager->hud->owner->inventory->limit && this->oldOwner == this->manager->hud->owner))
        return false;

    const float knockbackSpeed = -800.f;
    this->knockback(knockbackSpeed, sf::Vector2f(this->manager->hud->owner->model->getPosition(PositionRegion::prCenter).x - this->model->sprite->getGlobalBounds().width * 0.5f,
                                                 this->manager->hud->owner->model->getPosition(PositionRegion::prCenter).y - this->model->sprite->getGlobalBounds().height * 0.5f));

    return true;
}