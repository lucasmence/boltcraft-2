#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once

#pragma once 

#ifndef SKILLCIRCULAR_HPP
#define SKILLCIRCULAR_HPP

class SkillCircular: public AbilityActive
{
    public:
        float radius;
        float radiusSpeed;
        float radiusMax;
        float duration;
        float durationMax;
        int missilesCount;
        std::string animationFirstTime;
        std::string soundName;

        SkillCircular();
        ~SkillCircular();
        bool load(json& jsonFile);
        bool update(float timer);
        bool checkMissiles();
        bool reset();
        std::string getField(std::string fieldName);
        bool childObjectDestroyed(Object* object);
        bool triggerListener(Object* target);
        virtual bool updateAttributes(int chargeValue = -1);
        bool removeMissiles();
};

#endif

