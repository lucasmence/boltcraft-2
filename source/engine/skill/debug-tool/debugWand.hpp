#include "../skillSelectUnit.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef DEBUGWAND_HPP
#define DEBUGWAND_HPP

class SkillDebugWand: public SkillSelectUnit
{
    public:
        Unit *target;
        SkillDebugWand();
        ~SkillDebugWand();

        bool load(json& jsonFile);
        bool update(float timer);
};

#endif



