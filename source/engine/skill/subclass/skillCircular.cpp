#include "skillSteelstorm.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillCircular::SkillCircular()
{
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->radius = 0.f;
    this->radiusSpeed = 0.f;
    this->radiusMax = 0.f;
    this->soundName = "";
    this->missilesCount = 0;
}

SkillCircular::~SkillCircular()
{
    this->manager->log->append("Destroying skillCircular...");

    this->removeMissiles();
}

std::string SkillCircular::getField(std::string fieldName)
{
    if (fieldName == "missiles-count")
        return boost::lexical_cast<std::string>(this->missilesCount);
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 2);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);

}


bool SkillCircular::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    this->missilesCount = jsonFile.value("missiles-count", 0);
    this->radiusSpeed = jsonFile.value("radius-speed", 0.f);
    this->radiusMax = jsonFile.value("radius", 0.f);
    this->durationMax = jsonFile.value("duration", 0.f);

    this->radius = this->radiusSpeed > 0.f ? 0.f : this->radiusMax;
    
    return true;
}

bool SkillCircular::removeMissiles()
{
    for (auto& missile : this->manager->missiles)
        if (missile->origin == this->getName() && this->unit == missile->ownerOriginal)
        {
            missile->temporary = true;
            missile->alive = false;
        }     

    return true;
}

bool SkillCircular::triggerListener(Object* target)
{
    if (typeid(*target) != typeid(Missile))
        return Object::triggerListener(target);

    Missile* targetMissile = (Missile*)target;

    this->removeMissiles();

    return Object::triggerListener(target);
}


bool SkillCircular::update(float timer)
{

    AbilityActive::update(timer);
    if (!this->triggered && this->active)
    {
        this->triggered = true;
        this->reset();
        this->manager->playSound(this->soundName);

        this->positionBegin = this->unit->model->getPosition(PositionRegion::prDefault);
        this->positionBegin = sf::Vector2f(this->positionBegin.x +
                                           this->unit->model->sprite->getLocalBounds().width / 2.f,
                                           this->positionBegin.y +
                                           this->unit->model->sprite->getLocalBounds().height / 2.f);

        float radiusSpeedValue = this->radiusSpeed * timer;
        for (int index = 0; index < this->missilesCount; index++)
        {       
            Missile *missile =  new Missile(this->missileData, this->positionBegin, this->unit);
            missile->abilityParent = this;
            missile->temporary = false;
            missile->target(this->positionBegin);
            missile->data.efficiency = this->efficiency;
            missile->data.weaponDamage = this->weaponDamage;
            missile->movement->movementType = MovementType::mtCircular;
            missile->movement->circularProperties.angle = (360.f / this->missilesCount) * index;
            missile->movement->circularProperties.initialPosition = this->positionBegin;
            missile->movement->circularProperties.radius = this->radius;
            missile->movement->circularProperties.radiusSpeed = radiusSpeedValue;
            missile->movement->circularProperties.radiusMax = this->radiusMax;
            missile->movement->circularProperties.speed = this->missileData.speed;
            missile->buffs = this->buffs;
            missile->origin = this->getName();
            missile->unitOrbit = this->unit;
            missile->abilityOwner = this;
            listener::add(this->manager->listenerList, listener::Listener{missile, this});

            this->manager->addMissile(*missile);
        }
    }

    if (this->active && this->duration < (this->durationMax + this->getAttributesValue("duration")) && this->checkMissiles())
    {
        this->weaponAnimationCast();
        this->duration += timer;
    }      
    else if (this->active && (this->duration >= (this->durationMax + this->getAttributesValue("duration")) || !this->checkMissiles()))
    {
        this->active = false;
        this->reset();
    }

  return true;
}

bool SkillCircular::reset()
{
    this->duration = 0.f;
    this->removeMissiles();
    return true;
}

bool SkillCircular::checkMissiles()
{
    for (auto& missile : this->manager->missiles)
        if (missile->origin == this->getName() && this->unit == missile->ownerOriginal)
            return true;

    return false;
}

bool SkillCircular::updateAttributes(int chargeValue)
{
    AbilityActive::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    missiles::updateAttributes(this->missileData, this->unit->stats);

    return true;
}

bool SkillCircular::childObjectDestroyed(Object* object)
{

    return Ability::childObjectDestroyed(object);
}
