#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVESHRINE_HPP
#define PASSIVESHRINE_HPP


class PassiveShrine: public Passive
{
    public:
        float range;
        float timeCheckMax;
        float timeCheck;
        bool shrineTriggered;
        std::string animationTriggered;

        PassiveShrine();
        ~PassiveShrine();
   
        virtual std::string getField(std::string fieldName);
        virtual bool load(json& jsonFile); 
        virtual bool update(float timer);
        virtual bool abilityCast(sf::Vector2f position);
};

#endif

