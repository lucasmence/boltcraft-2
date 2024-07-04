#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include "../../world/prop.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSUMMON_HPP
#define SKILLSUMMON_HPP

struct SkillSummonProp
{
    Prop* prop;
    float duration;
};

class SkillSummon: public AbilityActive
{
    public:
        std::list<SkillSummonProp> props;
        std::vector<sf::Vector2f> castList;
        std::vector<int> regions;
        float duration;
        float range;
        float scale;
        float distanceSpawn;
        float attributePercent;
        float damagePercent;
        float energyCostLimit;
        float armorReduction;
        float alreadySummonedRange;
        float cooldownDefault;
        float castingTimeDefault;
        float cooldownCheckUnitAliveMax;
        float cooldownCheckUnitAlive;
        bool follower;
        bool giveRewards;
        bool diesWithSummoner;
        bool copyAttributes;
        bool decoy;
        bool decoyCopyAbilities;
        bool decoyCopyWeapon;
        bool shadow;
        bool applyPassives; 
        bool move;
        bool applyBuffsOldSummoned;
        bool tauntEnemies;
        bool random;
        bool copyHealth;
        bool moveOnRecast;
        bool unitSpawned;
        int total;
        int limitCast;
        int alliance;
        int energyCostDefault;
        sf::Color rgba;
        std::string unitData;
        std::string unitDataSecondary;
        std::string propData;
        std::string environmentData;
        std::string specialEffectTexture;
        std::string specialEffectRecastMove;
        std::string soundName;
        std::string unitName;
        std::string unitNameSecondary;
        std::string sfxDeath;
        std::vector<std::string> units;
   

        SkillSummon();
        ~SkillSummon();
        bool load(json& jsonFile);
        bool update(float timer);
        bool spawnUnit(std::string data, int index, sf::Vector2f position);
        bool spawnProp(std::string data, int index, sf::Vector2f position);
        bool spawnEnvironment(std::string data, int index, sf::Vector2f position);
        bool cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        bool checkUnitAlive();
        bool toggleRecast(bool value);
        bool recastMove();
        sf::Vector2f getRegion(int index, sf::Vector2f defaultPosition);
        std::string getField(std::string fieldName);
        std::string getUnitName(std::string jsonPath);
};

#endif
