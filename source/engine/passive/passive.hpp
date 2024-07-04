#include "../object/object.hpp"
#include "../library/json.hpp"
#include "../library/textLib.hpp"
#include "../skill/ability.hpp"
#include "../skill/buff.hpp"
#include "../unit/unit.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVE_HPP
#define PASSIVE_HPP

struct PassiveData
{
    Unit* unitValue;
    int intValue;
    float floatValue;
    std::string source;
};

class Manager;

class Passive: public Object
{
    public:
        Manager *manager;
        Unit *unit;
        SpecialEffect* specialEffectTriggerReady;
        SpecialEffect* modelSfx;
        std::vector<AbilityAttribute> attributes;
        std::vector<UnitListenerEvent> events;
        std::vector<Buff*> buffs;
        std::vector<std::string> buffsName;
        std::vector<Ability*> abilities;
        std::vector<std::string> abilitiesName;
        std::vector<std::string> abilitiesEvent;
        std::vector<Passive*> passives;
        std::vector<std::string> passivesName;
        std::vector<std::string> buffsBlacklistEvent;
        std::vector<std::string> buffsWhitelistEvent;
        PassiveData data;

        bool active = false;
        bool triggered = true;
        bool attributeUpdate = true;
        bool updateTooltip = false;
        bool available = true;
        bool withoutTakeDamage = false;
        bool permanent = false;
        bool triggerSummonedUnits = true;
        bool sfxBehind = false;
        bool removeWhitelistBuff = false;
        bool sfxCastPosition = false;
        bool subPassiveExtraFields = false;
        bool hidden = false;
        bool stackable = false;
        bool gotThisTurn = false;

        float cooldownTime = 0.f;
        float cooldownMax = 0.f;
        float cooldownTriggerTime = 0.f;
        float cooldownTriggerTimeMax = 5.f;
        float rangeCheckCycleTimeMax = 0.f;
        float rangeCheckCycleTime = 0.f;
        float rangeCheckEnemy = 0.f; 
        bool autoCast = false;

        int triggerCount;
        int triggerCountCurrent;
        int buffsStack;

        std::string filename;
        std::string name;
        std::string icon;
        std::string caption;
        std::string description;
        std::string specialEffectTriggerReadyTexture;
        std::string sfx;
        std::string sfxPosition;
        std::string sfxCast;
        std::string sfxMissiles;
        std::string unitSummon;
        std::string source;

        bool destroyAbilities();
        bool updateAbilities();

        Passive();
        virtual ~Passive() = default;
   
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        virtual bool checkEvent(UnitListenerEvent event);
        virtual bool loadLanguage();
        virtual std::string getField(std::string fieldName);
        virtual bool checkRangeEvent(float timer);
        virtual bool checkRangeTrigger();

        virtual bool loadEvents(json& jsonFile);

        virtual float getAttributesValue(std::string key, std::string attributeName = "");
        virtual bool setAttributeUpdate(bool value);
        virtual bool loadAttributes(json& jsonFile);
        virtual bool updateAttributes();
        virtual bool updatePassives();
        virtual bool checkAbilitiesEventData(std::string name);
        virtual bool checkBuffsWhitelist();
        virtual bool checkBuffsBlacklist();
        virtual bool actionRemoveWhitelistBuff();
       
};

#endif

