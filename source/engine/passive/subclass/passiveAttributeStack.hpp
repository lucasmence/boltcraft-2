#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVEATTRIBUTESTACK_HPP
#define PASSIVEATTRIBUTESTACK_HPP

class PassiveAttributeStack : public Passive
{
    public:
        missiles::MissileData missileData;
        bool attributesLoaded;
        bool missileActive;

        PassiveAttributeStack();
        ~PassiveAttributeStack();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool trigger(UnitListenerEvent event, PassiveData data);
        virtual bool updateAttributes();
        virtual bool generateMissile();
};

#endif

