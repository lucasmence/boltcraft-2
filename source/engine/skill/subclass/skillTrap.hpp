#include "../abilityActive.hpp"
#include "../missile.hpp"
#include "../buff.hpp"
#include "../../library/missileLib.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLTRAP_HPP
#define SKILLTRAP_HPP

class SkillTrapSession
{
    public:
        float time;
        sf::Vector2f position;

        SkillTrapSession(sf::Vector2f position);
        ~SkillTrapSession();
};

class SkillTrap: public AbilityActive
{
    public:
        Missile *trap;
        float duration;
        float delay;
        std::string soundName;
        std::string specialEffectTexture;
        std::string specialEffectSoundName;
        std::string debuffName;

        std::list<SkillTrapSession*> trapList;

        SkillTrap();
        ~SkillTrap();
        bool load(json& jsonFile);
        bool update(float timer);
        bool spawnTrap(sf::Vector2f position);
        std::string getField(std::string fieldName);
        virtual bool updateAttributes(int chargeValue = -1);
        virtual bool setAttributeUpdateLock(bool value);
};

#endif
