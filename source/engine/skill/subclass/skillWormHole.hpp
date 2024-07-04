#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLWORMHOLE_HPP
#define SKILLWORMHOLE_HPP

class SkillWormHole: public AbilityActive
{
    public:
        SpecialEffect *specialEffect;
        SpecialEffect *beam;
        SpecialEffect *owner;
        std::string soundName;
        std::string specialEffectTexture;
        std::string specialEffectBeam;
        std::string specialEffectOwnerAnimation;
        std::string abilityDash;
        float distance;
        float scale;
        float duration;
        float durationMax;
        bool sfxActive;

        SkillWormHole();
        ~SkillWormHole();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
