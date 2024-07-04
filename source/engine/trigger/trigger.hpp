#include "../object/object.hpp"
#include "event.hpp"
#include "condition.hpp"
#include "action.hpp"
#include <vector>

#pragma once 

#ifndef TRIGGER_HPP
#define TRIGGER_HPP

class Manager;

class Trigger: public Object
{
    public:
        std::vector<Event*> events;
        std::vector<Condition*> conditions;
        std::vector<Action*> actions;
        Action *lastAction;
        Manager *manager;
        bool enabled;
        bool isRunning;
        bool forked;
        bool conditionSelected;
        bool retrigger;

        Trigger(Manager *manager);
        ~Trigger();
        bool update(float timer, EventTriggered eventTriggeredType = EventTriggered::etgNone, int originId = 0);
        bool executeActions(float timer);
        bool reset();
};

#endif



