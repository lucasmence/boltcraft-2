#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLCONSECUTIVECAST_HPP
#define SKILLCONSECUTIVECAST_HPP

struct ConsecutiveSkill
{
    int skillOrder;
    float delay;
};

class SkillConsecutiveCast: public AbilityActive
{
    public:

        std::vector<ConsecutiveSkill> consecutiveSkills;
        int consecutiveSkill;
        float delayValue = 0.f;
        float angleCast = 0.f;
        bool silence;

        SkillConsecutiveCast();
        ~SkillConsecutiveCast();
        bool load(json& jsonFile);
        bool update(float timer);
        bool castSkill();
        bool clear();
        std::string getField(std::string fieldName);
};

#endif
