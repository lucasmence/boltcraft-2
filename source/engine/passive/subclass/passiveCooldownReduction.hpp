#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVECOOLDOWNREDUCTION_HPP
#define PASSIVECOOLDOWNREDUCTION_HPP

class PassiveCooldownReduction: public Passive
{
    public:
        std::vector<std::string> abilitiesData;

        bool abilitiesDataLogic;

        float cooldownReductionValue;
        float cooldownReductionAbilityMinimum;

        PassiveCooldownReduction();
        ~PassiveCooldownReduction();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        virtual bool checkAbilitiesData(std::string name);
};

#endif

