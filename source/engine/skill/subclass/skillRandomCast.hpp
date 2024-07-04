#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLRANDOMCAST_HPP
#define SKILLRANDOMCAST_HPP

class SkillRandomCast: public AbilityActive
{
    public:
        std::vector<std::string> labels;
        SkillRandomCast();
        ~SkillRandomCast();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
