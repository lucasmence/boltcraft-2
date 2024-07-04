#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLREST_HPP
#define SKILLREST_HPP

class SkillRest: public AbilityActive
{
    public:
        SpecialEffect *specialEffect;
        std::string soundName;
        std::string specialEffectTexture;
        float timerCount;
        float value;
        bool channelingAtCastingTime;

        SkillRest();
        ~SkillRest();
        bool load(json& jsonFile);
        bool update(float timer);
        bool cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        bool checkCombat();
        std::string getField(std::string fieldName);
};

#endif
