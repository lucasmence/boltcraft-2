#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLADAPTIVECAST_HPP
#define SKILLADAPTIVECAST_HPP

class SkillAdaptiveCast: public AbilityActive
{
    public:
        float range;
        float radius;
        bool weaponColorTrigger;
        float cooldownCheckMax;
        float cooldownCheck;
        float health;
        std::vector<Ability*> abilitiesPreview;
        std::vector<std::string> abilitiesPreviewName;

        SkillAdaptiveCast();
        ~SkillAdaptiveCast();
        bool load(json& jsonFile);
        bool update(float timer);
        bool checkRange(sf::Vector2f position);
        bool checkHealth();
        virtual bool updateAbilities();
        virtual bool cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        Ability* getAbility(std::vector<Ability*> list);
        std::string getField(std::string fieldName);

};

#endif
