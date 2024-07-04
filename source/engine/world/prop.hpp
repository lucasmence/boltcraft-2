#include "../object/object.hpp"
#include "../model/model.hpp"
#pragma once 

#ifndef PROP_HPP
#define PROP_HPP

struct EdgeProp
{
    sf::Vector2f positionBegin;
    sf::Vector2f positionEnd;
};


class Prop: public Object
{
    public:
        Model *model;
        bool deathAllowed;
        bool destructible;
        bool active;
        std::vector<EdgeProp> edges;
        sf::FloatRect edgeCollision;

        Prop(std::string texturename, sf::Vector2f position, Manager *manager, int variationValue = -1);
        ~Prop();

        bool update(float timer);
        bool generateMapEdges();

};

#endif

