#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVECHESTKEYHPP
#define PASSIVECHESTKEYHPP

class PassiveChestKey : public Passive
{
    public:
        std::string key;
        bool silent;

        PassiveChestKey();
        ~PassiveChestKey();

        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile);
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
};

#endif

