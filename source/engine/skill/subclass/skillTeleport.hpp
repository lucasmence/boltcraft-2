#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLTELEPORT_HPP
#define SKILLTELEPORT_HPP

class SkillTeleport: public AbilityActive
{
    public:
        SpecialEffect *specialEffect;
        std::string soundName;
        std::string specialEffectTexture;
        std::string missileSource;
        float distance;
        float scale;
        bool useSpecialEffect;
        bool random;
        bool forgetTarget;
        bool motionTrail;
        bool useAbilityOnCast;
        bool forceCast;
        bool autoForward;

        SkillTeleport();
        ~SkillTeleport();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
