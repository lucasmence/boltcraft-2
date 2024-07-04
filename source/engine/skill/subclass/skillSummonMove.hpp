#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSUMMONMOVE_HPP
#define SKILLSUMMONMOVE_HPP

class SkillSummonMove: public AbilityActive
{
    public:
        std::string unitName;
        std::string specialEffectTexture;

        SkillSummonMove();
        ~SkillSummonMove();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
