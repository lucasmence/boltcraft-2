#include "SkillStealWeapon.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/MathLib.hpp"
#include "../../library/missileLib.hpp"
#include "../../trigger/finder.hpp"

SkillStealWeapon::SkillStealWeapon()
{
    this->range = 0.f;
    this->soundName = "";
    this->iconDefault = "";
    this->worthless = true;
}

SkillStealWeapon::~SkillStealWeapon()
{
    this->manager->log->append("Destroying skillStealWeapon...");
}

std::string SkillStealWeapon::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}


bool SkillStealWeapon::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->range = jsonFile.value("range", 0.f);
    this->soundName = jsonFile.value("sound-name", "");
    this->worthless = jsonFile.value("worthless", true);
    
    return true;
}

bool SkillStealWeapon::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;
        bool successful = false;
        
        if (this->unit->inventory->items.size() < this->unit->inventory->limit)
            for (auto& unit : this->manager->units)
                if (unit->alive &&
                    unit != this->unit &&
                    !unit->elite &&
                    unit->weapons.size() > 0 &&
                    unit->inventory->items.size() > 0 &&
                    unit->model->sprite->getGlobalBounds().contains(this->positionEnd.x, this->positionEnd.y) &&
                    MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                     unit->model->getPosition(PositionRegion::prCenter)),
                                     0.f, this->range))
                {
                    std::string itemFile = "";
                    for (auto& item : unit->inventory->items)
                        if (item->abilityWeapon != "")
                        {
                            itemFile = item->getName();
                            break;
                        }

                    itemFile = finder::datafileFinder(finder::DatafileType::dftItem, "weapons/" + itemFile);

                    if (itemFile != "")
                    {
                        Item* item = new Item(itemFile,
                                              this->unit->model->getPosition(),
                                              this->manager);

                        item->pick(this->unit->inventory);
                        item->stack = 1;

                        if (this->worthless)
                        {
                            item->storageAllowed = false;
                            item->setWorthless();
                        }

                        this->manager->addItem(*item);
                        this->manager->playSound(this->soundName);
                        successful = true;
                        if (this->particles.color.a > 0)
                        {
                            this->unit->model->generateParticles(PositionRegion::prCenter,
                                                                 false,
                                                                 this->particles.color,
                                                                 this->particles.count,
                                                                 this->particles.duration,
                                                                 this->particles.size);
                            unit->model->generateParticles(PositionRegion::prCenter,
                                                           false,
                                                           this->particles.color,
                                                           this->particles.count,
                                                           this->particles.duration,
                                                           this->particles.size);
                        }
                            
                    }         
                }

        this->cooldownTime = !successful ? this->cooldownMax - 0.5f : this->cooldownTime;
        this->unit->stats->energy += !successful ? this->getEnergyCost() : 0.f;
    }

    return true;
}

