#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLMETAMORPHOSIS_HPP
#define SKILLMETAMORPHOSIS_HPP

class SkillMetamorphosis: public AbilityActive
{
    public:

        float duration;
        float durationMax;
        std::string targetName;
        std::string texture;
        std::string soundName;
        std::string abilityDefault;
        std::string passiveDefault;
        Unit* target;
        bool statsPercentage;
        bool statsReturn;
        bool copyHealth;
        bool copyEnergy;    

        SkillMetamorphosis();
        ~SkillMetamorphosis();

        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
};

#endif
