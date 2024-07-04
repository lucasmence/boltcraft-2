#include "../object/object.hpp"
#include <list>

#pragma once

#ifndef PORTAL_HPP
#define PORTAL_HPP

enum class PortalType {ptLevel, ptSpawner, ptTeleporter, ptGenerator, ptWall, ptRegion, ptSlider, ptCrusher, ptNone, ptConnector, ptTrap, ptExit, ptGuardian, ptWaygate, ptWaygatePoint, ptRail};

class Manager;

class Unit;

struct UnitData
{
    Unit* unit;
    float duration;
};

class Portal: public Object
{
    public:
        PortalType type;
        int group;
        int index;
        int direction;
        int targetIndex;
        int owner;
        sf::IntRect region;
        sf::FloatRect regionFloat;
        std::string mapName;
        sf::Vector2f target;
        bool enabled;
        bool active;
        bool defaultPortal;
        std::string unitName;
        std::string spell;
        float cooldownParticlesMax;
        float cooldownMax;
        float cooldownParticles;
        float cooldown;
        sf::Vector2f speed;
        float damageValue;
        bool walkable;
        bool generated;
        std::list<UnitData> unitDataList;

        Portal(sf::IntRect region);
        ~Portal();
        bool update(Manager *manager, float timer);
        bool updateUnitData(Unit* target);
};

#endif

