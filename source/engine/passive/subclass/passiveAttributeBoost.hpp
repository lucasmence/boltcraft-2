#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVEATTRIBUTEBOOSTHPP
#define PASSIVEATTRIBUTEBOOSTHPP

class PassiveAttributeBoost: public Passive
{
    public:
        Stats::Stats* stats;
        bool attributesLoaded;
        bool restore;

        PassiveAttributeBoost();
        ~PassiveAttributeBoost();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        bool loadStats(json& jsonFile);
        bool loadAttributes(json& jsonFile);
        bool activateBoost();
        bool deactivateBoost();
        bool updateAttributes();
};

#endif

