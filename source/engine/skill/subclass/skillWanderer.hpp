#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLWANDERER_HPP
#define SKILLWANDERER_HPP

class SkillWanderer: public AbilityActive
{
    public:
        float chance;
        float distanceMax;
        float speedFactor;
        bool leashed;
        bool unstoppable;
        bool ignoresOriginalPosition;
        sf::Vector2f originalPosition;

        SkillWanderer();
        ~SkillWanderer();
        bool load(json& jsonFile);
        bool update(float timer);
};

#endif
