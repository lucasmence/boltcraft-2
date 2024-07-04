#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../library/missileLib.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLLINEAR_HPP
#define SKILLLINEAR_HPP

class SkillLinear: public AbilityActive
{
    public:
        Missile *missile;

        bool childrenActivation;
        bool triggerAbilityOnCast;
        std::string soundName;

        std::vector<std::string> buffActivateExceptList;
        std::vector<std::string> abilityTriggerKill;

        SkillLinear();
        ~SkillLinear();
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        virtual bool updateAttributes(int chargeValue = -1);
        virtual bool setAttributeUpdateLock(bool value);
        virtual std::string getField(std::string fieldName);

        bool updateBuffsExceptionGroup();
};

#endif
