#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVEABILITYCAST_HPP
#define PASSIVEABILITYCAST_HPP

struct AbilityTriggerValue
{
    std::string field;
    float value;
};


class PassiveAbilityCast: public Passive
{
    public:
        float autoCastLoop;
        float autoCastLoopCurrent;
        float rangeMinimum;
        float rangeProp;
        bool targetSelf;
        bool targetEnemy;
        bool targetAlly;
        bool targetPoint;
        std::vector<AbilityTriggerValue> triggerValueList;

        PassiveAbilityCast();
        ~PassiveAbilityCast();

        virtual bool checkTarget();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool loadTriggerValue(json& jsonFile);
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        virtual bool abilityCast();
};

#endif

