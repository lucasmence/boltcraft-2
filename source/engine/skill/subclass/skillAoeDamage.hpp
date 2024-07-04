#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once

#ifndef SKILLAOEDAMAGE_HPP
#define SKILLAOEDAMAGE_HPP

class SkillAoeDamageDelay
{
    public:
        SpecialEffect* specialEffect;
        float delay;
        float duration;
        float intervalDamage;
        float intervalSfx;
        bool active;
        sf::Vector2f position;

        SkillAoeDamageDelay();
        ~SkillAoeDamageDelay();

};

class SkillAoeDamage: public AbilityActive
{
    public:
        sf::Vector2f position;
        float area;
        float damage;
        float range;
        float criticalChance;
        float lifesteal;
        float scale;
        float delayMax;
        float delayRandom;
        float duration;
        float intervalDamage;
        float specialEffectContinuousLoop;
        float specialEffectContinuousDistance;
        float specialEffectContinuousDistanceMinimum;
        float rangeMinimum;
        float rangeRandomAngle;
        float specialEffectPosDuration;
        int damageType;
        bool useSpecialEffect;
        bool heal;
        bool markOnly;
        bool abilityAlly;
        bool buffTargetRules;
        bool continuous;
        bool specialEffectContinuousRandom;
        bool rangeRandom;
        bool useCollideModel;
        bool blockCooldownWhileActive;
        bool sfxBehind;
        bool maxRange;
        bool specialEffectAngle;
        bool singleTarget;
        bool movePosition;
        bool teleportUser;
        bool abilityCastDamageOnly;
        std::string specialEffectTexture;
        std::string specialEffectContinuousTexture;
        std::string specialEffectContinuousPosition;
        std::string specialEffectPosTexture;
        std::string soundName;
        std::string specialEffectTextureDelay;
        std::string soundNameDelay;
        std::string soundNameContinuous;
        std::list<SkillAoeDamageDelay*> delayList;
        std::list<std::string> abilitiesPosCast;
        sf::Color rgbaSpecialEffectDelay;
        sf::Color rgbaSpecialEffect;
        sf::Color delayCircleModelColor;
        sf::Vector2f delayCircleModelSize;
        sf::Color circleModelColor;
        sf::Vector2f circleModelSize;
        sf::Vector2f lastPosition;
        ParticlesAbility particlesContinuous;
        ParticlesAbility particlesCast;

        SkillAoeDamage();
        ~SkillAoeDamage();
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        bool activate(sf::Vector2f position, SkillAoeDamageDelay* session = nullptr);
        std::string getField(std::string fieldName);
        bool sessionUpdate(SkillAoeDamageDelay* session, float timer);
        bool triggerEffect(sf::Vector2f position, SpecialEffect* specialEffect);
};

#endif
