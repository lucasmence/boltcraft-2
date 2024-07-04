#include "../abilityActive.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLLOADABILITY_HPP
#define SKILLLOADABILITY_HPP

class SkillLoadAbility: public AbilityActive
{
    public:
        float duration;
        float durationMax;
        float loadValue;
        float resetAttributeTime;
        float resetAttributeTimeMax;
        float abilityCastLoop;
        float abilityCastLoopTimer;
        float rangeAngle;
        float rangeAngleLoop;
        float rangeAngleCurrent;
        float rangeAngleCenter;
        float rangeAngleDistance;
        float regionAngle;
        float angleSpeed;
        float currentAngle;
       
        bool loading;
        bool silence;
        bool keyPressing;
        bool stopMovementFinal;
        bool autoAngle;
        bool disableCancelling;
        bool directionLocked;
        bool angleLocked;

        int stage;

        bool stopMovementDefault;
        float castingTimeDefault;
        std::string soundNameDefault;
        std::string animationDefault;

        std::string soundName;
        std::string attributeLoad;

        sf::Vector2f originalPosition;

        SkillLoadAbility();
        ~SkillLoadAbility();

        bool load(json& jsonFile);
        bool update(float timer);
        bool initialCast();
        bool finalCast(float timer);
        bool reset();
        bool updateLoadCharge(float timer);
        bool triggerAbility();
        sf::Vector2f getPosition(bool updateAngle = false, bool firstCast = false);
        sf::Vector2f getPositionMath(bool updateAngle = false, bool firstCast = false);

        std::string getField(std::string fieldName);
};

#endif

