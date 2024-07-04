#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../sfx/specialEffect.hpp"
#include "../../library/missileLib.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLMAGICWALL_HPP
#define SKILLMAGICWALL_HPP

class SkillMagicWall: public AbilityActive
{
    public:
        bool childrenActivation;
        int walls;

        std::string soundName;

        SkillMagicWall();
        ~SkillMagicWall();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
