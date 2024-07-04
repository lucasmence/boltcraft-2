#include "../object/object.hpp"
#include "../model/model.hpp"

#pragma once 

#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

class Environment: public Object
{
    public:
        bool alive;
        bool destroyable;
        bool movable;
        bool destroyed;
        bool hitParticlesGenerated;
        bool itemGenerated;
        sf::Vector2f originalOrigin;
        float hitCooldown;
        float hitVibrationDuration;
        std::string propGeneration;
        Model *model;
        sf::CircleShape* shadow;
        sf::Text* sign;
        std::string animationDefault;

        Environment(std::string texturename, sf::Vector2f position, Manager *manager);
        ~Environment();
        
        bool update(float timer);
        bool checkDestroyOrHit();
        bool checkMove();
        bool generateItemDrops();
        bool generateItemDropsHit();

};

#endif

