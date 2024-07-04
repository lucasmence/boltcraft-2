#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLMULTICAST_HPP
#define SKILLMULTICAST_HPP

class SkillMulticast: public AbilityActive
{
    public:
        std::string soundName;

        SkillMulticast();
        ~SkillMulticast();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
