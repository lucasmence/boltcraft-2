#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSUBSTITUTION_HPP
#define SKILLSUBSTITUTION_HPP

class SkillSubstitution: public AbilityActive
{
    public:
        std::string soundName;
        std::string specialEffectTexture;
        float range;
        float cameraShakeTrigger;

        SkillSubstitution();
        ~SkillSubstitution();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
