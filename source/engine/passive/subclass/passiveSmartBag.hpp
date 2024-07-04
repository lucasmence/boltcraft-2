#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVESMARTBAG_HPP
#define PASSIVESMARTBAG_HPP

class PassiveSmartBag: public Passive
{
    public:

        float energyMinimum;
        float healthMinimum;

        PassiveSmartBag();
        ~PassiveSmartBag();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
};

#endif

