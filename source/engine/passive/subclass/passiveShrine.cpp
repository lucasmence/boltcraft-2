#include "passiveShrine.hpp"
#include "../../manager.hpp"
#include "../../library/mathLib.hpp"

PassiveShrine::PassiveShrine()
{
    this->range = 0.f;
    this->timeCheckMax = 1.f;
    this->timeCheck = 0.f;
    this->shrineTriggered = false;
    this->animationTriggered = "";
}
PassiveShrine::~PassiveShrine()
{
    this->destroyAbilities();
}

std::string PassiveShrine::getField(std::string fieldName)
{

    return Passive::getField(fieldName);
}

bool PassiveShrine::load(json& jsonFile)
{
    Passive::load(jsonFile);

    this->timeCheckMax = jsonFile.value("time-check", 1.f);
    this->range = jsonFile.value("range", 0.f);
    this->animationTriggered = Json::getString(jsonFile.value("animation-triggered", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["buff"].size(); fieldIndex++)
        this->buffsName.push_back(jsonFile["buff"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities"].size(); fieldIndex++)
        this->abilitiesName.push_back(jsonFile["abilities"][fieldIndex].value("value", ""));

    if (jsonFile.value("random-ability", true))
    {
        std::string randomAbility = this->buffsName.size() > 0 ? this->buffsName.at(MathLib::getRandomNumberList(this->buffsName.size())) : "";
        this->buffsName.clear();
        if (randomAbility != "")
            this->buffsName.emplace_back(randomAbility);

        randomAbility = this->abilitiesName.size() > 0 ? this->abilitiesName.at(MathLib::getRandomNumberList(this->abilitiesName.size())) : "";
        this->abilitiesName.clear();
        if (randomAbility != "")
            this->abilitiesName.emplace_back(randomAbility);
    } 

    return true;
}

bool PassiveShrine::update(float timer)
{
    if (!Passive::update(timer) || !this->available)
        return false;

    if (!this->shrineTriggered)
    {
        this->timeCheck -= timer;
        if (this->timeCheck <= 0.f)
        {
            this->timeCheck = this->timeCheckMax;
            for (auto& unitIndex : this->manager->units)
            {
                if (unitIndex->hero && unitIndex->player->type == playerType::ptHuman && unitIndex->alive &&
                    MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->range)
                {
                    this->abilityCast(unitIndex->model->getPosition(PositionRegion::prCenter));
                    break;
                }
            }
        }
    }

    return true;
}


bool PassiveShrine::abilityCast(sf::Vector2f position)
{
    for (auto& abilityIndex : this->abilities)
    {
        abilityIndex->available = true;
        abilityIndex->cast(this->unit->stats->energy,
                           this->unit->model->getPosition(PositionRegion::prCenter),
                           position);
    }

    for (auto& buffIndex : this->buffs)
    {
        buffIndex->available = true;
        buffIndex->addSession(this->data.unitValue);
    }  
        
    this->shrineTriggered = true;

    if (this->animationTriggered != "")
    {
        this->unit->animation = this->animationTriggered;
        this->unit->model->playAnimation(this->animationTriggered, this->unit->movement->getAngle(), 0.f, true);
    }
        
    return true;
}
