#include "../object/object.hpp"

#pragma once 

#ifndef FLOATINGTEXT_HPP
#define FLOATINGTEXT_HPP

enum class FloatingTextType {fttDamagePhysical,
                             fttDamageMagical,
                             fttDamagePure,
                             fttHeal,
                             fttShield,
                             fttNeutral,
                             fttExp,
                             fttPowerUp,
                             fttEnergy,
                             fttGold,
                             fttDialog};

class Manager;

class FloatingText: public Object
{
    public:
        Manager *manager;
        sf::Text *text;
        sf::RectangleShape* tooltip;
        FloatingTextType type;
        sf::Vector2f originalPosition;
        bool removable;
        bool critical;
        bool shield;
        float timespan;
        float originalValue;
        float speed;
        float speedFade;
        sf::Vector2f speedBounce;
        int ownerId;

        FloatingText(std::string caption,
                     sf::Vector2f position,
                     FloatingTextType type,
                     int ownerId,
                     float originalValue,
                     Manager *manager,
                     bool critical = false,
                     bool shield = false,
                     bool useTooltip = false,
                     bool bounce = false);
        ~FloatingText();
        bool update(float timer);
        bool updateValue(float value, bool critical = false);
        bool reset();

};

#endif

