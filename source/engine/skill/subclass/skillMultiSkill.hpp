#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>
#include <vector>

#pragma once 

#ifndef SKILLMULTISKILL_HPP
#define SKILLMULTISKILL_HPP

class SkillMultiSkill: public AbilityActive
{
    public:
        std::string iconDefault;
        std::string captionDefault;
        std::string descriptionDefault;
        bool isCombo;
        bool lockCasting;
        int stage;

        float cooldownCombo;
        float duration;
        float durationMax;

        SkillMultiSkill();
        ~SkillMultiSkill();
        bool load(json& jsonFile);
        bool update(float timer);
        bool stageUpdate(float timer);
        bool stageUpdateSkill();
        bool stageCast();
        bool reset();
        bool addStage(int value);
        std::string getField(std::string fieldName);

};

#endif

