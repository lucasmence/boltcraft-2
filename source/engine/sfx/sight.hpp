#include <SFML/Graphics.hpp>
#include <vector>
#include <tuple>

#pragma once

#ifndef SIGHT_HPP
#define SIGHT_HPP

struct SightVertex
{
    float angle;
    sf::Vector2f position;
};

class Manager;

class Unit;
class Model;

class Sight
{
    public:
        int lineLimit;
        float timeElapsed;
        float timeInterval;
        float nearestProp;
        bool edgeCollision;
        sf::Color color;
        std::vector<SightVertex> polygonPoints;
        sf::ConvexShape* polygon;
        Sight();
        ~Sight();

        bool update(Manager* manager, sf::Vector2f position, float sightDistance, float time = 0.f);
        bool targetSighted(Unit* unit, sf::Vector2f position, bool hudOwner = false);
        bool modelSighted(Model* model, sf::Vector2f position, bool hudOwner = false);
        bool entitySighted(sf::FloatRect bounds, sf::Vector2f position);
        bool entityRadiusSighted(sf::FloatRect bounds, sf::Vector2f position);
        
};

#endif


