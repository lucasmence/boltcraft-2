#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSIMULCAST_HPP
#define SKILLSIMULCAST_HPP

class SkillSimulcast : public AbilityActive
{
    public:
        std::string soundName;
        float rangeAngle;
        int times;

        SkillSimulcast();
        ~SkillSimulcast();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
