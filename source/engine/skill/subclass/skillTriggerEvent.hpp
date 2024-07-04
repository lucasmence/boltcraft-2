#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLTRIGGEREVENT_HPP
#define SKILLTRIGGEREVENT_HPP

class SkillTriggerEvent: public AbilityActive
{
    public:
        std::string soundName;
        std::string gameContext;

        SkillTriggerEvent();
        ~SkillTriggerEvent();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
