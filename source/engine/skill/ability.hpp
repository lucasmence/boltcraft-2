#include "../object/object.hpp"
#include "../library/json.hpp"
#include "../library/textLib.hpp"
#include "../library/missileLib.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef ABILITY_HPP
#define ABILITY_HPP

class Language;

class Unit;

class Manager;

class SpecialEffect;

class Passive;

class AbilityMemoryData
{
    public:
        Unit *target;

        AbilityMemoryData();
        ~AbilityMemoryData();
};

struct Data;

struct AbilityAttributeField
{
    std::string key;
    float coefficient;
    float value;
    float limit;
};

struct AbilityAttribute
{
    std::string name;
    float value;
    std::vector<AbilityAttributeField> fields;
};

struct AIAttribute
{
    std::string name;
    float value;
};

struct ParticlesAbility
{
    sf::Color color;
    int count;
    float duration;
    float size;
    float particleScaleReduction;
    float rotation;
    float speed;
    int particleAlphaReduction;
};

class Ability: public Object
{
    public:
        Manager *manager;
        Unit *unit;
        Ability *parent;
        AbilityMemoryData *memoryData;
        std::vector<AbilityAttribute> attributes;
        std::vector<AIAttribute> aiAttributes;
        std::vector<Passive*> passives;
        std::vector<std::string> passivesName;
        std::vector<std::string> dialog;
        std::vector<std::string> soundNames;
        missiles::MissileData missileData;
        ParticlesAbility particles;
        std::string keyword;

        bool available = true;
        bool blocked = false;
        bool useUnit = true;
        bool active = false;
        bool triggered = true;
        bool stopMovement = true;
        bool stageAbility = false;
        bool useBonus = false;
        bool externalCall = false;
        bool updateTooltip = false;
        bool subAbility = false;
        bool attributeUpdate = true;
        bool attributeUpdateLock = false;
        bool triggerCastEvent = true;
        bool permanent = false;
        bool updateSubAbilities = false;
        bool castTimeShow = false;
        bool sfxCastBound = true;
        bool hudPassiveAfter = false;
        bool achievement = false;
        bool weapon = false;
        bool weaponDamage = false;
        bool ignoreWeaponAnimation = false;
        bool saveOnFile = true;
        bool silentCast = false;
        bool loudCast = false;

        int hotkey = 1;
        int stage = 0;
        int limit = -1;
        std::vector<bool> weaponTrigger = { true };

        float cooldownTime = 0.f;
        float cooldownMax = 5.f;
        float cooldownMaxBonus = 0.f;
        float cooldownMaxDefault = 0.f;
        float cooldownReduction = 0.f;
        float castingTime = 0.f;
        float castingTimeMax = 0.25f;
        float energyCost = 0.f;
        float energyCostDefault = 0.f;
        float energyCostReduction = 0.f;
        float energyCostIncrease = 0.f;
        float cameraShake = 0.f;
        float cameraShakeDamage = 0.f;
        float errorSoundTimer = 0.f;
        float loadTimeMax;
        float loadTime;
        float sfxCastingTime;
        float sfxCastedTime;
        float efficiency;

        sf::Vector2f positionBegin;
        sf::Vector2f positionEnd;
        std::string filename;
        std::string name;
        std::string icon;
        std::string caption;
        std::string description;
        std::string iconDefault;
        std::string captionDefault;
        std::string descriptionDefault;
        std::string animation = "";
        std::string soundNameCast;
        std::string sfxCasting;
        std::string sfxCasted;
        std::string specialization;
        std::string animationWeapon = "";
        std::vector<std::string> animationWeapons = { };

        Ability();

        virtual bool setAttributeUpdate(bool value);
        virtual bool load(json& jsonFile);
        virtual bool loadAttributes(json& jsonFile);
        virtual bool loadPassives(json& jsonFile);
        virtual bool loadDialog(json& jsonFile);
        virtual bool loadAIAttributes(json& jsonFile);
        virtual bool update(float timer);
        virtual bool updateAttributes(int chargeValue = -1);
        virtual bool cast(float &energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        virtual bool childrenCall(const long int id);
        virtual bool loadLanguage();
        virtual bool clearMemoryData();
        virtual SpecialEffect* specialEffect(std::string texture, std::string sound, sf::Vector2f position, float duration, float scaleValue);
        virtual std::string getField(std::string fieldName);
        virtual bool setField(std::string fieldName, Data data);
        virtual bool childObjectDestroyed(Object* object);
        virtual float getAttributesValue(std::string key, int chargeValue = -1);
        virtual float getAIAttributesValue(std::string key, float defaultName = -1);
        virtual bool setAttributeUpdateLock(bool value);
        virtual bool reset();
        virtual bool getFieldChargeValue(std::string& fieldName, int& chargeValue);
        virtual bool createSfx(std::string sfx, float time, float timeDefault = 0.f);
        virtual float getEnergyCost();
        virtual bool updatePassives();
        virtual bool subAbilitiesAvailable();
        virtual float getRange(float defaultValue = 0.f);
        virtual bool getAvailableCastAI();
        virtual bool generateParticles(Unit* target);
        virtual bool weaponAnimationCast();

        virtual ~Ability() = default;

};

#endif

