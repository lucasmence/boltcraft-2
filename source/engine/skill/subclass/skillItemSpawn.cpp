#include "skillItemSpawn.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillItemSpawn::SkillItemSpawn()
{
    this->soundName = "";
    this->items.clear();
}

SkillItemSpawn::~SkillItemSpawn()
{
    this->manager->log->append("Destroying skillItemSpawn...");
}

std::string SkillItemSpawn::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillItemSpawn::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name",""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["items"].size(); fieldIndex++)
        this->items.emplace_back(jsonFile["items"][fieldIndex].value("value", ""));


    return true;
}

bool SkillItemSpawn::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        if (this->items.size() > 0)
        {
            this->manager->playSound(this->soundName);
            Item* item = new Item("items/" + this->items.at(MathLib::getRandomNumberList(this->items.size())),
                             this->unit->model->getPosition(PositionRegion::prCenter),
                             this->manager);

            item->setBounce();
            item->naturalSpawn = true;
            this->manager->addItem(*item);
        }   
    }

    return true;
}

