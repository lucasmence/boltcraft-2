#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "../text/floatingText.hpp"

#pragma once

#ifndef SFXLIB_HPP
#define SFXLIB_HPP

class Manager;
class SpecialEffect;
class Unit;

namespace sfxlib
{
    SpecialEffect* add(Manager *manager, 
                       std::string texture, 
                       std::string sound, 
                       sf::Vector2f position, 
                       std::string animation = "", 
                       float angle = 0.f, 
                       float scaleValue = 1.f, 
                       float duration = 0.f, 
                       bool behind = false,
                       bool fade = false,
                       Unit* target = nullptr,
                       bool limitedTime = true,
                       bool useModel = true,
                       bool center = false,
                       std::string positionBody = "",
                       bool deathAllowed = false);

    bool addPowerUp(Manager* manager,
                    std::string texture,
                    std::string sound,
                    sf::Vector2f position,
                    std::string animation,
                    float angle,
                    float scaleValue,
                    float duration,
                    bool behind,
                    bool fade,
                    std::string text,
                    FloatingTextType floatingTextType,
                    int id,
                    float originalValue);
}

#endif

