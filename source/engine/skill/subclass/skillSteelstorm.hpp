#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../library/missileLib.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSTEELSTORM_HPP
#define SKILLSTEELSTORM_HPP

class SkillSteelstorm: public AbilityActive
{
    public:
        std::vector<std::string> icons;
        std::vector<std::string> captions;
        std::vector<std::string> descriptions;
        float damageFirstTime;
        float damageSecondTime;
        float radius;
        float duration;
        float durationMax;
        float movementSpeedCircular;
        float lifesteal;
        float cooldownFirstTimeMax;
        float cooldownSecondTimeMax;
        float castingFirstTimeMax;
        float castingSecondTimeMax;
        float energyCostFirstTime;
        float energyCostSecondTime;
        float shotIntervalTimeMax;
        float shotIntervalTime;
        bool triggeredFirst;
        bool triggeredSecond;
        bool singleShotActivated;
        int missilesCount;
        std::string missileTexture;
        std::string animationFirstTime;
        std::string animationSecondTime;
        std::string soundName;
        std::string soundNameFirstTime;
        std::string soundNameSecondTime;

        SkillSteelstorm();
        ~SkillSteelstorm();
        bool load(json& jsonFile);
        bool update(float timer);
        bool updateSkillStage();
        bool initialCast();
        bool finalCast();
        bool reset(bool partial = false);
        bool checkMissiles();
        std::string getField(std::string fieldName);
        bool triggerListener(Object* target);
        bool removeMissiles(bool circularOnly = false);
};

#endif

