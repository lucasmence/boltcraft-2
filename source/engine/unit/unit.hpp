#include <vector>
#include "../object/object.hpp"
#include "../model/texturepack.hpp"
#include "../model/texturepack.hpp"
#include "../movement/movement.hpp"
#include "../combat/stats.hpp"
#include "../skill/ability.hpp"
#include "../ai/intelligence.hpp"
#include "../text/dialog.hpp"
#include "../item/inventory.hpp"
#include "../library/json.hpp"
#include "../hud/sourceBar.hpp"
#include "../sfx/sight.hpp"
#include <../external/Candle/include/Candle/RadialLight.hpp>

#pragma once 

#ifndef UNIT_HPP
#define UNIT_HPP

struct SkillTreeItem 
{
    int levelRequired;
    bool visible;
    std::vector<std::string> skills;
};

struct Segment
{
    int length;
    std::string unit;
    float damageReduction;
    sf::Vector2f position;
};

struct WeaponModel 
{
    Model* model;
    bool sfxAngle;
    bool lock;
    float sfxRotationValue;
    sf::Vector2i sfxFlip;
    bool fliped;
    float angle;
};

enum class UnitListenerEvent 
{
    uleNone,
    uleGetItem,
    uleTakeDamage, 
    uleDealDamage, 
    uleDealDamageCritical, 
    uleDealDamageSession,
    uleEnemyRange, 
    uleCastSkill, 
    uleWithoutTakeDamage,
    uleKillUnit,
    uleKillUnitSummoned,
    uleFatalDamage,
    uleStand,
    uleUseConsumible,
    uleUsePotion
};

class Manager;

class SkillSelectUnitSession;

class Passive;

class Player;

class Item;

class Unit: public Object
{
    public:
        std::list<SkillSelectUnitSession*> sessions;
        sf::Text *label;
        Model *model;
        SourceBar* healthBar;
        Manager *manager;
        Movement *movement;
        Stats::Stats *stats;
        Intelligence *intelligence;
        Dialog *dialog;
        Inventory *inventory;
        Ability* movementAbility;
        std::vector<Ability*> abilities;
        std::list<Passive*> passives;
        std::vector<std::string> itemDrops;
        sf::Vector2f movePointRegion;
        sf::Vector2f lastMoveDirection;
        sf::Vector2f dialogPosition;
        Player* player;
        Unit* summoner;
        sf::RectangleShape* abilityChargeBarBackground;
        sf::RectangleShape* abilityChargeBarPower;
        sf::CircleShape* shadow;
        sf::FloatRect collisionBounds;
        Sight* sight;
        SpecialEffect* sfxSlider;

        std::vector<SkillTreeItem> skillTree;
        std::vector<int> skillTreeChoosen;
        std::vector<SkillTreeItem> passiveTree;
        std::vector<int> passiveTreeChoosen;

        Segment segment;
        Unit* head;
        Unit* segmentFront;
        std::vector<Unit*> segments;

        int owner;
        int group;
        int index;
        int lastCastedAbility;
        int passivesLimit;
        int aggroPriority;
        float pause;
        float clockTimer;
        float timeInteract;
        float timeInteractLimit;
        float invisibilityTimer;
        float invisibilityInvulnerability;
        float sleepInvulnerability;
        float hiddenTimer;
        float invulnerabilityTimer;
        float etherealTimer;
        float attributePercent;
        float damagePercent;
        float shadowPosition;
        float foodEfficiency;
        float segmentDistance;
        float segmentSequentialDeathTimer;
        float segmentMarkedToDeath;
        float sliding;
        float slideCooldown;
        bool invisible;
        bool alive;
        bool removable;
        bool hero;
        bool labelled;
        bool general;
        bool temporary;
        bool npc;
        bool ethereal;
        bool channeling;
        bool deathTriggered;
        bool useDialog;
        bool stunned;
        bool giveRewards;
        bool summoned;
        bool summonedPortal;
        bool motionTrail;
        bool motionTrailOriginal;
        bool fatalDamage;
        bool itemDropListGenerated;
        bool diesWithSummoner;
        bool disabled;
        bool enchanted;
        bool sleeping;
        bool snared;
        bool active;
        bool sightReduced;
        bool applyPassives;
        bool terrainImmune;
        bool elite;
        bool invincible;
        bool camouflageDetected;
        bool hitAnimation;  
        bool isSegment;
        bool starterItems;
        bool silent; 
        bool prioritySpawn;
        bool foodLowInfo;
        bool clash;
        bool companion;
        bool hideHealthBar;
        
        float temporaryTime;
        float temporaryTimeMax;
        float clockCountValue;
        float clockCountLimit;
        float dustFrequency;
        float dustFrequencyCurrent;
        float foodFrequency;  
        float sightRadiusDefault;
        float camouflage;
        float saturation;
        float segmentTotalDamageCooldown;
        float segmentTotalDamageCooldownMax;
        float periodicCheckoutsCooldownMax;
        float periodicCheckoutsCooldown;
        
        std::string textureDust;
        std::string icon;
        std::string originFile;
        std::string title;
        std::string caption;
        std::string summonedGroupId;
        std::string portrait;
        std::string lastUsedItem;
        std::string lastPickedItem;
        std::string animation;
        std::string sfxDeath;
        std::string filename;
        std::string itemDropName;
        std::string weaponName;
        std::string weaponNameCurrent;
        std::string weaponNameCurrentSecondary;
        std::string origin;
        Ability* chargingAbility;
        Ability* weaponAbilityPrimary;

        float weaponSfxDistance;

        std::vector<WeaponModel> weapons;

        candle::RadialLight light;

        Unit(std::string filename, sf::Vector2f position, int const owner, Manager* manager, bool const hero = false, bool const starterItems = true);
        ~Unit();

        bool generateItemDropList();

        bool loadAttributes(json& jsonFile);
        bool loadPassives(json& jsonFile);
        bool kill();
        bool onMousePress(sf::Vector2f position, int button);
        bool inMousePress(sf::Vector2f position, int button);
        bool onKeyPress(sf::Vector2f position, int key);
        bool inKeyPress(sf::Vector2f position, int key);
        bool unitShadowMove(sf::Vector2f position, int key);
        bool update(float timer);
        bool load(std::string filename, sf::Vector2f position);
        bool loadAbility(std::string abilityname, int hotkey = -1, bool permanent = false, bool updateHotkey = false);
        bool loadAbilities(json &jsonFile);
        bool loadMovementAbility(std::string abilityname);
        bool loadPassive(std::string passivename, bool permanent = false, bool gotThisTurn = false);
        bool loadSkillTree(std::string filename);
        bool loadPassiveTree(std::string filename);
        bool loadStarterItems(json& jsonFile);
        bool addAbility(Ability* ability, int hotkey = -1, bool storage = false, bool updateHotkey = false);
        bool addPassive(Passive* passive, bool storage = false);
        bool updateLabel(std::string caption);
        bool setSegment(bool value);
        bool movePoint(sf::Vector2f position, float speedFactor = 1.f);
        bool movePointControl(sf::Vector2f position);
        bool reset();
        bool eventAttacked(Unit &unit);
        bool seekEnemies();
        bool interact();
        bool checkDialogInteraction();
        bool checkPassives(std::string name);
        bool updateInvisibility(float timer);
        bool checkInvisibility();
        bool setInvisibility(bool enabled, float value = 0.f, float valueInvulnerability = 0.5f);
        bool disableInvisibility();
        sf::Vector2f knockback(float speed, sf::Vector2f anglePoint);
        int getBiggestHotkeyAbility();
        int getLastAvailableHotkeyAbility(int hotkey = -1);
        bool getNearestDialog(sf::Vector2f position);
        bool updateJoystickMovement();
        bool setMotionTrail();
        bool resetMotionTrail();
        bool breakSleep();
        bool triggerSleep();
        bool updateBuffs();
        bool updateChargedSkill();
        bool updateDust(float timer);
        bool updateCollision();
        bool updateFood(float timer);
        sf::Vector2f getMousePosition();
        bool createSegments();
        bool destroySegments();
        bool updateSegments(float timer);
        bool deleteAbilities();
        bool deletePassives();

        bool clearSessions();
        bool clearMissiles();
        bool clearMissilesAbilityAll(Ability *ability);
        bool clearMissilesAbility(Ability *ability);
        bool clearDependencies();
        bool clearAITargets();

        Ability* getAbilityByHotkey(int hotkey);
        Ability* getLastCastedAbility();
        bool removeAbilityFromList(Ability* ability);
        std::list<Passive*> getPassivesList();

        float getSightRadius();

        bool addWeapon(Item* item);
        bool updateWeapon();
        bool removeWeapon();
        bool updateWeaponRotation(float angleInitial);

        bool eventListener(UnitListenerEvent eventType = UnitListenerEvent::uleNone, Unit *unitValue = nullptr, int intValue = 0, float floatValue = 0.f, std::string source = "");
        bool periodicCheckouts(float timer);
};

#endif

