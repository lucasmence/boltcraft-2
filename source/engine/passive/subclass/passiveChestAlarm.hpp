#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVECHESTALARMHPP
#define PASSIVECHESTALARMHPP

class PassiveChestAlarm : public Passive
{
    public:
        float range;

        PassiveChestAlarm();
        ~PassiveChestAlarm();

        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
};

#endif

