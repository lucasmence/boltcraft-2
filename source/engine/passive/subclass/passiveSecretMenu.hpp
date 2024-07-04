#include "../passive.hpp"
#include <iostream>
#include <boost/lexical_cast.hpp>

#pragma once 

#ifndef PASSIVESECRETMENU_HPP
#define PASSIVESECRETMENU_HPP

class PassiveSecretMenu: public Passive
{
    public:
        bool effectTriggered = false;

        PassiveSecretMenu();
        ~PassiveSecretMenu();
   
        virtual bool update(float timer);
        virtual bool load(json& jsonFile);
};

#endif

