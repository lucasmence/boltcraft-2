#include "trigger.hpp"
#include "../manager.hpp"
#include <iostream>

Trigger::Trigger(Manager *manager)
{
    this->manager = manager;
    this->setName("trigger");

    this->events.clear();
    this->conditions.clear();
    this->actions.clear();
    this->reset();
}

bool Trigger::reset()
{
    this->lastAction = nullptr;
    this->isRunning = false;

    this->enabled = true;
    this->forked = false;
    this->conditionSelected = true;
    this->retrigger = false;

    for (auto& action : this->actions)
        action->timeElapsed = 0.f;

    return true;
}

Trigger::~Trigger()
{
    this->manager->log->append("Destroying Trigger...");
    this->enabled = false;

    for (auto &event : this->events)
        delete event;
    this->events.clear();

    for (auto &condition : this->conditions)
        delete condition;
    this->conditions.clear();

    for (auto &action : this->actions)
        delete action;
    this->actions.clear();
}

bool Trigger::update(float timer, EventTriggered eventTriggeredType, int originId)
{
    if (timer >= 0.f && this->enabled && !this->isRunning)
    {
        this->isRunning = true;
        if (this->lastAction == nullptr)
        {
            bool eventTriggered = false;
            bool conditionTriggered = true;
            Unit *eventUnit = nullptr;

            for (auto &event : this->events)
                if (event->check(timer, eventTriggeredType, originId) && !eventTriggered)
                {
                    eventUnit = event->unitTarget;
                    eventTriggered = true;
                    break;
                }

            if (eventTriggered)
            {
                int totalConditionAnd = 0;
                int totalConditionOr = 0;
                int approvedConditionAnd = 0;
                int approvedConditionOr = 0;
                for (auto &condition : this->conditions)
                {
                    condition->unit = eventUnit;
                    switch (condition->conditionGroup)
                    {
                        case ConditionGroup::cgAnd:
                        {
                            totalConditionAnd++;
                            break;
                        }
                        case ConditionGroup::cgOr:
                        {
                            totalConditionOr++;
                            break;
                        }
                    }
                    if (condition->check(timer))
                        switch (condition->conditionGroup)
                        {
                            case ConditionGroup::cgAnd:
                            {
                                approvedConditionAnd++;
                                break;
                            }
                            case ConditionGroup::cgOr:
                            {
                                approvedConditionOr++;
                                break;
                            }
                        }  
                }

                conditionTriggered = (totalConditionAnd == approvedConditionAnd) && (totalConditionOr == 0 || (totalConditionOr > 0 && approvedConditionOr > 0));

                if (conditionTriggered)
                {
                    this->conditionSelected = true;
                    this->enabled = (!this->executeActions(timer));
                }
                else if (this->forked && !conditionTriggered)
                {
                    this->conditionSelected = false;
                    this->enabled = (!this->executeActions(timer));
                }
                    
           }
        }
        else
        {
            this->enabled = (!this->executeActions(timer));
        }

        this->isRunning = false;
        if (this->retrigger)
            this->reset();
    }

    return true;
}

bool Trigger::executeActions(float timer)
{
    bool actionExecuted = true;

    for (auto &action : this->actions)
    {
        if ((actionExecuted) && (action->condition == this->conditionSelected) && (((this->lastAction != nullptr && this->lastAction == action) ||
                                                                                    (this->lastAction == nullptr))))
        {
            actionExecuted = action->execute(timer);
            
            if (!this->retrigger)
                this->retrigger = (action->actionType == ActionType::atTriggerReset);

            if (!actionExecuted)
            {
                this->lastAction = action;
                break;
            }
            else
                this->lastAction = nullptr;
        }

    }

    if (actionExecuted)
        this->lastAction = nullptr;

    return actionExecuted;
}
