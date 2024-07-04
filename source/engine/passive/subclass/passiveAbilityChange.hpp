#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVEABILITYCHANGEHPP
#define PASSIVEABILITYCHANGEHPP

class PassiveAbilityChange: public Passive
{
    public:
        std::string abilityName;
        int hotkey;
        bool abilityLoaded;
        bool weapon;

        PassiveAbilityChange();
        ~PassiveAbilityChange();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        bool activateAbility();
};

#endif

