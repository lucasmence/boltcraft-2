#include "missile.hpp"
#include "skillSelectUnit.hpp"
#include "../sfx/specialEffect.hpp"
#include "../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef BUFF_HPP
#define BUFF_HPP

enum class BuffType {btBuff, btDebuff};
enum class EnchantType {etNone, etFear, etCharm, etConfusion};

struct Data;

class Buff: public SkillSelectUnit
{
    public:
        std::vector<std::string> abilitiesData;
        std::vector<std::string> buffsBlacklist;
        std::vector<std::string> buffsWhitelist;
        std::vector<std::string> specializations;
        Stats::Stats stats;
        Ability *abilityParent;
        float stun;
        float invisible;
        float invisibleInvulnerability;
        float damage;
        float damageInstant;
        float damageInstantStack;
        float lifesteal;
        float criticalChance;
        float movementSpeed;
        float movementSpeedStack;
        float attackSpeed;
        float attackDamage;
        float armorPhysical;
        float armorMagical;
        float knockbackSpeed;
        float tenacity;
        float energyRestore;
        float energyRestoreInstant;
        float maximumRange;
        float leashRange;
        float leashSpeed;
        float shieldValue;
        float scaleSfx;
        float scaleBeamSfx;
        float effectRange;
        float blindnessRange;
        float enchantInterval;
        float energyCostReduction;
        float attributesScale;
        float animationSpeed;
        float cooldownReduction;
        float food;
        float foodInstant;
        float foodEfficiency;
        float abilityEfficiency;
        float efficiencyRange;
        float efficiencyMinValue;
        float executeHealthBelow;
        float executeHealthBelowElite;
        float criticalChanceBonus;
        int adrenalineRestore;
        int adrenalineRestoreInstant;
        int goldGain;
        bool textureBeamRepeat;
        bool ignoreTenacity;
        bool percentage;
        bool percentageDamageInstant;
        bool percentageDamage;
        bool percentageEnergyRestore;
        bool knockbackMissile;
        bool removeDebuff;
        bool kill;
        bool silence;
        bool disarm;
        bool disable;
        bool airborne;
        bool sleep;
        bool banish;
        bool ethereal;
        bool invulnerable;
        bool useCustomPosition;
        bool removeOnDebuff;
        bool snare;
        bool leash;
        bool ghost;
        bool updateBuff;
        bool useOwnerPosition;
        bool taunt;
        bool damageShieldsOnly;
        bool forceTaunt;
        bool workAgainstSummonedUnit;
        bool sessionDamage;
        bool surpriseAttack;
        bool resetWhenStacksFull;
        bool removeInvisibility;
        bool saturation;
        bool groundImmunity;
        bool lethalDamage;
        int damageType;
        int group;
        int targetsLimit;
        EnchantType enchant;
        BuffType buffType;
        sf::Color color;
        sf::Color colorSfx;
        std::string immunity;

        float damageInstantPercentageCurrentHealth;
        float damageInstantPercentageMissingHealth;
        float targetKillCooldownReductionPercentage;
        std::string specialEffectPointTexture;
        std::string comboTrigger;
        std::string adrenalineRestoreWeapon;

        Buff();
        ~Buff();

        std::string getField(std::string fieldName);
        bool setField(std::string fieldName, Data data);
        bool load(json& jsonFile);
        bool update(float timer);
        SkillSelectUnitSession* addSession(Unit *target,
                                           bool defaultTargetRules = true,
                                           Missile *missile = nullptr,
                                           sf::Vector2f position = sf::Vector2f(-1.f, -1.f));
        virtual bool deactivate(SkillSelectUnitSession* session);
        virtual bool initiate(SkillSelectUnitSession* session);
        bool loadAttributes(json& jsonFile);
        bool removeSession(SkillSelectUnitSession* session);
        bool generateFog(float range, sf::Color color, Unit* unit);
        bool removeFog(Unit* unit);
        bool generateSfx(SkillSelectUnitSession* session);
        bool generateSfxDelay(SkillSelectUnitSession* session);
        bool checkAbilitiesData(std::string name);
        bool checkAbilitiesAffected(SkillSelectUnitSession* session, std::string name);
        bool checkAbilitiesSpecialization(std::string name);
        bool updateAbilitiesAffected(SkillSelectUnitSession* session);
        bool addBuffs(SkillSelectUnitSession* session);
        bool removeBuffs(SkillSelectUnitSession* session);
        bool updateBuffs(SkillSelectUnitSession* session);
        bool updateSfxStack(SkillSelectUnitSession* session);
        bool generateSfxMain(SkillSelectUnitSession* session);
        bool checkBuffsBlacklist(Unit* unit);
        bool checkBuffsWhitelist(Unit* unit);
        bool checkBuffsBlocklist(Unit* unit);
        float damagePercentageValue(Unit* unit, float value);
};

#endif



