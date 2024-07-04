#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLLOCKPICKING_HPP
#define SKILLLOCKPICKING_HPP

struct ChestType
{
    std::string name;
    float energyCost;
};

class SkillLockpicking: public AbilityActive
{
    public:
        std::string soundName;
        std::vector<ChestType> chests;

        SkillLockpicking();
        ~SkillLockpicking();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
