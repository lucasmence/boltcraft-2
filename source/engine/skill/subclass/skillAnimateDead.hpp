#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include "../../world/prop.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLANIMATEDEAD_HPP
#define SKILLANIMATEDEAD_HPP

class SkillAnimateDead: public AbilityActive
{
    public:
        std::vector<sf::Vector2f> castList;
        float duration;
        float range;
        float scale;
        float distanceSpawn;
        float attributePercent;
        float damagePercent;
        float energyCostLimit;
        float armorReduction;
        float alreadySummonedRange;
        float damagePerSecond;
        bool follower;
        bool giveRewards;
        bool diesWithSummoner;
        bool copyAttributes;
        bool decoy;
        bool decoyCopyAbilities;
        bool applyPassives; 
        bool move;
        bool applyBuffsOldSummoned;
        bool graveyardRemove;
        int total;
        int limitCast;
        sf::Color rgba;
        std::string specialEffectTexture;
        std::string soundName;
        std::string sfxDeath;

        SkillAnimateDead();
        ~SkillAnimateDead();
        bool load(json& jsonFile);
        bool update(float timer);
        bool spawnUnit(std::string data, int index, sf::Vector2f position);
        bool cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        std::string getField(std::string fieldName);
};

#endif
