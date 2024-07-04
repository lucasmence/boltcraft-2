#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../sfx/specialEffect.hpp"
#include "../../library/missileLib.hpp"
#include <iostream>

#pragma once

#pragma once 

#ifndef SKILLAOETARGET_HPP
#define SKILLAOETARGET_HPP

class SkillAoeTargetSession
{
    public:
        int group;
        std::vector<int> *collidedUnits;

        SkillAoeTargetSession();
        ~SkillAoeTargetSession();
};


class SkillAoeTarget: public AbilityActive
{
    public:
        sf::Vector2f position;
        float area;
        float castRange;
        float castScale;
        float effectDurationMax;
        int maxTargets;
        std::string specialEffectTexture;
        std::string soundName;
        std::string soundNameActive;
        std::list<SkillAoeTargetSession*> sessions;

        SkillAoeTarget();
        ~SkillAoeTarget();
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        bool getMissileData(std::string missileName);
        std::string getField(std::string fieldName);
        virtual bool updateAttributes(int chargeValue = -1);
};

#endif
