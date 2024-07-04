#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once

#pragma once 

#ifndef SKILLAOEDAMAGEOVERTIME_HPP
#define SKILLAOEDAMAGEOVERTIME_HPP

class SkillAoeDamageOverTime: public AbilityActive
{
    public:
        std::vector<std::string> icons;
        std::vector<std::string> captions;
        std::vector<std::string> descriptions;
        std::vector<float> energyCosts;
        std::vector<float> cooldowns;
        SpecialEffect *specialEffect;
        float area;
        float damage;
        float damageBonusSingleTarget;
        float criticalChance;
        float lifesteal;
        float scale;
        float intervalTime;
        float intervalTimeBuff;
        float intervalTimeMax;
        float intervalTimeBuffMax;
        int damageType;
        bool heal;
        bool running;
        std::string specialEffectTexture;
        std::string soundName;

        SkillAoeDamageOverTime();
        ~SkillAoeDamageOverTime();
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        bool dealDamage(float timer);
        std::string getField(std::string fieldName);
};

#endif
