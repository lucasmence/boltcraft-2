#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLPASSIVE_HPP
#define SKILLPASSIVE_HPP

class SkillPassive: public AbilityActive
{
    public:
        float duration;
        float durationMax;
        std::string soundName;

        SkillPassive();
        ~SkillPassive();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
