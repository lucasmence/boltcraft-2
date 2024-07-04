#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSKYFALL_HPP
#define SKILLSKYFALL_HPP

class SkillSkyfall: public AbilityActive
{
    public:
        std::vector<std::string> abilitiesName;
        std::vector<Ability*> abilities;

        std::string soundNameBegin;
        std::string soundNameEnd;

        std::string specialEffectTextureBegin;
        std::string specialEffectTextureAirTime;
        std::string specialEffectTextureEnd;
        float distance;
        float scale;
        float delay;
        float airTime;
        int stage;

        SkillSkyfall();
        ~SkillSkyfall();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
