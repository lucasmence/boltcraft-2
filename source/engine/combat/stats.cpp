#include "stats.hpp"
#include <cmath>
#include <iostream>

namespace Stats
{
    Attribute::Attribute()
    {
        this->reset();
    }

    Attribute::~Attribute()
    {
        this->reset();
    }

    void Attribute::reset()
    {
        this->name = "";
        this->base = 0.f;
        this->bonus = 0.f;
        this->valuePerLevel = 0.f;
    }

    Stats::Stats()
    {
        this->attributes.clear();
        this->level = 1;
        this->experience = 0;
        this->health = 10.f;
        this->healthMax = 0;
        this->healthMaxBonus = 0;
        this->healthRegeneration = 0.f;
        this->healthRegenerationBonus = 0.f;
        this->energy = 0.f;
        this->energyMax = 0;
        this->energyMaxBonus = 0;
        this->energyRegeneration = 0.f;
        this->energyRegenerationBonus = 0.f;
        this->armorPhysical = 0.f;
        this->armorPhysicalBonus = 0.f;
        this->armorMagical = 0.f;
        this->armorMagicalBonus = 0.f;
        this->attackSpeedBonus = 0.f;
        this->attackDamageBonus = 0.f;
        this->healthPerLevel = 0.f;
        this->energyPerLevel = 0.f;
        this->armorPhysicalPerLevel = 0.f;
        this->armorMagicalPerLevel = 0.f;
        this->healthRegenerationPerLevel = 0.f;
        this->energyRegenerationPerLevel = 0.f;
        this->tenacity = 0.f;
        this->tenacityBonus = 0.f;
        this->movementSpeedPerLevel = 0.f;
        this->movementSpeedBonus = 0.f;
        this->shield = 0.f;
        this->shieldMax = 0.f;
        this->shieldRegeneration = 0.f;
        this->shieldRegenerationPerLevel = 0.f;
        this->food = 90.f;
        this->foodMax = 100.f;
        this->sightRadius = 0.f;
        this->criticalChance = 0.f;
        this->weaponDamage = 0.f;
        this->goldGathering = 0.f;
        this->merchantDiscount = 0.f;
        this->adrenalineReceived = 0.f;
        this->regenerationEnabled = true;
    }
    Stats::~Stats()
    {
        this->attributes.clear();
    }

    float statsPercentual(Stats *stats, ValueType type)
    {
        switch (type)
        {
            case (ValueType::vtHealth):
            {
                if (getAttribute(AttributeType::atHealthMax, stats) > 0.f)
                    return (getAttribute(AttributeType::atHealth, stats) / getAttribute(AttributeType::atHealthMax, stats));
                break;
            }
            case (ValueType::vtEnergy):
            {
                if (getAttribute(AttributeType::atEnergyMax, stats) > 0.f)
                    return (getAttribute(AttributeType::atEnergy, stats) / getAttribute(AttributeType::atEnergyMax, stats));
                break;
            }
            case (ValueType::vtShield):
            {
                if (getAttribute(AttributeType::atShieldMax, stats) > 0.f)
                    return (getAttribute(AttributeType::atShield, stats) / getAttribute(AttributeType::atShieldMax, stats));
                break;
            }
        }
        return 0.f;
    }

    std::string statsPercentualToString(Stats *stats, ValueType type)
    {
        float percentualValue = statsPercentual(stats, type);
        if (percentualValue < 0.10f)
            return "0";
        else if (percentualValue >= 0.10f && percentualValue < 0.20f)
            return "1";
        else if (percentualValue >= 0.20f && percentualValue < 0.30f)
            return "2";
        else if (percentualValue >= 0.30f && percentualValue < 0.40f)
            return "3";
        else if (percentualValue >= 0.40f && percentualValue < 0.50f)
            return "4";
        else if (percentualValue >= 0.50f && percentualValue < 0.60f)
            return "5";
        else if (percentualValue >= 0.60f && percentualValue < 0.70f)
            return "6";
        else if (percentualValue >= 0.70f && percentualValue < 0.80f)
            return "7";
        else if (percentualValue >= 0.80f && percentualValue < 0.90f)
            return "8";
        else if (percentualValue >= 0.90f && percentualValue < 0.95f)
            return "9";
        else if (percentualValue >= 0.95f)
           return "10";

        return "0";
    }

    void resetBonus(Stats *stats)
    {
        stats->armorPhysicalBonus = 0.f;
        stats->armorMagicalBonus = 0.f;
        stats->energyMaxBonus = 0.f;
        stats->energyRegenerationBonus = 0.f;
        stats->healthMaxBonus = 0.f;
        stats->healthRegenerationBonus = 0.f;
        stats->attackSpeedBonus = 0.f;
        stats->attackDamageBonus = 0.f;
    }

    bool gainExperience(Stats *stats, int experienceValue, int levelLimit)
    {
        stats->experience += experienceValue;
        if (stats->experience > 4640)
            stats->experience = 4640;
        int currentLevel = checkLevel(stats->experience, levelLimit);
        if (currentLevel != stats->level)
        {
            stats->level = currentLevel;
            return true;
        }
        else return false;
    }

    int checkLevel(int experienceValue, int levelLimit)
    {
        int maxExp = 0;
        int currentLevel = 1;

        for (int index = 2; index <= levelLimit; index++ )
        {
            maxExp = getLevelExperience(index, levelLimit);
            if (experienceValue >= maxExp)
                currentLevel = index;
        }

        return currentLevel;
    }

    int getLevelExperience(int level, int levelLimit)
    {
        if (level > levelLimit)
            level = levelLimit;
        return 5 * (pow(level,2) + level - 2);
    }

    bool copyCurrentStats(Stats* statsCopy, Stats* statsPaste)
    {
        statsCopy->level = statsPaste->level;
        statsCopy->experience = statsPaste->experience;
        statsCopy->health = statsPaste->health;
        statsCopy->energy = statsPaste->energy;
        statsCopy->energyRegeneration = statsPaste->energyRegeneration;
        return true;
    }

    bool copyBaseStats(Stats* statsCopy, Stats* statsPaste)
    {
        statsCopy->level = statsPaste->level;
        statsCopy->experience = statsPaste->experience;
        statsCopy->health = statsPaste->health;
        statsCopy->healthMax = statsPaste->healthMax;
        statsCopy->healthRegeneration = statsPaste->healthRegeneration;
        statsCopy->energy = statsPaste->energy;
        statsCopy->energyMax = statsPaste->energyMax;
        statsCopy->energyRegeneration = statsPaste->energyRegeneration;
        statsCopy->armorPhysical = statsPaste->armorPhysical;
        statsCopy->armorMagical = statsPaste->armorMagical;
        statsCopy->healthPerLevel = statsPaste->healthPerLevel;
        statsCopy->energyPerLevel = statsPaste->energyPerLevel;
        statsCopy->armorPhysicalPerLevel = statsPaste->armorPhysicalPerLevel;
        statsCopy->armorMagicalPerLevel = statsPaste->armorMagicalPerLevel;
        statsCopy->healthRegenerationPerLevel = statsPaste->healthRegenerationPerLevel;
        statsCopy->energyRegenerationPerLevel = statsPaste->energyRegenerationPerLevel;
        statsCopy->movementSpeedPerLevel = statsPaste->movementSpeedPerLevel;
        statsCopy->movementSpeedBonus = statsPaste->movementSpeedBonus;
        statsCopy->tenacity = statsPaste->tenacity;
        statsCopy->shieldPerLevel = statsPaste->shieldPerLevel;
        statsCopy->shieldRegeneration = statsPaste->shieldRegeneration;
        statsCopy->shieldRegenerationPerLevel = statsPaste->shieldRegenerationPerLevel;
        statsCopy->food = statsPaste->food;
        statsCopy->foodMax = statsPaste->foodMax;
        statsCopy->sightRadius = statsPaste->sightRadius;
        statsCopy->criticalChance = statsPaste->criticalChance;
        statsCopy->weaponDamage = statsPaste->weaponDamage;
        statsCopy->goldGathering = statsPaste->goldGathering;
        statsCopy->merchantDiscount = statsPaste->merchantDiscount;
        statsCopy->adrenalineReceived = statsPaste->adrenalineReceived;
        return true;
    }

    bool copyAttributes(Stats *statsCopy, Stats *statsPaste, bool onlyPositive, float percent)
    {
        for (auto &attributeCopy : statsCopy->attributes)
            for (auto &attributePaste : statsPaste->attributes)
                if (attributeCopy.name == attributePaste.name)
                    attributePaste.bonus += getAttributeDirect(attributeCopy, statsCopy, onlyPositive) * percent;

        return true;
    }

    bool takeAttributes(Stats *statsBase, Stats *statsTarget, bool onlyPositive, float percent)
    {
        for (auto &attributeBase : statsBase->attributes)
            for (auto &attributeTarget : statsTarget->attributes)
                if (attributeBase.name == attributeTarget.name)
                    attributeTarget.bonus -= getAttributeDirect(attributeBase, statsBase, onlyPositive) * percent;

        return true;
    }

    bool clearAttributes(Stats* stats)
    {
        for (auto& attributeBase : stats->attributes)
        {
            attributeBase.base = 0.f;
            attributeBase.bonus = 0.f;
            attributeBase.valuePerLevel = 0.f;
        }

        return true;
    }

    bool clearBonusAttributes(Stats* stats)
    {
        for (auto& attributeBase : stats->attributes)
            attributeBase.bonus = 0.f;

        return true;
    }

    float addOrSetAttribute(AttributeType type, Stats *stats, float value, std::string attributeName, bool add)
    {
        if (value == 0.f)
            return value;

        switch (type)
        {
            case (AttributeType::atHealthMax):
            {
                if (add)
                    stats->healthMaxBonus += value;
                else
                    stats->healthMax = value;
                break;
            }
            case (AttributeType::atHealth):
            {
                if (add)
                    stats->health += value;
                else
                    stats->health = value;
                break;
            }
            case (AttributeType::atEnergyMax):
            {
                if (add)
                    stats->energyMaxBonus += value;
                else
                    stats->energyMax = value;
                break;
            }
            case (AttributeType::atEnergy):
            {
                if (add)
                    stats->energy += value;
                else
                    stats->energy = value;
                break;
            }
            case AttributeType::atPhysicalArmor:
            {
                if (add)
                    stats->armorPhysicalBonus += value;
                else
                    stats->armorPhysical = value;
                break;
            }
            case AttributeType::atMagicalArmor:
            {
                if (add)
                    stats->armorMagicalBonus += value;
                else
                    stats->armorMagical = value;
                break;
            }
            case AttributeType::atHealthRegeneration:
            {
                if (add)
                    stats->healthRegenerationBonus += value;
                else
                    stats->healthRegeneration = value;
                break;
            }
            case (AttributeType::atHealthRegenerationPerLevel):
            {
                if (add)
                    stats->healthRegenerationPerLevel += value;
                else
                    stats->healthRegenerationPerLevel = value;
                break;
            }
            case AttributeType::atEnergyRegeneration:
            {
                if (add)
                    stats->energyRegenerationBonus += value;
                else
                    stats->energyRegeneration = value;
                break;
            }
            case (AttributeType::atEnergyRegenerationPerLevel):
            {
                if (add)
                    stats->energyRegenerationPerLevel += value;
                else
                    stats->energyRegenerationPerLevel = value;
                break;
            }
            case AttributeType::atTenacity:
            {
                if (add)
                    stats->tenacityBonus += value;
                else
                    stats->tenacity = value;
                break;
            }
            case AttributeType::atShieldMax:
            {
                if (add)
                    stats->shieldMax += value;
                else
                    stats->shieldMax = value;
                if (value > 0.f)
                    if (add)
                        stats->shield += value;
                    else
                        stats->shield = value;

                updateShield(stats);
                break;
            }
            case AttributeType::atShield:
            {
                if (add)
                    stats->shield += value;
                else
                    stats->shield = value;
                updateShield(stats);
                break;
            }
            case (AttributeType::atFood):
            {
                if (add)
                    stats->food += value;
                else
                    stats->food = value;

                if (stats->food > stats->foodMax)
                    stats->food = stats->foodMax;
                else if (stats->food < 0.f)
                    stats->food = 0.f;

                break;
            }
            case (AttributeType::atSightRadius):
            {
                if (add)
                    stats->sightRadius += value;
                else
                    stats->sightRadius = value;

                break;
            }
            case (AttributeType::atCriticalChance):
            {
                if (add)
                    stats->criticalChance += value;
                else
                    stats->criticalChance = value;

                break;
            }
            case (AttributeType::atWeaponDamage):
            {
                if (add)
                    stats->weaponDamage += value;
                else
                    stats->weaponDamage = value;

                break;
            }
            case (AttributeType::atGoldGathering):
            {
                if (add)
                    stats->goldGathering += value;
                else
                    stats->goldGathering = value;

                break;
            }
            case (AttributeType::atMerchantDiscount):
            {
                if (add)
                    stats->merchantDiscount += value;
                else
                    stats->merchantDiscount = value;

                break;
            }
            case (AttributeType::atAdrenalineReceived):
            {
                if (add)
                    stats->adrenalineReceived += value;
                else
                    stats->adrenalineReceived = value;

                break;
            }
            case AttributeType::atAttribute:
            {
                if (attributeName != "")
                    for (auto &attribute : stats->attributes)
                        if (attribute.name == attributeName)
                            if (add)
                                return attribute.bonus += value;
                            else
                                return attribute.base = value;

                break;
            }
        }

        return value;
    }

    bool updateShield(Stats* stats)
    {
        float shieldMax = getAttribute(AttributeType::atShieldMax, stats);
        if (stats->shield > shieldMax)
            stats->shield = shieldMax;
        return true;
    }

    float getAttribute(AttributeType type, Stats *stats, std::string attributeName)
    {
        switch (type)
        {
            case AttributeType::atHealth:
            {
                return stats->health;
                break;
            }
            case AttributeType::atHealthMax:
            {
                return stats->healthMax + stats->healthMaxBonus + (stats->healthPerLevel * stats->level);
                break;
            }
            case AttributeType::atEnergy:
            {
                return stats->energy;
                break;
            }
            case AttributeType::atEnergyMax:
            {
                return stats->energyMax + stats->energyMaxBonus + (stats->energyPerLevel * stats->level);
                break;
            }
            case AttributeType::atPhysicalArmor:
            {
                return stats->armorPhysical + stats->armorPhysicalBonus + (stats->armorPhysicalPerLevel * stats->level);
                break;
            }
            case AttributeType::atMagicalArmor:
            {
                return stats->armorMagical + stats->armorMagicalBonus + (stats->armorMagicalPerLevel * stats->level);
                break;
            }
            case AttributeType::atHealthRegeneration:
            {
                return stats->healthRegeneration + stats->healthRegenerationBonus + (stats->healthRegenerationPerLevel * stats->level);
                break;
            }
            case AttributeType::atHealthRegenerationPerLevel:
            {
                return stats->healthRegenerationPerLevel;
                break;
            }
            case AttributeType::atEnergyRegenerationPerLevel:
            {
                return stats->energyRegenerationPerLevel;
                break;
            }
            case AttributeType::atEnergyRegeneration:
            {
                return stats->energyRegeneration + stats->energyRegenerationBonus + (stats->energyRegenerationPerLevel * stats->level);
                break;
            }
            case AttributeType::atMissingHealth:
            {
                return getAttribute(AttributeType::atHealthMax, stats) - getAttribute(AttributeType::atHealth, stats);
                break;
            }
            case AttributeType::atMissingEnergy:
            {
                return getAttribute(AttributeType::atEnergyMax, stats) - getAttribute(AttributeType::atEnergy, stats);
                break;
            }
            case AttributeType::atTenacity:
            {
                return stats->tenacity + stats->tenacityBonus;
                break;
            }
            case AttributeType::atShield:
            {
                return stats->shield;
                break;
            }
            case AttributeType::atShieldMax:
            {
                return stats->shieldMax + (stats->shieldPerLevel * stats->level);
                break;
            }
            case AttributeType::atFood:
            {
                return stats->food;
                break;
            }
            case AttributeType::atFoodMax:
            {
                return stats->foodMax;
                break;
            }
            case AttributeType::atSightRadius:
            {
                return stats->sightRadius;
                break;
            }
            case AttributeType::atCriticalChance:
            {
                return stats->criticalChance;
                break;
            }
            case AttributeType::atWeaponDamage:
            {
                return stats->weaponDamage;
                break;
            }
            case AttributeType::atGoldGathering:
            {
                return stats->goldGathering;
                break;
            }
            case AttributeType::atMerchantDiscount:
            {
                return stats->merchantDiscount;
                break;
            }
            case AttributeType::atAdrenalineReceived:
            {
                return stats->adrenalineReceived;
                break;
            }
            case AttributeType::atShieldRegeneration:
            {
                return stats->shieldRegeneration + (stats->shieldRegenerationPerLevel * stats->level);
                break;
            }
            case AttributeType::atMovementSpeedBonus:
            {
                return stats->movementSpeedBonus + (stats->movementSpeedPerLevel * stats->level) / 100.f;
                break;
            }
            case AttributeType::atAttribute:
            {
                if (attributeName != "")
                    for (auto &attribute : stats->attributes)
                        if (attribute.name == attributeName)
                            return getAttributeDirect(attribute, stats);

                return 0.f;
                break;
            }
        }

        return 0.f;
    }

    float getAttributeDirect(Attribute attribute, Stats *stats, bool onlyPositive)
    {
        float value = attribute.base + attribute.bonus + (attribute.valuePerLevel * stats->level);
        if (value < 0.f && onlyPositive)
            value = 0.f;
        return value;
    }

    AttributeType stringToAttribute(std::string attribute)
    {
        if (attribute == "health")
            return AttributeType::atHealth;

        if (attribute == "health-max")
            return AttributeType::atHealthMax;

        if (attribute == "energy")
            return AttributeType::atEnergy;

        if (attribute == "energy-max")
            return AttributeType::atEnergyMax;

        if (attribute == "physical-armor")
            return AttributeType::atPhysicalArmor;

        if (attribute == "magical-armor")
            return AttributeType::atMagicalArmor;

        if (attribute == "health-regeneration")
            return AttributeType::atHealthRegeneration;

        if (attribute == "energy-regeneration")
            return AttributeType::atEnergyRegeneration;

        if (attribute == "missing-health")
            return AttributeType::atMissingHealth;

        if (attribute == "missing-energy")
            return AttributeType::atMissingEnergy;

        if (attribute == "tenacity")
            return AttributeType::atTenacity;

        if (attribute == "movement-speed-bonus")
            return AttributeType::atMovementSpeedBonus;

        if (attribute == "attribute")
            return AttributeType::atAttribute;

        if (attribute == "shield")
            return AttributeType::atShield;

        if (attribute == "shield-max")
            return AttributeType::atShieldMax;

        if (attribute == "shield-regeneration")
            return AttributeType::atShieldRegeneration;

        if (attribute == "health-regeneration-per-level")
            return AttributeType::atHealthRegenerationPerLevel;

        if (attribute == "energy-regeneration-per-level")
            return AttributeType::atEnergyRegenerationPerLevel;

        if (attribute == "food")
            return AttributeType::atFood;

        if (attribute == "food-max")
            return AttributeType::atFoodMax;

        if (attribute == "sight-radius")
            return AttributeType::atSightRadius;

        if (attribute == "critical-chance")
            return AttributeType::atCriticalChance;

        if (attribute == "weapon-damage")
            return AttributeType::atWeaponDamage;

        if (attribute == "gold-gathering")
            return AttributeType::atGoldGathering;

        if (attribute == "adrenaline-received")
            return AttributeType::atAdrenalineReceived;

        if (attribute == "merchant-discount")
            return AttributeType::atMerchantDiscount;

        return AttributeType::atHealth;
    }
}
