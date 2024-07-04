#include "../abilityActive.hpp"
#include "../buff.hpp"
#include "../../movement/movement.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once

#pragma once 

#ifndef SKILLBEAM_HPP
#define SKILLBEAM_HPP

class SkillBeamSession
{
    public:
        std::vector<int> collidedUnits;
        float range;
        float angle;
        float delayTime;
        bool active;
        float particlesDelayFrequency;
        sf::Vector2f speed;
        sf::Vector2f rangePoint;
        sf::Vector2f initialPosition;
        SpecialEffect* sfx;

        SkillBeamSession();
        ~SkillBeamSession();
};

class SkillBeam: public AbilityActive
{
    public:
        std::list<SkillBeamSession*> beamList;
        float damage;
        float rangeMax;
        float criticalChance;
        float lifesteal;
        float scale;
        float delayTimeMax;
        float sfxDamageScale;
        float cameraShakeBeam;
        bool propCollide;
        bool angle;
        bool environmentDestroy;
        bool unitCollide;
        int damageType;
        sf::Vector2f delayModelSize;
        std::string specialEffectTexture;
        std::string soundName;
        std::string textureSfxLanding;
        std::string textureSfxDamage;
        sf::Color beamColor;
        sf::Color delayModelColor;
        float particlesDelayFrequency;
        ParticlesAbility particlesCast;
        ParticlesAbility particlesDelay;

        SkillBeam();
        ~SkillBeam();
        bool load(json& jsonFile);
        bool update(float timer);
        bool activate(SkillBeamSession* beam);
        bool dealDamage(SkillBeamSession* beam);
        float calculateRange(SkillBeamSession* beam);
        std::string getField(std::string fieldName);
};

#endif
