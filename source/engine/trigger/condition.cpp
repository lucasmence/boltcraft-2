#include "condition.hpp"
#include "../manager.hpp"
#include "../library/triggerLib.hpp"

Condition::Condition(Manager *manager, std::string conditionType, ConditionGroup conditionGroup)
{
    this->manager = manager;
    this->strings.clear();
    this->integers.clear();
    this->floats.clear();
    this->booleans.clear();
    this->floatValue = 0.f;
    this->unitName = "";
    this->text = "";
    this->unit = nullptr;
    this->conditionGroup = conditionGroup;

    if (conditionType == "game-event-check")
        this->conditionType = ConditionType::ctGameEventCheck;
    else if (conditionType == "unit-check-target")
        this->conditionType = ConditionType::ctUnitCheckTarget;
    else if (conditionType == "unit-check-stats")
        this->conditionType = ConditionType::ctUnitCheckStats;
    else if (conditionType == "dialog-box-option")
        this->conditionType = ConditionType::ctDialogBoxOption;
    else if (conditionType == "get-game-context")
        this->conditionType = ConditionType::ctGetGameContext;
    else if (conditionType == "unit-check-target-ability-hotkey")
        this->conditionType = ConditionType::ctUnitCheckTargetAbilityHotkey;
    else if (conditionType == "unit-check-used-item")
        this->conditionType = ConditionType::ctUnitCheckUsedItem;
    else if (conditionType == "player-control-type")
        this->conditionType = ConditionType::ctPlayerControlType;
    else if (conditionType == "get-global-variable")
        this->conditionType = ConditionType::ctGetGlobalVariable;
    else if (conditionType == "unit-check-alive")
        this->conditionType = ConditionType::ctUnitCheckAlive;
    else if (conditionType == "region-check-item")
        this->conditionType = ConditionType::ctRegionCheckItem;
    else if (conditionType == "region-check-unit")
        this->conditionType = ConditionType::ctRegionCheckUnit;
    else if (conditionType == "unit-player-check-item")
        this->conditionType = ConditionType::ctUnitPlayerCheckItem;
    else if (conditionType == "map-check-visited")
        this->conditionType = ConditionType::ctMapCheckVisited;
    else if (conditionType == "unit-check-type")
        this->conditionType = ConditionType::ctUnitCheckType;
    else if (conditionType == "unit-check-picked-item")
        this->conditionType = ConditionType::ctUnitCheckPickedItem;
    else if (conditionType == "unit-check-casted-ability")
        this->conditionType = ConditionType::ctUnitCheckCastedAbility;
    else
        this->conditionType = ConditionType::ctNone;

    this->enabled = false;
}

Condition::~Condition()
{
    this->strings.clear();
    this->integers.clear();
    this->floats.clear();
    this->booleans.clear();
}

bool Condition::check(float timer)
{
    bool value = false;

    if (timer >= 0.f && this->enabled)
    {
        try
        {
            switch (this->conditionType)
            {
                case ConditionType::ctGameEventCheck:
                {
                    value = (this->integerValue == static_cast<int>(this->manager->currentGameEvent));
                    break;
                }

                case ConditionType::ctUnitCheckTarget:
                {
                    std::string name = this->unitName;

                    if (this->strings.size() > 0)
                        name = this->strings.at(0);

                    if (this->unit != nullptr)
                        value = (this->unit->getName() == name);
                    break;
                }

                case ConditionType::ctUnitCheckStats:
                {
                    if (this->unit != nullptr && this->strings.size() > 1 && this->floats.size() > 0)
                    {
                        float attributeValue = 0.f;
                        
                        if (this->strings.size() > 2)
                            attributeValue = Stats::getAttribute(Stats::stringToAttribute(this->strings.at(0)), this->unit->stats, this->strings.at(2));
                        else
                            attributeValue = Stats::getAttribute(Stats::stringToAttribute(this->strings.at(0)), this->unit->stats);

                        if (this->strings.at(1) == "equal")
                            value = (attributeValue == this->floats.at(0));
                        else if (this->strings.at(1) == "greater")
                            value = (attributeValue > this->floats.at(0));
                        else if (this->strings.at(1) == "greater-or-equal")
                            value = (attributeValue >= this->floats.at(0));
                        else if (this->strings.at(1) == "lower")
                            value = (attributeValue < this->floats.at(0));
                        else if (this->strings.at(1) == "lower-or-equal")
                            value = (attributeValue <= this->floats.at(0));
                    }
                        
                    break;
                }
                case ConditionType::ctDialogBoxOption:
                {
                    value = false;

                    if (this->integers.size() > 1 && this->manager->dialogBox != nullptr)
                        value = (this->integers.at(0) == this->manager->dialogBox->id && this->integers.at(1) == this->manager->dialogBox->optionSelected);

                    break;
                }
                case ConditionType::ctGetGameContext:
                {
                    value = false;
                    if (this->strings.size() > 0)
                        value = (this->strings.at(0) == this->manager->gameContext);

                    if (!triggerlib::getBool(this->booleans, 0, true))
                        value = !value;

                    break;
                }
                case ConditionType::ctUnitCheckTargetAbilityHotkey:
                {
                    value = false;
                    
                    if (this->integers.size() > 0 && this->unit != nullptr)
                        value = (this->unit->lastCastedAbility == this->integers.at(0));

                    break;
                }
                case ConditionType::ctUnitCheckUsedItem:
                {
                    value = (this->unit->lastUsedItem == triggerlib::getString(this->strings, 0));

                    break;
                }
                case ConditionType::ctPlayerControlType:
                {
                    value = int(this->manager->hud->owner->player->control->controlMode) == this->integerValue;

                    break;
                }
                case ConditionType::ctGetGlobalVariable:
                {
                    value = false;
                    if (this->strings.size() > 0)
                        value = this->manager->getGlobalVariable(this->strings.at(0)) == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }
                case ConditionType::ctUnitCheckAlive:
                {
                    value = false;
                    if (this->strings.size() > 0)
                        for (auto& unitIndex : this->manager->units)
                            if (unitIndex->getName() == this->strings.at(0) && unitIndex->alive)
                            {
                                value = true;
                                break;
                            }

                    value = value == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }
                case ConditionType::ctRegionCheckItem:
                {
                    value = false;
                    if (this->integers.size() > 0 && this->strings.size() > 0)
                        for (auto& itemIndex : this->manager->items)
                            if (itemIndex->getName() == this->strings.at(0) && !itemIndex->picked)
                                for (auto& regionIndex : this->manager->portals)
                                    if (regionIndex->index == this->integers.at(0) && itemIndex->model->sprite->getGlobalBounds().intersects(regionIndex->regionFloat))
                                    {
                                        value = true;
                                        break;
                                    }

                    value = value == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }
                case ConditionType::ctRegionCheckUnit:
                {
                    value = false;
                    if (this->integers.size() > 0 && this->strings.size() > 0)
                        for (auto& unitIndex : this->manager->units)
                            if (unitIndex->getName() == this->strings.at(0))
                                for (auto& regionIndex : this->manager->portals)
                                    if (regionIndex->index == this->integers.at(0) && unitIndex->model->sprite->getGlobalBounds().intersects(regionIndex->regionFloat))
                                    {
                                        value = true;
                                        break;
                                    }

                    value = value == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }
                case ConditionType::ctUnitPlayerCheckItem:
                {
                    value = false;
                    if (!this->unit && this->strings.size() > 0)
                        for (auto& unitIndex : this->manager->units)
                            if (unitIndex->getName() == this->strings.at(0))
                            {
                                this->unit = unitIndex;
                                break;
                            }

                    if (this->strings.size() > 1 && this->unit)
                        if (this->unit->inventory)
                            for (auto& itemIndex : this->unit->inventory->items)
                                if (itemIndex->getName() == this->strings.at(1))
                                {
                                    value = true;
                                    break;
                                }
                    if (!value && this->unit)
                        if (this->unit->player->storage)
                            for (auto& itemIndex : this->unit->player->storage->listItems)
                                if (itemIndex->getName() == this->strings.at(1))
                                {
                                    value = true;
                                    break;
                                }

                    value = value == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }
                case ConditionType::ctMapCheckVisited:
                {
                    value = false;
                    if (this->strings.size() > 0)
                        value = this->manager->checkMapVisited(this->strings.at(0));

                    value = value == triggerlib::getBool(this->booleans, 0, true);

                    break;
                }

                case ConditionType::ctUnitCheckType:
                {
                    value = false;

                    std::string name = "";

                    if (this->unit)
                        name = this->unit->filename;

                    if (this->strings.size() > 1)
                        for (auto& unitIndex : this->manager->units)
                            if (unitIndex->getName() == this->strings.at(1))
                            {
                                name = unitIndex->filename;
                                break;
                            }

                    if (this->strings.size() > 0)
                        value = name == this->strings.at(0);

                    break;
                }

                case ConditionType::ctUnitCheckPickedItem:
                { 
                    value = (this->unit && this->unit->lastPickedItem == triggerlib::getString(this->strings, 0));

                    break;
                }

                case ConditionType::ctUnitCheckCastedAbility:
                {
                    if (this->integers.size() > 0)
                        value = (this->unit && this->unit->lastCastedAbility == this->integers.at(0));;

                    break;
                }

            }
        }
        catch (...)
        {
            this->manager->log->append("Ocorreu uma excecao (trigger-condition).");
        }
    }

    return value;
}
