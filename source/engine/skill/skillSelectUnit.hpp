#include "ability.hpp"
#include "missile.hpp"
#include "../sfx/specialEffect.hpp"
#include "../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSELECTUNIT_HPP
#define SKILLSELECTUNIT_HPP

struct Data;

class SkillSelectUnit;

class SkillSelectUnitSession
{
    public:
        Missile *missile;
        SpecialEffect* specialEffect;
        SpecialEffect* specialEffectLightning;
        SpecialEffect* specialEffectCaster;
        Unit *target;
        SkillSelectUnit *parent;
        float duration;
        float durationInterval;
        float durationMax;
        float criticalChanceBonusValue;
        float maxShieldValue;
        float movementSpeedValue;
        float enchantInterval;
        float delay;
        float armorMagicalValue;
        float armorPhysicalValue;
        float energyCostReduction;
        float attributesScale;
        float specialEffectLoopCycle;
        float bleedingLoopCycle;
        float particlesFrequency;
        bool active;
        bool initialized;
        bool finished;
        bool motionTrail;
        bool reseted;
        bool updateAffectedList;
        std::string keyword;
        sf::Vector2f position;
        sf::Color color;
        std::list<std::string> abilitiesAffectedList;

        SkillSelectUnitSession(SkillSelectUnit *parent);
        ~SkillSelectUnitSession();
};

class SkillSelectUnit: public Ability
{
    public:
        std::vector<std::string> buffsBlock;
        std::list<SkillSelectUnitSession*> sessions;
        ParticlesAbility particlesCast;
        float distance;
        float distanceMinimum;
        float distanceUserEnd;
        float duration;
        float durationTime;
        float delay;
        float particlesFrequency;
        bool targetSelf;
        bool targetAlly;
        bool targetEnemy;
        bool eliteOnly;
        bool summonedOnly;
        bool segmentOnly;
        bool motionTrail;
        bool stackable;
        bool resetable;
        bool silentStack;
        bool stackableSfx;
        bool specialEffectTextureLoopRandom;
        bool polymorph;
        int stackLimit;
        std::string soundName;
        std::string soundNameDelay;
        std::string specialEffectTexture;     
        std::string specialEffectTextureLoop;
        std::string specialEffectTextureCast;
        std::string specialEffectTextureCaster;
        std::string specialEffectTextureLightning;
        std::string specialEffectTextureDelay;
        float specialEffectTextureCastDuration;
        float specialEffectTextureCastScale;
        float specialEffectTextureLoopCycle;
        float bleedingCycle;
        std::string keywordSession;
        std::string position;
        std::string positionDelay;
        std::string captionStatus;
        std::string descriptionStatus;

        SkillSelectUnit();
        ~SkillSelectUnit();
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        virtual std::string getField(std::string fieldName);
        virtual bool setField(std::string fieldName, Data data);
        virtual bool loadLanguage();

        virtual SkillSelectUnitSession* addSession(Unit *target,
                                                   bool defaultTargetRules = true,
                                                   Missile *missile = nullptr,
                                                   sf::Vector2f position = sf::Vector2f(-1.f, -1.f));
        virtual bool removeSession(SkillSelectUnitSession *session);
        virtual bool removeAllSessions();
        virtual bool deactivate(SkillSelectUnitSession* session);
        virtual bool initiate(SkillSelectUnitSession* session);
        virtual bool deactivateAllSessions();
        bool checkStackLimit(Unit* target);
        int getStacks(Unit* target);

};

#endif

