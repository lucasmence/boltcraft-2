#include <string>
#include <vector>

#pragma once 

#ifndef CONDITION_HPP
#define CONDITION_HPP

enum class ConditionType {ctNone, 
                          ctGameEventCheck, 
                          ctUnitCheckTarget, 
                          ctUnitCheckStats,
                          ctDialogBoxOption,
                          ctGetGameContext,
                          ctUnitCheckTargetAbilityHotkey,
                          ctUnitCheckUsedItem,
                          ctPlayerControlType,
                          ctGetGlobalVariable,
                          ctUnitCheckAlive,
                          ctRegionCheckItem,
                          ctRegionCheckUnit,
                          ctUnitPlayerCheckItem,
                          ctMapCheckVisited,
                          ctUnitCheckType,
                          ctUnitCheckPickedItem,
                          ctUnitCheckCastedAbility};

enum class ConditionGroup {cgAnd, cgOr};

class Manager;

class Unit;

class Condition
{
    public:
        bool enabled;
        std::vector<std::string> strings;
        std::vector<int> integers;
        std::vector<float> floats;
        std::vector<bool> booleans;
        ConditionType conditionType;
        ConditionGroup conditionGroup;
        Manager *manager;
        Unit *unit;
        float floatValue;
        int integerValue;
        std::string unitName;
        std::string text;

        Condition(Manager *manager, std::string conditionType, ConditionGroup conditionGroup = ConditionGroup::cgAnd);
        ~Condition();
        bool check(float timer);
};

#endif
