#include "../abilityActive.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once

#pragma once 

#ifndef SKILLBIDIRECIONAL_HPP
#define SKILLBIDIRECIONAL_HPP

class SkillBidirecional: public AbilityActive
{
    public:
        std::vector<std::string> abilitiesName;
        std::vector<Ability*> abilities;

        float delay;
        float delayMax;
        float range;
        int stage;

        SkillBidirecional();
        ~SkillBidirecional();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
