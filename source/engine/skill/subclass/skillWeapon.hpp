#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLWEAPON_HPP
#define SKILLWEAPON_HPP

class SkillWeapon: public AbilityActive
{
    public:
        std::vector<Buff*> buffsClash;
        std::vector<std::string> buffsNameClash;
        std::vector<int> unitGroup;
        std::string soundName;
        std::string sfxClash;
        float durationMax;
        float duration;
        float damage;
        float criticalChance;
        float lifesteal;
        int damageType;
        bool triggerAbilityOnCast;
        bool collideAll;
        bool animationCast;
        bool clash;
        bool clashed;
        ParticlesAbility particlesCast;
        std::string soundNameClash;

        SkillWeapon();
        ~SkillWeapon();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
        bool dealDamage(float timer);
        bool checkTargetClashes(Model* weapon, Unit* target);
        bool generateClash(Model* weapon, Unit* target);
        bool updateBuffsClash();
};

#endif
