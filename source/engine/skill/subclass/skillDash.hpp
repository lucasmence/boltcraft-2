#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLDASH_HPP
#define SKILLDASH_HPP

class SkillDash: public AbilityActive
{
    public:
        Movement *movement;
        SpecialEffect *specialEffect;
        std::string soundName;
        std::string specialEffectTexture;
        std::string specialEffectEndTexture;
        std::string specialEffectPosition;
        std::vector<int> collidedUnits;
        float damage;
        float lifesteal;
        float criticalChance;
        float distance;
        float distanceMax;
        float speed;
        float targetDistance;
        float particleRange = 0.f;
        float particleFrequency = 0.f;
        float timeLimit = 0.f;
        float timeLimitMax = 10.f;
        bool sfxBehind;
        bool allowCollide;
        bool collided;
        bool useSpecialEffect;
        bool collisionFirstTime;
        bool wallCollide;
        bool motionTrail;
        bool useMotionTrail;
        bool autoForward;
        bool useAbilityOnCast;
        bool onlyBuffsOnCast;
        bool targetProp;
        bool targetUnit;
        bool targetPoint;
        bool useTarget;
        bool autoReturn;
        bool returning;
        bool backward;
        bool specialEffectMotionTrail;
        bool surpriseCritical;
        bool castAbilityWall;
        bool forceCast;
        bool cursorDirection;
        bool wallDetectionEnd;
        int damageType;

        Unit* unitTarget;

        SkillDash();
        ~SkillDash();
        bool load(json& jsonFile);
        bool update(float timer);
        bool behaviorParticles();
        bool castSfxParticles(std::string texture);
        std::string getField(std::string fieldName);
};

#endif

