#include "passiveChestKey.hpp"
#include "../../manager.hpp"

PassiveChestKey::PassiveChestKey()
{
    this->key = "";
    this->silent = false;
}
PassiveChestKey::~PassiveChestKey()
{
    this->destroyAbilities();
}

std::string PassiveChestKey::getField(std::string fieldName)
{
    return Passive::getField(fieldName);
}

bool PassiveChestKey::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->key = jsonFile.value("key", "");
    this->silent = jsonFile.value("silent", false);
    
    return true;
}
bool PassiveChestKey::update(float timer)
{
    if (this->cooldownTime >= this->cooldownMax)
    {
        this->cooldownTime = 0.f;

        Unit* target = nullptr;
        Item* itemTarget = nullptr;
        Storage* storageTarget = nullptr;

        for (auto& unitIndex : this->manager->units)
        {
            if (unitIndex->player->type == playerType::ptHuman && (this->unit->model->sprite->getGlobalBounds().intersects(unitIndex->model->sprite->getGlobalBounds())))
            {
                if (unitIndex->inventory) 
                    {
                        target = unitIndex;
                        for (auto& itemIndex : unitIndex->inventory->items)
                        {
                            if (itemIndex->getName() == this->key)
                            {
                                itemTarget = itemIndex;
                                break;
                            }
                        }

                        if (itemTarget)
                            break;
                    }
                if (!itemTarget)
                {
                    storageTarget = unitIndex->player->storage;
                    for (auto& itemIndex : storageTarget->listItems)
                    {
                        if (itemIndex->getName() == this->key)
                        {
                            itemTarget = itemIndex;
                            break;
                        }
                    }

                    if (itemTarget)
                        break;
                }
            }       
        }        

        if (itemTarget && target)
        {
            if (storageTarget)
                storageTarget->removeItem(itemTarget, nullptr, nullptr, target);
            else
                itemTarget->drop();

            this->manager->delItem(*itemTarget);

            itemTarget = nullptr;
            target = nullptr;
            storageTarget = nullptr;

            this->unit->stats->health = -1.f;

            if (!this->unit->fatalDamage)
            {
                this->unit->fatalDamage = true;
                this->unit->eventListener(UnitListenerEvent::uleFatalDamage, target, 0, 0.f, "");
            }                 
        }
        else if (target && target->hero && !this->silent)
            Damage::addFloatingText(this->manager,
                                    constant::getField(this->manager->constantList, "CHEST-KEY-INFO", "HUD"),
                                    this->unit->model->getPosition(PositionRegion::prCenter),
                                    FloatingTextType::fttDialog,
                                    this->unit->owner);
    }

    return Passive::update(timer);
}
bool PassiveChestKey::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    return true;
}