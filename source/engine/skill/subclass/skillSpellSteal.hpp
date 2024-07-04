#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLSPELLSTEAL_HPP
#define SKILLSPELLSTEAL_HPP

class SkillSpellSteal: public AbilityActive
{
    public:
        Ability* ability;
        float duration;
        float durationMax;
        float range;
        float originalScale;
        float delay;
        float minimumEnergy;
        float eliteScaleReduction;
        int limitCast;
        int castTimes;
        std::string soundName;
        std::string iconActive;
        std::string targetName;
        bool targetProjectile;
        bool stealWeaponAbility;
        bool copyTooltip;

        SkillSpellSteal();
        ~SkillSpellSteal();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
        Unit* getUnit(sf::Vector2f position);
        bool addAbility(Unit* unit);
        bool removeAbility();
        bool cancelCast();
        bool updateMissileAttributeList(missiles::MissileData& missileData, float originalScaleValue, Unit* unit);
};

#endif
