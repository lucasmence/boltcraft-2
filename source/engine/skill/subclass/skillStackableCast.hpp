#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSTACKABLECAST_HPP
#define SKILLSTACKABLECAST_HPP

class SkillStackableCast: public AbilityActive
{
    public:

        std::string buffName;
        std::vector<int> stacks;

        SkillStackableCast();
        ~SkillStackableCast();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
