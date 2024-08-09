#include <vector>
#include "../object/object.hpp"
#include "../model/model.hpp"
#include "../combat/stats.hpp"
#include "../skill/ability.hpp"

#pragma once

#ifndef ITEM_HPP
#define ITEM_HPP

enum class ItemType {itItem, itPowerUp, itAbility, itPassive};

enum class PowerUpEffect {pueGold};

struct PowerUpData
{
    PowerUpEffect effect;
    int value;
};

struct ItemDropData
{
    int levelMinimum;
    int levelMaximum;
    int chance;
    bool summoned;
    std::vector<std::string> list;
};

struct ItemWeapon
{
    float sfxRotationValue = 0.f;
    bool sfxAngle = false;
    sf::Vector2f sfxScale = sf::Vector2f(1.f, 1.f);
    sf::Vector2i sfxFlip = sf::Vector2i(0, 0);
    std::string sfx;
};

class Unit;

class Manager;

class Inventory;

class Passive;

class Item: public Object
{
    public:
        ItemType type;
        std::string potionType = "";
        std::string itemType = "";
        bool picked = false;
        bool useAbility = false;
        bool dropped = false;
        bool triggerCastEvent = false;
        bool consumible = false;
        bool deathrattle = false;
        bool enabled = true;
        bool saveAllowed = true;
        bool achievement = false;    
        bool pickable = false;
        bool activeTooltip = true;
        bool inventoryAllowed = true;
        bool naturalSpawn = false;
        bool potion = false;
        bool worthless = false;
        bool storageAllowed = true;
        
        int buyValueDefault;
        int buyValue;
        int sellValue;
        int sellValueDefault;
        int stack;
        int adrenalineCost;
        int adrenalineValue;
        int priority;
        int bounceTimes;
        float bounceDistance = 1.f;
        float bounceDuration = 0.f;
        float bounceSpeed = 8.f;
        float weaponSfxDistance = 0.5f;

        std::vector<ItemWeapon> weapons;

        sf::Vector2f originalPosition;

        Model *model;
        Model *modelBackground;
        SpecialEffect *modelSfx;
        Manager *manager;
        Inventory *inventory;
        Stats::Stats *stats;
        Ability *ability;
        Unit *oldOwner;
        std::vector<Passive*> passives;
        std::vector<PowerUpData> powerUps;
        Movement* movement;

        std::string icon;
        std::string caption;
        std::string description;
        std::string texture;
        std::string filename;
        std::string sfx;
        std::string sfxPosition;
        std::string abilityWeapon;
        std::string abilityWeaponSecondary; 

        Item(std::string filename, sf::Vector2f position, Manager *manager, ItemType type = ItemType::itItem);

        bool move(sf::Vector2f position);
        bool pick(Inventory* inventory);
        bool setPicked(bool value = true);
        Item* drop(bool split = false);
        void removeStats();

        bool powerUpTrigger(Inventory* inventory);
        bool abilityTrigger(Inventory* inventory);
        bool passiveTrigger(Inventory* inventory);
        bool loadAttributes(json& jsonFile);
        bool update(float timer);
        bool load(std::string filename, sf::Vector2f position);  
        bool updateBounce(float timer);
        bool checkItemAbility();
        bool updateAbility();
        bool loadPassive(std::string passivename, json& jsonFile);
        bool loadPassives(json& jsonFile);
        bool loadPowerUps(json& jsonFile);
        bool loadItemTypeAbility(json& jsonFile, sf::Vector2f position);
        bool loadItemTypePassive(json& jsonFile, sf::Vector2f position);
        bool loadItemTypeItem(json& jsonFile, sf::Vector2f position);
        bool loadStats(json& jsonFile);
        bool loadModelBackground(json& jsonFile, sf::Vector2f position, std::string field = "scale");
        bool loadAbilityItem(json& jsonFile);
        bool loadAbility(std::string abilityName, json& jsonFile);
        bool movePoint(sf::Vector2f position, float speed);
        bool setBounce(float speed = 8.f, float duration = 0.5f);
        bool updateGravity();
        bool addAdrenalineValue(const float value);
        bool eventTrigger(Inventory *inventory = nullptr);
        bool setWorthless();
        sf::Vector2f knockback(float speed, sf::Vector2f anglePoint);
        std::string getField(std::string fieldName);

        ~Item();
};

#endif

