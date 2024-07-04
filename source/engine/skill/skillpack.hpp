#include <SFML/Graphics.hpp>
#include <string>
#include "../library/json.hpp"

#pragma once 

#ifndef SKILLPACK_HPP
#define SKILLPACK_HPP

class Ability;
class Manager;

namespace SkillPack
{
    Ability* load(std::string abilityname, Manager* manager = nullptr);
    Ability* load(json& jsonFile, Manager* manager = nullptr);
    Ability* getAbility(std::string type);
}

#endif
