#include "ability.hpp"
#include "buff.hpp"

#pragma once 

#ifndef ABILITYACTIVE_HPP
#define ABILITYACTIVE_HPP

class AbilityActive: public Ability
{
    public:
        Object *objectChild;
        sf::Vector2f objectChildLastPosition;
        bool objectChildCollided;
        bool firstCast;
        std::vector<Buff*> buffs;
        std::vector<std::string> buffsName;
        std::vector<Ability*> abilities;
        std::vector<std::string> abilitiesName;
        std::string abilityPreviewName;
        Ability* abilityPreview;

        virtual std::string getField(std::string fieldName);
        virtual bool setAttributeUpdate(bool value);
        virtual bool update(float timer);
        virtual bool updateAbilities();
        virtual bool load(json& jsonFile);
        virtual bool setAttributeUpdateLock(bool value);
        virtual bool updateAttributes(int chargeValue = -1);
        virtual bool subAbilitiesAvailable();
        virtual bool cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        AbilityActive();
        ~AbilityActive();


};

#endif

