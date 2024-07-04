#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../library/missileLib.hpp"
#include "../../sfx/specialEffect.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLCONEDAMAGE_HPP
#define SKILLCONEDAMAGE_HPP

class SkillConeDamageSession
{
    public:
        int group;
        std::vector<int> collidedUnits;

        SkillConeDamageSession();
        ~SkillConeDamageSession();
};

class SkillConeDamage: public AbilityActive
{
    public:
        std::list<SkillConeDamageSession*> sessions;
        int missiles;
        float angle;
        float depth;
        float range;
        float angleInitial;
        bool damageOnce;
        bool casterAngle;
        std::string soundName;
        std::string texture;

        std::vector<std::string> buffExceptList;

        SkillConeDamage();
        ~SkillConeDamage();
        bool load(json& jsonFile);
        bool update(float timer);
        std::string getField(std::string fieldName);
        virtual bool updateAttributes(int chargeValue = -1);
};

#endif

