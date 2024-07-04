#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLAMBUSH_HPP
#define SKILLAMBUSH_HPP

class SkillAmbush: public AbilityActive
{
    public:
        std::string soundName;
        std::string specialEffectTexture;
        std::string buffName;
        float range;

        SkillAmbush();
        ~SkillAmbush();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
