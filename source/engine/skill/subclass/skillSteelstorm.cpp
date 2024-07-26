#include "skillSteelstorm.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillSteelstorm::SkillSteelstorm()
{
    this->stageAbility = true;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->triggeredFirst = true;
    this->triggeredSecond = true;
    this->singleShotActivated = false;
    this->shotIntervalTimeMax = 0.f;
    this->shotIntervalTime = 0.f;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->movementSpeedCircular = 0.f;
    this->damageFirstTime = 0.f;
    this->damageSecondTime = 0.f;
    this->radius = 0.f;
    this->cooldownFirstTimeMax = 0.f;
    this->cooldownSecondTimeMax = 0.f;
    this->castingFirstTimeMax = 0.f;
    this->castingSecondTimeMax = 0.f;
    this->energyCostFirstTime = 0.f;
    this->energyCostSecondTime = 0.f;
    this->soundName = "";
    this->soundNameFirstTime = "";
    this->soundNameSecondTime = "";
    this->animationFirstTime = "";
    this->animationSecondTime = "";
    this->stage = 0;
    this->missilesCount = 0;
    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
}

SkillSteelstorm::~SkillSteelstorm()
{
    this->manager->log->append("Destroying skillSteelstorm...");

    this->removeMissiles();

    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
}

bool SkillSteelstorm::removeMissiles(bool circularOnly)
{
    for (auto& missile : this->manager->missiles)
        if (missile->origin == this->getName() && this->unit == missile->ownerOriginal && (!circularOnly || (circularOnly && missile->movement->movementType == MovementType::mtCircular)))
        {
            missile->temporary = true;
            missile->alive = false;
        }

    this->singleShotActivated = false;

    return true;
}

bool SkillSteelstorm::triggerListener(Object* target)
{
    return Object::triggerListener(target); 
}

std::string SkillSteelstorm::getField(std::string fieldName)
{

    if (fieldName == "damage-first-time")
        return TextLib::floatToStringDamage(this->damageFirstTime + +this->getAttributesValue("damage-first-time"), 0, true, this->manager);
    if (fieldName == "damage-second-time")
        return TextLib::floatToStringDamage(this->damageSecondTime + +this->getAttributesValue("damage-second-time"), 0, true, this->manager);
    if (fieldName == "missiles-count")
        return boost::lexical_cast<std::string>(this->missilesCount);
    if (fieldName == "missile-speed-circular")
        return boost::lexical_cast<std::string>(this->movementSpeedCircular);
    if (fieldName == "missiles-count")
        return boost::lexical_cast<std::string>(this->missilesCount);
    if (fieldName == "radius")
        return boost::lexical_cast<std::string>(this->radius);
    if (fieldName == "duration")
        return boost::lexical_cast<std::string>(this->durationMax);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);
}

bool SkillSteelstorm::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    float fileMovementSpeed = jsonFile.value("missile-speed-circular", 0.f);
    this->movementSpeedCircular = (fileMovementSpeed / 100);

    this->damageFirstTime = jsonFile.value("damage-first-time", 0.f);
    this->damageSecondTime = jsonFile.value("damage-second-time", 0.f);

    this->lifesteal = jsonFile.value("lifesteal", 0.f);

    this->missilesCount = jsonFile.value("missiles-count", 0.f);
    this->radius = jsonFile.value("radius", 0.f);
    this->durationMax = jsonFile.value("duration", 0.f);

    this->cooldownFirstTimeMax = jsonFile.value("cooldown-first-time", 0.f);
    this->cooldownSecondTimeMax = jsonFile.value("cooldown-second-time", 0.f);

    this->energyCostFirstTime = jsonFile.value("energy-cost-first-time", 0.f);
    this->energyCostSecondTime = jsonFile.value("energy-cost-second-time", 0.f);

    this->castingFirstTimeMax = jsonFile.value("cast-time-first-time", 0.f);
    this->castingSecondTimeMax = jsonFile.value("cast-time-second-time", 0.f);

    this->soundNameFirstTime = Json::getString(jsonFile.value("sound-name-first-time", ""));
    this->soundNameSecondTime = Json::getString(jsonFile.value("sound-name-second-time", ""));

    this->animationFirstTime = Json::getString(jsonFile.value("animation-first-time", ""));
    this->animationSecondTime = Json::getString(jsonFile.value("animation-second-time", ""));

    this->shotIntervalTimeMax = jsonFile.value("shot-interval-time", 0.f);

    this->icons.push_back(this->icon);
    this->icons.push_back(Json::getString(jsonFile.value("icon-second", "")));
    this->captions.push_back(this->caption);
    this->captions.push_back(Json::getString(jsonFile.value("caption-second", "")));
    this->descriptions.push_back(this->description);
    this->descriptions.push_back(Json::getString(jsonFile.value("description-second", "")));

    this->cooldownMax = this->cooldownFirstTimeMax;
    this->cooldownMaxDefault = this->cooldownFirstTimeMax;
    this->energyCost = this->energyCostFirstTime;
    this->energyCostDefault = this->energyCost;
    this->castingTimeMax = this->castingFirstTimeMax;
    this->animation = this->animationFirstTime;
    this->cooldownTime = this->cooldownMax;
    this->soundName = this->soundNameFirstTime;

    return true;
}

bool SkillSteelstorm::update(float timer)
{
    AbilityActive::update(timer);

    if (!this->unit->alive)
    {
        this->removeMissiles();
        return false;
    }

    if (this->active)
    {
        this->updateSkillStage();

        switch (this->stage)
        {
            case 0:
                if (!this->triggered && this->triggeredFirst)
                    initialCast();
                break;

            case 1:

                if (this->checkMissiles())
                    this->reset();

                if (!this->triggered && !this->triggeredSecond)
                {
                    this->finalCast();
                    if (this->shotIntervalTimeMax > 0.f)
                        this->reset(true);
                }
                break;
        }
    }

    if (this->active && this->duration < this->durationMax && this->stage == 1)
    {
        this->weaponAnimationCast();
        this->duration += timer;
    }    

    this->active = (this->duration < this->durationMax);

    if (this->singleShotActivated)
    {
        this->active = true;
        this->shotIntervalTime += timer;
        if (this->shotIntervalTime >= this->shotIntervalTimeMax)
            this->finalCast();
    }

    if (!this->active)
    {
        this->reset();
        this->cooldownTime = 0.f;
        this->duration = 0.f;
        this->stage = 0;

        this->removeMissiles(true);
    }

    return true;
}

bool SkillSteelstorm::updateSkillStage()
{
    if (this->unit->alive)
    {
        if (this->stage == 1)
        {
            this->cooldownMax = this->cooldownSecondTimeMax;
            this->energyCost = this->energyCostSecondTime;
            this->castingTimeMax = this->castingSecondTimeMax;
            this->animation = this->animationSecondTime;
            this->soundName = this->soundNameSecondTime;
        }
        else
        {
            this->cooldownMax = this->cooldownFirstTimeMax;
            this->energyCost = this->energyCostFirstTime;
            this->castingTimeMax = this->castingFirstTimeMax;
            this->animation = this->animationFirstTime;
            this->soundName = this->soundNameFirstTime;
        }
    }
    else if (this->active && this->stage == 1)
        this->finalCast();
    return true;
}

bool SkillSteelstorm::initialCast()
{
    this->removeMissiles();
    this->reset();
    this->manager->playSound(this->soundName);

    this->positionBegin = this->unit->model->getPosition(PositionRegion::prDefault);
    this->positionBegin = sf::Vector2f(this->positionBegin.x +
                                       this->unit->model->sprite->getLocalBounds().width / 2.f,
                                       this->positionBegin.y +
                                       this->unit->model->sprite->getLocalBounds().height / 2.f);

    for (int index = 0; index < this->missilesCount; index++)
    {
        Missile *missile =  new Missile(this->missileData, this->positionBegin, this->unit, this->getName());

        missile->data.damage = this->damageFirstTime + this->getAttributesValue("damage-first-time");
        missile->data.efficiency = this->efficiency;
        missile->data.weaponDamage = this->weaponDamage;
        missile->temporary = false;
        missile->target(this->positionBegin);
        missile->movement->movementType = MovementType::mtCircular;
        missile->movement->circularProperties.angle = (360.f / this->missilesCount) * index;
        missile->movement->circularProperties.initialPosition = this->positionBegin;
        missile->movement->circularProperties.radius = this->radius;
        missile->movement->circularProperties.speed = this->movementSpeedCircular;
        missile->movement->circularProperties.radiusMax = this->radius;
        missile->buffs = this->buffs;
        missile->abilities = this->abilities;
        missile->origin = this->getName();
        missile->unitOrbit = this->unit;
        missile->abilityOwner = this;

        this->manager->addMissile(*missile);
    }

    this->icon = this->icons.at(1);
    this->caption = this->captions.at(1);
    this->description = this->descriptions.at(1);
    this->cooldownMax = this->cooldownSecondTimeMax;
    this->energyCost = this->energyCostSecondTime;
    this->updateTooltip = true;

    this->triggered = true;
    this->triggeredFirst = true;
    this->triggeredSecond = false;
    this->stage = 1;
    this->cooldownTime = 0.f;
    return true;
}

bool SkillSteelstorm::finalCast()
{
    this->manager->playSound(this->soundName);
    
    this->singleShotActivated = (this->shotIntervalTimeMax > 0.f);

    if (this->singleShotActivated && this->shotIntervalTime < this->shotIntervalTimeMax)
        return false;

    int missilesCount = 0;
    for (auto &missile : this->manager->missiles)
        if (missile->origin == this->getName() && this->unit == missile->ownerOriginal && missile->movement->movementType == MovementType::mtCircular)
        {
            missile->movement->movementType = MovementType::mtLinear;
            missile->temporary = true;
            missile->data.damage = this->damageSecondTime + this->getAttributesValue("damage-second-time");
            missile->collidedUnits.clear();
            missile->target(this->positionEnd);
            missilesCount++;
        
            if (this->shotIntervalTimeMax > 0.f)
            {
                this->cooldownTime = 0.f;
                this->shotIntervalTime = 0.f;
                break;
            }
        }

    if (this->shotIntervalTimeMax <= 0.f || (this->shotIntervalTimeMax > 0.f && missilesCount <= 0))
        this->reset();

    return true;
}

bool SkillSteelstorm::checkMissiles()
{
    for (auto& missile : this->manager->missiles)
        if (missile->origin == this->getName() && this->unit == missile->ownerOriginal)
            return false;

    return true;
}

bool SkillSteelstorm::reset(bool partial)
{
    this->icon = this->icons.at(0);
    this->caption = this->captions.at(0);
    this->description = this->descriptions.at(0);
    this->cooldownMax = this->cooldownMaxDefault;
    this->energyCost = this->energyCostDefault;
    this->updateTooltip = true;
    this->triggered = true;
    this->triggeredSecond = true;
    this->triggeredFirst = true;
    this->stage = 0;

    if (partial)
        return true;

    this->active = false;
    this->duration = 0.f;
    this->cooldownTime = 0.f;
    this->singleShotActivated = false;
    this->shotIntervalTime = 0.f;

    return true;
}
