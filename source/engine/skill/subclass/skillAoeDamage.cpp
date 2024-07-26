#include "skillAoeDamage.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../library/sfxLib.hpp"
#include "../../combat/damage.hpp"

SkillAoeDamageDelay::SkillAoeDamageDelay()
{
    this->specialEffect = nullptr;
    this->duration = 0.f;
    this->delay = 0.f;
    this->intervalDamage = 0.f;
    this->intervalSfx = 0.f;
    this->active = true;
}

SkillAoeDamageDelay::~SkillAoeDamageDelay()
{

}

SkillAoeDamage::SkillAoeDamage()
{
    this->area = 0.f;
    this->damage = 0.f;
    this->range = 0.f;
    this->delayMax = 0.f;
    this->delayRandom = 0.f;
    this->criticalChance = 0.f;
    this->lifesteal = 0.f;
    this->scale = 0.f;
    this->specialEffectContinuousLoop = 0.f;
    this->damageType = 1;
    this->specialEffectTexture = "";
    this->specialEffectTextureDelay = "";
    this->specialEffectContinuousTexture = "";
    this->specialEffectContinuousPosition = "";
    this->soundNameDelay = "";
    this->soundNameContinuous = "";
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->intervalDamage = 0.f;
    this->rangeMinimum = 0.f;
    this->rangeRandomAngle = -1.f;
    this->specialEffectPosDuration = 0.f;
    this->specialEffectPosTexture = "";
    this->rangeRandom = false;
    this->stopMovement = false;
    this->useSpecialEffect = true;
    this->heal = false;
    this->markOnly = false;
    this->abilityAlly = false;
    this->buffTargetRules = true;
    this->continuous = false;
    this->maxRange = false;
    this->sfxBehind = false;
    this->specialEffectAngle = false;
    this->singleTarget = false;
    this->movePosition = false;
    this->teleportUser = false;
    this->abilityCastDamageOnly = false;
    this->duration = 0.f;
    this->specialEffectContinuousDistance = 0.f;
    this->specialEffectContinuousDistanceMinimum = 0.f;
    this->rgbaSpecialEffect = sf::Color(255, 255, 255, 255);
    this->rgbaSpecialEffectDelay = sf::Color(255, 255, 255, 255);
    this->delayCircleModelColor = sf::Color(255, 255, 255, 255);
    this->delayCircleModelSize = sf::Vector2f(0.f, 0.f);
    this->circleModelColor = sf::Color(255, 255, 255, 255);
    this->circleModelSize = sf::Vector2f(0.f, 0.f);
    this->specialEffectContinuousRandom = false;
    this->useCollideModel = true;
    this->blockCooldownWhileActive = false;

    this->particlesContinuous.color = sf::Color(255, 255, 255, 0);
    this->particlesContinuous.count = 6;
    this->particlesContinuous.duration = 1.f;
    this->particlesContinuous.size = 25;
    this->particlesContinuous.speed = 3.f;
    this->particlesContinuous.particleAlphaReduction = 2;
    this->particlesContinuous.particleScaleReduction = 0.02f;
    this->particlesContinuous.rotation = 18.f;

    this->particlesCast.color = sf::Color(255, 255, 255, 0);
    this->particlesCast.count = 6;
    this->particlesCast.duration = 1.f;
    this->particlesCast.size = 25;
    this->particlesCast.speed = 3.f;
    this->particlesCast.particleAlphaReduction = 2;
    this->particlesCast.particleScaleReduction = 0.02f;
    this->particlesCast.rotation = 18.f;

    this->delayList.clear();
    this->abilitiesPosCast.clear();
}

SkillAoeDamage::~SkillAoeDamage()
{
    this->manager->log->append("Destroying SkillAoeDamage - delayList.");

    for (auto &delay : this->delayList)
        delete delay;
    this->delayList.clear();
    this->abilitiesPosCast.clear();

    this->manager->log->append("Destroyed skillAoeDamage.");
}

std::string SkillAoeDamage::getField(std::string fieldName)
{

    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage"), 0, true, this->manager);
    if (fieldName == "interval-damage")
        return TextLib::floatToString(this->intervalDamage, 2);
    if (fieldName == "duration")
        return TextLib::floatToString(this->duration + this->getAttributesValue("duration"), 2);
    if (fieldName == "range")
        return boost::lexical_cast<std::string>(this->range);
    if (fieldName == "delay")
        return TextLib::floatToString(this->delayMax, 2);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "lifesteal")
        return TextLib::floatToString(this->lifesteal, 2);
    if (fieldName == "area")
        return boost::lexical_cast<std::string>(this->area);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->criticalChance);

    return AbilityActive::getField(fieldName);

}

bool SkillAoeDamage::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->specialEffectTextureDelay = Json::getString(jsonFile.value("special-effect-texture-delay", ""));
    this->specialEffectContinuousTexture = Json::getString(jsonFile.value("special-effect-continuous-texture", ""));
    this->specialEffectPosTexture = Json::getString(jsonFile.value("special-effect-pos-texture", ""));
    this->specialEffectContinuousPosition = Json::getString(jsonFile.value("special-effect-continuous-position", ""));
    this->useSpecialEffect = (this->specialEffectTexture != "none");

    this->scale = jsonFile.value("scale", 1.f);
    this->damage = jsonFile.value("damage", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->area = jsonFile.value("area", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->range = jsonFile.value("range", 0.f);
    this->delayMax = jsonFile.value("delay", 0.f);
    this->delayRandom = jsonFile.value("delay-random", 0.f);
    this->cooldownReduction = jsonFile.value("cooldown-reduction", 0.f);
    this->duration = jsonFile.value("duration", 0.f);
    this->intervalDamage = jsonFile.value("interval-damage", 0.25f);
    this->specialEffectContinuousLoop = jsonFile.value("special-effect-continuous-loop", 0.f);
    this->specialEffectContinuousDistance = jsonFile.value("special-effect-continuous-distance", 0.f);
    this->specialEffectContinuousDistanceMinimum = jsonFile.value("special-effect-continuous-distance-minimum", this->specialEffectContinuousDistance);
    this->specialEffectPosDuration = jsonFile.value("special-effect-pos-duration", 0.f);
    this->damageType = jsonFile.value("damage-type", 1);
    this->sfxBehind = (jsonFile.value("sfx-behind", false));
    this->maxRange = (jsonFile.value("max-range", false));
    this->heal = (jsonFile.value("heal", false));
    this->markOnly = (jsonFile.value("mark-only", false));
    this->abilityAlly = (jsonFile.value("ability-ally", false));
    this->buffTargetRules = (jsonFile.value("buff-target-rules", true));
    this->continuous = (jsonFile.value("continuous", false));
    this->specialEffectAngle = (jsonFile.value("special-effect-angle", false));
    this->specialEffectContinuousRandom = (jsonFile.value("special-effect-continuous-random", false));
    this->soundName = Json::getString(jsonFile.value("sound-name",""));
    this->soundNameDelay = Json::getString(jsonFile.value("sound-name-delay", ""));
    this->soundNameContinuous = Json::getString(jsonFile.value("sound-name-continuous", ""));
    this->rangeMinimum = jsonFile.value("range-minimum", 0.f);
    this->rangeRandomAngle = jsonFile.value("range-random-angle", -1.f);
    this->rangeRandom = jsonFile.value("range-random", false);
    this->useCollideModel = jsonFile.value("use-collide-model", true); 
    this->blockCooldownWhileActive = jsonFile.value("block-cooldown-while-active", false);
    this->singleTarget = (jsonFile.value("single-target", false));
    this->movePosition = (jsonFile.value("move-position", false));
    this->teleportUser = (jsonFile.value("teleport-user", false));
    this->abilityCastDamageOnly = (jsonFile.value("ability-cast-damage-only", false));

    if (jsonFile["particles-continuous"].size() > 0)
    {
        this->particlesContinuous.color = sf::Color(jsonFile["particles-continuous"].value("red", 255),
                                                    jsonFile["particles-continuous"].value("green", 255),
                                                    jsonFile["particles-continuous"].value("blue", 255),
                                                    jsonFile["particles-continuous"].value("alpha", 0));
        
        this->particlesContinuous.count = jsonFile["particles-continuous"].value("count", 6);
        this->particlesContinuous.duration = jsonFile["particles-continuous"].value("duration", 1.0f);
        this->particlesContinuous.size = jsonFile["particles-continuous"].value("size", 25.f);
        this->particlesContinuous.speed = jsonFile["particles-continuous"].value("speed", 3.f);
        this->particlesContinuous.particleAlphaReduction = jsonFile["particles-continuous"].value("particle-alpha-reduction", 2);
    }

    if (jsonFile["particles-cast"].size() > 0)
    {
        this->particlesCast.color = sf::Color(jsonFile["particles-cast"].value("red", 255),
                                              jsonFile["particles-cast"].value("green", 255),
                                              jsonFile["particles-cast"].value("blue", 255),
                                              jsonFile["particles-cast"].value("alpha", 0));
        
        this->particlesCast.count = jsonFile["particles-cast"].value("count", 6);
        this->particlesCast.duration = jsonFile["particles-cast"].value("duration", 1.0f);
        this->particlesCast.size = jsonFile["particles-cast"].value("size", 25.f);
        this->particlesCast.speed = jsonFile["particles-cast"].value("speed", 3.f);
    }

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities-pos-cast"].size(); fieldIndex++)
        this->abilitiesPosCast.push_back(jsonFile["abilities-pos-cast"][fieldIndex].value("value", ""));

    if (jsonFile["delay-circle-model-size"].size() == 2)
        this->delayCircleModelSize = sf::Vector2f(jsonFile["delay-circle-model-size"][0].value("x", 0.f),
                                                  jsonFile["delay-circle-model-size"][1].value("y", 0.f));

    if (jsonFile["circle-model-size"].size() == 2)
        this->circleModelSize = sf::Vector2f(jsonFile["circle-model-size"][0].value("x", 0.f),
                                             jsonFile["circle-model-size"][1].value("y", 0.f));

    if (jsonFile["rgba-special-effect"].size() == 4)
        this->rgbaSpecialEffect = sf::Color(jsonFile["rgba-special-effect"][0].value("red", 255),
                                            jsonFile["rgba-special-effect"][1].value("green", 255),
                                            jsonFile["rgba-special-effect"][2].value("blue", 255),
                                            jsonFile["rgba-special-effect"][3].value("alpha", 255));

    if (jsonFile["rgba-special-effect-delay"].size() == 4)
        this->rgbaSpecialEffectDelay = sf::Color(jsonFile["rgba-special-effect-delay"][0].value("red", 255),
                                                 jsonFile["rgba-special-effect-delay"][1].value("green", 255),
                                                 jsonFile["rgba-special-effect-delay"][2].value("blue", 255),
                                                 jsonFile["rgba-special-effect-delay"][3].value("alpha", 255));

    if (jsonFile["rgba-delay-circle-model"].size() == 4)
        this->delayCircleModelColor = sf::Color(jsonFile["rgba-delay-circle-model"][0].value("red", 255),
                                                jsonFile["rgba-delay-circle-model"][1].value("green", 255),
                                                jsonFile["rgba-delay-circle-model"][2].value("blue", 255),
                                                jsonFile["rgba-delay-circle-model"][3].value("alpha", 255));


    if (jsonFile["rgba-circle-model"].size() == 4)
        this->circleModelColor = sf::Color(jsonFile["rgba-circle-model"][0].value("red", 255),
                                           jsonFile["rgba-circle-model"][1].value("green", 255),
                                           jsonFile["rgba-circle-model"][2].value("blue", 255),
                                           jsonFile["rgba-circle-model"][3].value("alpha", 255));

    return true;
}

bool SkillAoeDamage::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        if (this->rangeRandom)
            this->positionEnd = MathLib::getPointRandom(this->unit->model->getPosition(PositionRegion::prCenter),
                this->range, this->rangeMinimum, this->rangeRandomAngle, this->unit->movement->getAngle());
        else if (this->maxRange)
            this->positionEnd = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter),
                MathLib::getAngle(this->unit->model->getPosition(PositionRegion::prCenter), this->positionEnd), this->range);
        else if (this->rangeMinimum > 0.f)
            this->positionEnd = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter),
                                                  MathLib::getAngle(this->unit->model->getPosition(PositionRegion::prCenter), this->positionEnd), this->rangeMinimum);
        else
            this->positionEnd = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                       this->positionEnd,
                                                                       this->range,
                                                                       true);

        if (this->delayMax > 0.f || this->continuous)
        {
            this->manager->playSound(this->soundNameDelay);
            float delayRandomValue = MathLib::getRandomNumberFloat(0.f, this->delayRandom);
            SkillAoeDamageDelay *delay = new SkillAoeDamageDelay;
            delay->delay = this->delayMax + delayRandomValue;
            delay->position = this->positionEnd;
            this->delayList.emplace_back(delay);

            if (this->specialEffectTextureDelay != "")
            {
                SpecialEffect *specialEffect = new SpecialEffect(this->manager);
                specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                specialEffect->load(this->specialEffectTextureDelay, delay->position);
                this->manager->addSpecialEffect(*specialEffect);
                specialEffect->model->sprite->setScale(this->scale, this->scale);
                specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2.f,
                                                   -specialEffect->model->sprite->getGlobalBounds().height / 2.f);
                specialEffect->limitedTime = true;
                specialEffect->timeLimitMax = specialEffect->model->getAnimationTime("stand") > 0.f ? specialEffect->model->getAnimationTime("stand") : this->delayMax + delayRandomValue;
                specialEffect->model->colorChangeTrigger(this->rgbaSpecialEffectDelay);

                if (this->specialEffectAngle)
                    specialEffect->angle = MathLib::getAngle(this->positionBegin, this->positionEnd);
            }

            if (this->delayCircleModelSize.x > 0.f)
            {
                SpecialEffect *specialEffect = new SpecialEffect(this->manager, true, true, SpecialEffectType::setShape);
                specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                specialEffect->shape = new sf::CircleShape(1.f);
                specialEffect->shape->setFillColor(this->delayCircleModelColor);
                specialEffect->shape->setPosition(delay->position);
                specialEffect->shape->setOrigin(this->delayCircleModelSize.x / 2.f,
                                                this->delayCircleModelSize.x / 2.f);
                specialEffect->limitedTime = true;
                specialEffect->timeLimitMax = this->delayMax + delayRandomValue + 0.25f;
                specialEffect->growth = true;
                specialEffect->growthSize = this->delayCircleModelSize;
                specialEffect->growthTime = this->delayMax + delayRandomValue;
                this->manager->addSpecialEffect(*specialEffect);
            }
        }
        else
            this->activate(this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                  this->positionEnd,
                                                                  this->range,
                                                                  true));
    }

    if (this->delayMax > 0.f || this->continuous)
    {
        std::list<SkillAoeDamageDelay*> listDelay;
        listDelay.clear();

        for (auto &delay : this->delayList)
        {
            if (delay->active)
            {
                delay->delay -= timer;
                if (delay->delay <= 0.f)
                {
                    delay->delay -= timer;
                    delay->active = false;
                    this->activate(delay->position, delay);
                    if (!this->continuous)
                        listDelay.emplace_back(delay);
                }               
            }
            else if (this->continuous)
            {
                if (this->blockCooldownWhileActive)
                    this->cooldownTime = 0.f;

                delay->duration += timer;
                this->sessionUpdate(delay, timer);
                if (delay->duration >= this->duration + this->getAttributesValue("duration"))
                    listDelay.emplace_back(delay);
            }
        }

        for (auto &delay : listDelay)
        {
            this->delayList.remove(delay);
            delete delay;
        }

        listDelay.clear();
    }

    return true;
}

bool SkillAoeDamage::sessionUpdate(SkillAoeDamageDelay* session, float timer)
{
    session->intervalDamage += timer;

    if (session->intervalDamage >= this->intervalDamage)
    {
        session->intervalDamage = 0.f;
        this->manager->playSound(this->soundNameContinuous);
        this->triggerEffect(session->position, session->specialEffect);
    }

    if (this->specialEffectContinuousLoop <= 0.f || this->specialEffectContinuousTexture == "")
        return true;

    session->intervalSfx += timer;

    if (session->intervalSfx >= this->specialEffectContinuousLoop)
    {
        session->intervalSfx = 0.f;
        sf::Vector2f position = session->position;
        if (this->specialEffectContinuousRandom)
            position = MathLib::getPointRandom(position, this->area / 2.f, MathLib::getRandomNumber(this->specialEffectContinuousDistanceMinimum, this->specialEffectContinuousDistance));

        SpecialEffect* specialEffect = nullptr;
        specialEffect = new SpecialEffect(this->manager);
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->load(this->specialEffectContinuousTexture, position);
        specialEffect->behind = this->sfxBehind;
        this->manager->addSpecialEffect(*specialEffect);
        specialEffect->model->sprite->setScale(this->scale, this->scale);

        if (this->specialEffectContinuousPosition == "")
            specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2,
                                               -specialEffect->model->sprite->getGlobalBounds().height / 2);
        else if (this->specialEffectContinuousPosition == "top")
            specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2.f,
                                               -specialEffect->model->sprite->getGlobalBounds().height);
        else if (this->specialEffectContinuousPosition == "bottom")
            specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2.f,
                                               specialEffect->model->sprite->getGlobalBounds().height);
        
        specialEffect->limitedTime = true;
        specialEffect->deathAllowed = true;
        specialEffect->checkDeathAnimation();
        specialEffect->model->colorChangeTrigger(this->rgbaSpecialEffect);

        if (this->particlesContinuous.color.a > 0)
            specialEffect->model->generateParticles(PositionRegion::prCenter,
                                                    false,
                                                    this->particlesContinuous.color,
                                                    this->particlesContinuous.count,
                                                    this->particlesContinuous.duration,
                                                    this->particlesContinuous.size, 
                                                    this->particlesContinuous.particleAlphaReduction, 
                                                    this->particlesContinuous.particleScaleReduction, 
                                                    this->particlesContinuous.rotation, 
                                                    this->particlesContinuous.speed);
    }

    return true;
}

bool SkillAoeDamage::activate(sf::Vector2f position, SkillAoeDamageDelay* session)
{
    this->manager->playSound(this->soundName);
    this->lastPosition = position;

    if (this->specialEffectPosTexture != "")
    {
        float durationPos = this->specialEffectPosDuration;

        if (this->specialEffectPosDuration <= 0.f)
            durationPos = this->duration + this->getAttributesValue("duration");

        SpecialEffect* specialEffectPos = sfxlib::add(this->manager,
                                                      this->specialEffectPosTexture,
                                                      "",
                                                      position,
                                                      "",
                                                      0.f,
                                                      1.f,
                                                      durationPos,
                                                      this->sfxBehind,
                                                      false,
                                                      nullptr,
                                                      true,
                                                      true,
                                                      true,
                                                      "",
                                                      true);

        if (specialEffectPos != nullptr)
        {
            if (this->particlesCast.color.a > 0 && this->specialEffectTexture == "")
                specialEffectPos->model->generateParticles(PositionRegion::prCenter,
                                                           false,
                                                           this->particlesCast.color,
                                                           this->particlesCast.count,
                                                           this->particlesCast.duration,
                                                           this->particlesCast.size,
                                                           this->particlesCast.particleAlphaReduction,
                                                           this->particlesCast.particleScaleReduction,
                                                           this->particlesCast.rotation,
                                                           this->particlesCast.speed);

            specialEffectPos->model->sprite->setOrigin(sf::Vector2f(specialEffectPos->model->sprite->getGlobalBounds().width * 0.5f,
                                                                    specialEffectPos->model->sprite->getGlobalBounds().height * 0.5f));

            specialEffectPos->model->sprite->setPosition(position);
        }   

        specialEffectPos = nullptr;
    }
   
    SpecialEffect *specialEffect = nullptr;

    if (this->useSpecialEffect && this->specialEffectTexture != "")
    {
        specialEffect = new SpecialEffect(this->manager);
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->load(this->specialEffectTexture, position);
        specialEffect->behind = this->sfxBehind;
        this->manager->addSpecialEffect(*specialEffect);
        specialEffect->model->sprite->setScale(this->scale, this->scale);
        specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2,
                                           -specialEffect->model->sprite->getGlobalBounds().height / 2);
        specialEffect->limitedTime = true;
        specialEffect->model->colorChangeTrigger(this->rgbaSpecialEffect);
        if (this->continuous && this->duration + this->getAttributesValue("duration") > 0.f)
            specialEffect->timeLimitMax = this->duration + this->getAttributesValue("duration");

        if (session)
            session->specialEffect = specialEffect; 

        if (this->particlesCast.color.a > 0)
            specialEffect->model->generateParticles(PositionRegion::prCenter,
                                                    false,
                                                    this->particlesCast.color,
                                                    this->particlesCast.count,
                                                    this->particlesCast.duration,
                                                    this->particlesCast.size);

        this->manager->environmentsDestroy(specialEffect->model->sprite->getGlobalBounds());

        if (this->specialEffectAngle)
            specialEffect->angle = MathLib::getAngle(this->positionBegin, this->positionEnd);
    }

    if (this->circleModelSize.x > 0.f)
    {
        SpecialEffect* specialEffect = new SpecialEffect(this->manager, true, true, SpecialEffectType::setShape);
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->shape = new sf::CircleShape(this->circleModelSize.x);
        specialEffect->shape->setFillColor(this->circleModelColor);
        specialEffect->shape->setPosition(position);
        specialEffect->shape->move(-this->circleModelSize.x, -this->circleModelSize.x);
        specialEffect->limitedTime = true;
        specialEffect->timeLimitMax = this->duration + this->getAttributesValue("duration") + 0.10f;
        this->manager->addSpecialEffect(*specialEffect);
    }

    for (auto& posCast : this->abilitiesPosCast)
        for (auto& abilityIndex : this->abilities)
            if (posCast == abilityIndex->getName())
            {
                if (this->abilityCastDamageOnly)
                {
                    bool collided = false;
                    bool unitFound = false;
                    for (auto& unitIndex : this->manager->units)
                    {
                        if (this->specialEffectTexture != "" && specialEffect != nullptr && specialEffect->active && this->useCollideModel)
                            collided = specialEffect->model->sprite->getGlobalBounds().intersects(unitIndex->model->sprite->getGlobalBounds());
                        else
                            collided = this->unit->movement->getDistance(position, unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->area;

                        if (collided)
                            if (unitIndex->owner == this->unit->owner && this->heal)
                            {
                                unitFound = true;
                                break;
                            }
                            else if (unitIndex->owner != this->unit->owner)
                            {
                                unitFound = true;
                                break;
                            }
                    }

                    if (!unitFound)
                        break;
                }
                abilityIndex->cast(this->unit->stats->energy,
                                   this->unit->model->getPosition(PositionRegion::prCenter),
                                   position);  
                break;
            }

    if (this->markOnly)
        return true;

    this->triggerEffect(position, specialEffect);

    return true;
}

bool SkillAoeDamage::triggerEffect(sf::Vector2f position, SpecialEffect* specialEffect)
{
    std::list<Unit*> unitList = this->manager->units;

    if (this->singleTarget)
    {
        if (this->movePosition)
            position = this->lastPosition;

        if (this->teleportUser)
            this->unit->model->sprite->setPosition(sf::Vector2f(position.x - this->unit->model->sprite->getGlobalBounds().width / 2.f,
                                                                position.y - this->unit->model->sprite->getGlobalBounds().height / 2.f));
        std::vector<Unit*> unitListSelect = {};
        unitList.clear();
        for (auto& unit : this->manager->units)
        {
            if (!unit->alive)
                continue;

            bool collided = false;

            if (this->specialEffectTexture != "" && specialEffect != nullptr && specialEffect->active && this->useCollideModel)
                collided = specialEffect->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds());
            else
                collided = this->unit->movement->getDistance(position, unit->model->getPosition(PositionRegion::prCenter)) <= this->area;

            if (unit->alive && collided)
            {
                if (unit->owner == this->unit->owner && this->heal)
                    unitListSelect.push_back(unit);
                else if (unit->owner != this->unit->owner)
                    unitListSelect.push_back(unit);
            }
                
        }

        if (unitListSelect.size() > 0)
        {
            Unit* selectedUnit = unitListSelect.at(MathLib::getRandomNumberList(unitListSelect.size()));
            unitList.push_back(selectedUnit);
            this->lastPosition = selectedUnit->model->getPosition();
        }
    }

    for (auto& unit : unitList)
    {
        if (!unit->alive)
            continue;

        bool collided = false;

        if (this->specialEffectTexture != "" && specialEffect != nullptr && specialEffect->active && this->useCollideModel)
            collided = specialEffect->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds());
        else
            collided = this->unit->movement->getDistance(position, unit->model->getPosition(PositionRegion::prCenter)) <= this->area;

        if (unit->alive && collided)
        {
            bool unitFound = false;
            if (unit->owner == this->unit->owner && this->heal)
            {
                unitFound = true;

                this->generateParticles(unit);

                Damage::heal(manager,
                             this->damage + this->getAttributesValue("damage"),
                             unit->model->getPosition(PositionRegion::prTop),
                             unit->getId(),
                             unit);

                if (unitFound || (!unitFound && this->abilityAlly && unit->owner == this->unit->owner))
                    for (auto& debuffIndex : this->buffs)
                        debuffIndex->addSession(unit, this->buffTargetRules, nullptr, position);
            }
            else if (unit->owner != this->unit->owner)
            {
                unitFound = true;

                if (!this->heal)
                {
                    this->manager->shakeCameraSet(this->cameraShakeDamage);

                    Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

                    Damage::dealDamage(manager,
                        *unit,
                        *this->unit,
                        damageType,
                        this->lifesteal,
                        this->damage + this->getAttributesValue("damage"),
                        this->efficiency,
                        unit->model->getPosition(PositionRegion::prTop),
                        this->unit->model->getPosition(PositionRegion::prTop),
                        unit->getId(),
                        this->criticalChance,
                        false, 
                        "", 
                        false, 
                        false,
                        this->weaponDamage);

                    this->generateParticles(unit);

                    for (auto& abilityIndex : this->abilities)
                    {
                        bool abilityFound = false;
                        for (auto& posCast : this->abilitiesPosCast)
                            if (posCast == abilityIndex->getName())
                            {
                                abilityFound = true;
                                break;
                            }
                        if (abilityFound)
                            continue;

                        AbilityMemoryData* memoryDataTemp = new AbilityMemoryData;
                        memoryDataTemp->target = unit;
                        abilityIndex->memoryData = memoryDataTemp;

                        abilityIndex->cast(this->unit->stats->energy,
                            this->unit->model->getPosition(PositionRegion::prCenter),
                            unit->model->getPosition(PositionRegion::prCenter));
                    }

                    if (unitFound || (!unitFound && this->abilityAlly && unit->owner == this->unit->owner))
                        for (auto& debuffIndex : this->buffs)
                            debuffIndex->addSession(unit, this->buffTargetRules, nullptr, position);
                }
            }
        }
    }

    return true;
}