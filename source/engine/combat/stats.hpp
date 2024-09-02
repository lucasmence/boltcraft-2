#include <string>
#include <vector>

#pragma once

#ifndef STATS_HPP
#define STATS_HPP

namespace Stats
{
    enum class ValueType {vtHealth, vtEnergy, vtShield};
    enum class AttributeType
    {
        atHealth,
        atHealthMax,
        atEnergy,
        atEnergyMax,
        atPhysicalArmor,
        atMagicalArmor,
        atHealthRegeneration,
        atEnergyRegeneration,
        atMissingHealth,
        atMissingEnergy,
        atTenacity,
        atMovementSpeedBonus,
        atAttribute,
        atShield,
        atShieldMax,
        atShieldRegeneration,
        atHealthRegenerationPerLevel,
        atEnergyRegenerationPerLevel,
        atFood,
        atFoodMax,
        atSightRadius,
        atCriticalChance,
        atWeaponDamage,
        atGoldGathering,
        atAdrenalineReceived,
        atMerchantDiscount
    };

    class Attribute
    {
        public:
            std::string name;
            float base;
            float bonus;
            float valuePerLevel;

            Attribute();
            ~Attribute();
            void reset();
    };

    class Stats
    {
        public:
            std::vector<Attribute> attributes;
            int level = 1;
            int experience = 0;
            float health = 10.f;
            float healthMax = 10;
            float healthMaxBonus = 0;
            float healthRegeneration = 0.f;
            float healthRegenerationBonus = 0.f;
            float energy = 10.f;
            float energyMax = 10;
            float energyMaxBonus = 0;
            float energyRegeneration = 0.f;
            float energyRegenerationBonus = 0.f;
            float armorPhysical = 0.f;
            float armorPhysicalBonus = 0.f;
            float armorMagical = 0.f;
            float armorMagicalBonus = 0.f;
            float attackSpeedBonus = 0.f;
            float attackDamageBonus = 0.f;
            float healthPerLevel = 0.f;
            float energyPerLevel = 0.f;
            float armorPhysicalPerLevel = 0.f;
            float armorMagicalPerLevel = 0.f;
            float healthRegenerationPerLevel = 0.f;
            float energyRegenerationPerLevel = 0.f;
            float movementSpeedPerLevel = 0.f;
            float movementSpeedBonus = 0.f;
            float tenacity = 0.f;
            float tenacityBonus = 0.f;
            float shield = 0;
            float shieldMax = 0;
            float shieldPerLevel = 0.f;
            float shieldRegeneration = 0.f;
            float shieldRegenerationPerLevel = 0.f;
            float criticalChance = 0.f;
            float weaponDamage = 0.f;
            float goldGathering = 0.f;
            float merchantDiscount = 0.f;
            float adrenalineReceived = 0.f;
            float sightRadius = 0.f;
            float food = 75.f;
            float foodMax = 100.f;
            bool regenerationEnabled = true;

            Stats();
            ~Stats();
    };

    float statsPercentual(Stats *stats, ValueType type);
    std::string statsPercentualToString(Stats *stats, ValueType type);
    void resetBonus(Stats *stats);
    bool gainExperience(Stats *stats, int experienceValue, int levelLimit);
    int checkLevel(int experienceValue, int levelLimit);
    int getLevelExperience(int level, int levelLimit);
    float getAttribute(AttributeType type, Stats *stats, std::string attributeName = "");
    float getAttributeDirect(Attribute attribute, Stats *stats, bool onlyPositive = true);
    float addOrSetAttribute(AttributeType type, Stats *stats, float value, std::string attributeName = "", bool add = true);
    bool copyAttributes(Stats *statsCopy, Stats *statsPaste, bool onlyPositive = true, float percent = 1.f);
    bool takeAttributes(Stats *statsBase, Stats *statsTarget, bool onlyPositive = true, float percent = 1.f);
    bool updateShield(Stats* stats);
    bool clearAttributes(Stats* stats);
    bool clearBonusAttributes(Stats* stats);
    bool copyBaseStats(Stats* statsCopy, Stats* statsPaste);
    bool copyCurrentStats(Stats* statsCopy, Stats* statsPaste);
    AttributeType stringToAttribute(std::string attribute);
}

#endif


