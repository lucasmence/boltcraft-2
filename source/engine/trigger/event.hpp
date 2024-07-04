#include <string>

#pragma once 

#ifndef EVENT_HPP
#define EVENT_HPP

enum class EventType {etNone, 
                      etUnitKill, 
                      etRegionBetweenUnits, 
                      etInitialization, 
                      etDialogBoxClose,
                      etUnitCastAbility,
                      etDistanceBetweenUnits,
                      etUnitUseItem,
                      etCallEvent,
                      etRegionEntered,
                      etItemDropped,
                      etItemPicked };

enum class EventTriggered {etgNone, 
                           etgDialogBoxClose,
                           etgUnitCastAbility,
                           etgUnitUseItem,
                           etgItemDropped,
                           etgItemPicked };

class Manager;

class Unit;

class Event
{
    public:
        bool enabled;
        EventType eventType;
        Manager *manager;
        Unit *unit;
        Unit *unitTarget;
        int integerValue;
        float floatValue;
        std::string unitName;
        std::string text;

        Event(Manager *manager, std::string eventType);
        ~Event();
        bool check(float timer, EventTriggered eventTriggered = EventTriggered::etgNone, int originId = -1);
        bool updateUnit();
        Unit* checkUnit(Unit *unit);
};

#endif
