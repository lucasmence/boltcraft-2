#include <SFML/Graphics.hpp>
#include <string>
#include "passivepath.hpp"
#include "../library/json.hpp"

#pragma once 

#ifndef PASSIVEPACK_HPP
#define PASSIVEPACK_HPP

class Passive;
class Manager;

namespace PassivePack
{
    Passive* load(std::string passivename, Manager* manager = nullptr);
    Passive* load(json& jsonFile, Manager* manager = nullptr);
    Passive* getPassive(std::string type); 
}

#endif
