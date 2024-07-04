#include "event.hpp"
#include "../manager.hpp"

Event::Event(Manager *manager, std::string eventType)
{
    this->manager = manager;

    this->integerValue = 0;
    this->floatValue = 0.f;
    this->unitName = "";
    this->text = "";
    this->unit = nullptr;

    if (eventType == "unit-kill")
        this->eventType = EventType::etUnitKill;
    else if (eventType == "region-between-units")
        this->eventType = EventType::etRegionBetweenUnits;
    else if (eventType == "initialization")
        this->eventType = EventType::etInitialization;
    else if (eventType == "dialog-box-close")
        this->eventType = EventType::etDialogBoxClose;
    else if (eventType == "unit-cast-ability")
        this->eventType = EventType::etUnitCastAbility;
    else if (eventType == "distance-between-units")
        this->eventType = EventType::etDistanceBetweenUnits;
    else if (eventType == "unit-use-item")
        this->eventType = EventType::etUnitUseItem;
    else if (eventType == "call-event")
        this->eventType = EventType::etCallEvent;
    else if (eventType == "region-entered")
        this->eventType = EventType::etRegionEntered;
    else if (eventType == "item-dropped")
        this->eventType = EventType::etItemDropped;
    else if (eventType == "item-picked")
        this->eventType = EventType::etItemPicked;
    else
        this->eventType = EventType::etNone;

    this->enabled = false;
}

Event::~Event()
{
    this->manager->log->append("Destroying Event...");

}

bool Event::check(float timer, EventTriggered eventTriggered, int originId)
{
    bool value = false;
    if (timer >= 0.f && this->enabled)
    {
        try
        {
            if (this->unit == nullptr)
                this->updateUnit();

            this->unit = this->checkUnit(this->unit);

            switch (this->eventType)
            {
                case EventType::etInitialization:
                {
                    value = true;
                    break;
                }
                case EventType::etUnitKill:
                {
                    if (this->unit != nullptr)
                        value = (!this->unit->alive);
                    break;
                }
                case EventType::etRegionBetweenUnits:
                {
                    if (this->unit != nullptr)
                        for (auto &unitIndex : this->manager->units)
                            if (this->unit->getId() != unitIndex->getId() &&
                                this->unit->movement->getDistance(unit->model->getPosition(PositionRegion::prCenter),
                                                                  unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->floatValue)
                            {
                                this->unitTarget = unitIndex;
                                value = true;
                                break;
                            }
                    break;
                }
                case EventType::etDistanceBetweenUnits:
                {
                    if (this->unit != nullptr)
                        for (auto& unitIndex : this->manager->units)
                            if (this->unit->getId() != unitIndex->getId() &&
                                this->unit->movement->getDistance(unit->model->getPosition(PositionRegion::prCenter),
                                    unitIndex->model->getPosition(PositionRegion::prCenter)) >= this->floatValue)
                            {
                                this->unitTarget = unitIndex;
                                value = true;
                                break;
                            }
                    break;
                }
                case EventType::etDialogBoxClose:
                {
                    value = (eventTriggered == EventTriggered::etgDialogBoxClose);
                    break;
                }
                case EventType::etUnitCastAbility:
                {
                    value = (eventTriggered == EventTriggered::etgUnitCastAbility);
                    if (originId > 0 && value)
                        for (auto& unitIndex : this->manager->units)
                            if (originId == unitIndex->getId())
                            {
                                this->unitTarget = unitIndex;
                                break;
                            }
                    break;
                }
                case EventType::etUnitUseItem:
                {
                    value = (eventTriggered == EventTriggered::etgUnitUseItem);
                    if (originId > 0 && value)
                        for (auto& unitIndex : this->manager->units)
                            if (originId == unitIndex->getId())
                            {
                                this->unitTarget = unitIndex;
                                break;
                            }
                    break;
                }
                case EventType::etCallEvent:
                {
                    value = this->manager->triggerCallEvent;
                    break;
                }
                case EventType::etRegionEntered:
                {
                    if (this->unit != nullptr)
                        for (auto& portal : this->manager->portals)
                            if (portal->type == PortalType::ptRegion && 
                                portal->region.contains(this->unit->model->getPosition(PositionRegion::prCenter).x, this->unit->model->getPosition(PositionRegion::prCenter).y) &&
                                portal->index == this->integerValue)
                            {
                                value = true;
                                break;
                            }
                    break;
                }
                case EventType::etItemDropped:
                {
                    value = (eventTriggered == EventTriggered::etgItemDropped);
                    break;
                }
                case EventType::etItemPicked:
                {
                    value = (eventTriggered == EventTriggered::etgItemPicked);
                    if (originId > 0 && value)
                        for (auto& unitIndex : this->manager->units)
                            if (originId == unitIndex->getId())
                            {
                                this->unitTarget = unitIndex;
                                break;
                            }
                    break;
                }
            }
        }
        catch (...)
        {
            this->manager->log->append("Ocorreu uma excecao trigger-event.");
        }
    }

    return value;
}

Unit* Event::checkUnit(Unit* unit)
{
    if (unit == nullptr)
        return nullptr;

    for (auto& unitIndex : this->manager->units)
        if (unitIndex == unit)
            return unitIndex;

    return nullptr;
}

bool Event::updateUnit()
{
    if (this->manager->currentGameEvent == CurrentGameEvent::cgeStage || this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic)
        if (this->unitName != "" && this->unit == nullptr)
            for (auto &unitIndex : this->manager->units)
                if (unitIndex->getName() == this->unitName)
                {
                    this->unit = unitIndex;
                    break;
                }

    return true;
}
