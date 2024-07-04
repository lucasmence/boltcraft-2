#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once

#ifndef SKILLCHARGED_HPP
#define SKILLCHARGED_HPP

class SkillCharged: public AbilityActive
{
    public:
        std::string iconDefault;
        std::string captionDefault;
        std::string descriptionDefault;
        Ability *ability;
        int totalCharges;
        int currentCharges;
        int initialCharges;
        std::string abilityName;
        bool isWorking;
        bool updateDescription;

        float expirationTime;
        float expirationTimeMax;
        float cooldownPerChargeMax;
        float cooldownPerCharge;

        SkillCharged();
        ~SkillCharged();
        bool load(json& jsonFile);
        bool update(float timer);
        bool childrenCall(const long int id);
        bool reset();
        std::string getField(std::string fieldName);
        bool updateChargedAbility();
};

#endif
