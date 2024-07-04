#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSACRIFICE_HPP
#define SKILLSACRIFICE_HPP

struct SacrificeTriggerValue
{
    std::string field;
    std::string data;
    float value;
};

struct UnitMap
{
    std::string unit;
    float energyRestore;
};


class SkillSacrifice: public AbilityActive
{
    public:
        std::vector<SacrificeTriggerValue> triggerValueList;
        std::vector<UnitMap> unitMap;
        SpecialEffect *specialEffect;
        std::string soundName;
        std::string specialEffectTexture;
        std::string missileSource;
        float distance;
        bool useSpecialEffect;
        bool random;

        SkillSacrifice();
        ~SkillSacrifice();
        bool load(json& jsonFile);
        bool update(float timer);
        bool loadTriggerValue(json& jsonFile);
        std::string getField(std::string fieldName);
};

#endif
