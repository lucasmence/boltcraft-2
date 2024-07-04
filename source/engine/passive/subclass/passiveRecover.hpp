#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVERECOVER_HPP
#define PASSIVERECOVER_HPP

class PassiveRecover: public Passive
{
    public:

        float intervalTimeMax;
        float intervalTime;
        float healthPerSecond;
        bool healthPercentage;

        PassiveRecover();
        ~PassiveRecover();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
};

#endif

