#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLCYCLE_HPP
#define SKILLCYCLE_HPP

class SkillCycle: public AbilityActive
{
    public:
        SpecialEffect* specialEffect;
        std::vector<std::string> icons;
        std::vector<std::string> captions;
        std::vector<std::string> descriptions;
        std::vector<float> energyCosts;
        std::vector<float> cooldowns;
        float intervalTime;
        float intervalTimeMax;
        float scale;
        std::string soundName;
        std::string specialEffectTexture;
        bool running;

        SkillCycle();
        ~SkillCycle();
        bool load(json& jsonFile);
        bool update(float timer);
        bool execute(float timer);
        std::string getField(std::string fieldName);
};

#endif
