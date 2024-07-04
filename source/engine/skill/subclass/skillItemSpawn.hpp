#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLITEMSPAWN_HPP
#define SKILLITEMSPAWN_HPP

class SkillItemSpawn: public AbilityActive
{
    public:
        std::string soundName;
        std::vector<std::string> items;

        SkillItemSpawn();
        ~SkillItemSpawn();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
