#include "skillTrap.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillTrapSession::SkillTrapSession(sf::Vector2f position)
{
    this->time = 0.f;
    this->position = position;
}

SkillTrapSession::~SkillTrapSession()
{
    this->time = 0.f;
    this->position = sf::Vector2f(0.f, 0.f);
}

SkillTrap::SkillTrap()
{
    this->trap = nullptr;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->delay = 0.f;
    this->duration = 0.f;

    this->trapList.clear();
}

SkillTrap::~SkillTrap()
{
    this->manager->log->append("Destroying skillTrap...");

    for (auto &trapSession : this->trapList)
        delete trapSession;
    this->trapList.clear();
}

std::string SkillTrap::getField(std::string fieldName)
{ 
    if (fieldName == "duration")
        return boost::lexical_cast<std::string>(this->duration);
    if (fieldName == "delay")
        return boost::lexical_cast<std::string>(this->delay);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);
}

bool SkillTrap::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    this->delay = jsonFile.value("delay", 0.f);
    this->duration = jsonFile.value("duration", 0.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->specialEffectSoundName = Json::getString(jsonFile.value("special-effect-sound-name", ""));
    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    return true;
}

bool SkillTrap::update(float timer)
{  
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        manager->playSound(this->soundName);

        this->triggered = true;
        this->active = false;

        sf::Vector2f position = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                       this->positionEnd,
                                                                       this->missileData.range,
                                                                       true);

        if (this->delay <= 0.f)
            this->spawnTrap(position);
        else
            this->trapList.emplace_back(new SkillTrapSession(position));
            
        SpecialEffect* specialEffectCast = this->specialEffect(this->specialEffectTexture, "", position, 1, 1);

        if (specialEffectCast && this->particles.color.a > 0)
            specialEffectCast->model->generateParticles(PositionRegion::prCenter,
                                                        false,
                                                        this->particles.color,
                                                        this->particles.count,
                                                        this->particles.duration,
                                                        this->particles.size);
    }

    if (this->delay > 0.f)
    {
        std::list<SkillTrapSession*> trapListTemp;
        trapListTemp.clear();

        for (auto& trapSession : this->trapList)
            if (trapSession->time < this->delay)
                trapSession->time += timer;
            else
            {
                trapListTemp.emplace_back(trapSession);
                this->spawnTrap(trapSession->position);
                
            }

        for (auto& trapSession : trapListTemp)
        {
            this->trapList.remove(trapSession);
            delete trapSession;
        }
        trapListTemp.clear();
    }
        

    return true;
}

bool SkillTrap::spawnTrap(sf::Vector2f position)
{
    if (this->specialEffectSoundName != "")
        this->manager->playSound(this->specialEffectSoundName);

    Missile *trap =  new Missile(this->missileData, position, this->unit);

    trap->movement->setMovementSpeed(0.f);
    trap->data.range = this->duration;
    trap->data.efficiency = this->efficiency;
    trap->data.weaponDamage = this->weaponDamage;
    trap->target(position);
    trap->standing = true;
    trap->model->moveCenter();
    trap->buffs = this->buffs;
    trap->abilities = this->abilities;
    trap->origin = this->getName();
    trap->abilityOwner = this;

    this->manager->addMissile(*trap);

    return true;
}

bool SkillTrap::setAttributeUpdateLock(bool value)
{
    AbilityActive::setAttributeUpdateLock(value);
    this->missileData.updateAttributeLock = value;

    return true;
}

bool SkillTrap::updateAttributes(int chargeValue)
{

    AbilityActive::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    missiles::updateAttributes(this->missileData, this->unit->stats);

    return true;
}

