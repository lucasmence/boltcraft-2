#include "../model/model.hpp"

#pragma once 

#ifndef TERRAIN_HPP
#define TERRAIN_HPP

class Terrain
{

    public:
        Model *model;
        bool allowTeleport;
        bool defaultTerrain;
        bool destroyable;
        bool destroyed;
        long int id;
        long int autoPriority;
        std::string currentAnimation;

        Terrain(std::string texturename, sf::Vector2f position, Manager *manager, bool defaultTerrain = false);
        ~Terrain();

        bool update(float timer);
        bool checkDestroy();

};

#endif

