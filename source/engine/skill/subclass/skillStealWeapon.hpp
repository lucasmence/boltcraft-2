#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSTEALWEAPON_HPP
#define SKILLSTEALWEAPON_HPP

class SkillStealWeapon: public AbilityActive
{
    public:
        float range;
        std::string soundName;
        bool worthless;

        SkillStealWeapon();
        ~SkillStealWeapon();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
