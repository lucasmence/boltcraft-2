#include "skillBeam.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../library/sfxLib.hpp"
#include "../../combat/damage.hpp"
#include "../../external/SimpleCollisionDetection/Collision.h"
#include <math.h>
#define M_PI 3.14159265358979323846

SkillBeamSession::SkillBeamSession()
{
    this->collidedUnits.clear();
    this->range = 0.f;
    this->active = true;
    this->angle = 0.f;
    this->delayTime = 0.f;
    this->particlesDelayFrequency = 0.f;
    this->rangePoint = sf::Vector2f(0.f, 0.f);
    this->speed = sf::Vector2f(0.f, 0.f);
    this->initialPosition = sf::Vector2f(0.f, 0.f);
    this->sfx = nullptr;
}

SkillBeamSession::~SkillBeamSession()
{
    this->collidedUnits.clear();
}

SkillBeam::SkillBeam()
{
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->damage = 0.f;
    this->damageType = 1;
    this->rangeMax = 0.f;
    this->scale = 1.f;
    this->beamList.clear();
    this->beamColor = sf::Color(255,255,255,255);
    this->delayModelColor = sf::Color(255, 255, 255, 0);
    this->delayTimeMax = 0.f;
    this->angle = 0.f;
    this->criticalChance = 0;
    this->lifesteal = 0.f;
    this->sfxDamageScale = 1.f;
    this->cameraShakeBeam = 0.f;
    this->delayModelSize = sf::Vector2f(0.f, 0.f);
    this->propCollide = true;
    this->environmentDestroy = false;
    this->unitCollide = false;
    this->textureSfxLanding = "";
    this->textureSfxDamage = "";

    this->particlesDelayFrequency = 0.f;

    this->particlesCast.color = sf::Color(255, 255, 255, 0);
    this->particlesCast.count = 6;
    this->particlesCast.duration = 1.f;
    this->particlesCast.size = 25;

    this->particlesDelay.color = sf::Color(255, 255, 255, 0);
    this->particlesDelay.count = 6;
    this->particlesDelay.duration = 1.f;
    this->particlesDelay.size = 25;
}

SkillBeam::~SkillBeam()
{
    this->manager->log->append("Destroying skillBeam...");

    for (auto &beamSession : this->beamList)
        delete beamSession;
    this->beamList.clear();
}

std::string SkillBeam::getField(std::string fieldName)
{

    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage"), 0, true, this->manager);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->criticalChance);
    if (fieldName == "lifesteal")
        return boost::lexical_cast<std::string>(this->lifesteal);
    if (fieldName == "range")
        return boost::lexical_cast<std::string>(this->rangeMax);
    if (fieldName == "delay")
        return TextLib::floatToString(this->delayTimeMax, 2);

    return AbilityActive::getField(fieldName);

}

bool SkillBeam::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->damage = jsonFile.value("damage", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->rangeMax = jsonFile.value("range", 0.f);
    this->scale = jsonFile.value("scale", 1.f);
    this->damageType = jsonFile.value("damage-type", 1);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->soundNameCast = Json::getString(jsonFile.value("sound-name-cast", ""));
    this->angle = jsonFile.value("angle", true);
    this->delayTimeMax = jsonFile.value("delay", 0.f);
    this->cameraShakeBeam = jsonFile.value("camera-shake-beam", 0.f);
    this->propCollide = jsonFile.value("prop-collide", true);
    this->unitCollide = jsonFile.value("unit-collide", false);
    this->environmentDestroy = jsonFile.value("environment-destroy", false);
    this->textureSfxLanding = Json::getString(jsonFile.value("sfx-landing", ""));
    this->textureSfxDamage = Json::getString(jsonFile.value("sfx-damage", ""));
    this->sfxDamageScale = jsonFile.value("sfx-damage-scale", 1.f);

    std::string field = "beam-rgba";
    if (jsonFile[field].size() == 4)
    {
        this->beamColor = sf::Color(jsonFile[field][0].value("red", 255),
                                    jsonFile[field][1].value("green", 255),
                                    jsonFile[field][2].value("blue", 255),
                                    jsonFile[field][3].value("alpha", 255));
    }

    field = "rgba-delay-model";
    if (jsonFile[field].size() == 4)
        this->delayModelColor = sf::Color(jsonFile[field][0].value("red", 255),
                                          jsonFile[field][1].value("green", 255),
                                          jsonFile[field][2].value("blue", 255),
                                          jsonFile[field][3].value("alpha", 255));

    field = "size-delay-model";
    if (jsonFile[field].size() == 2)
        this->delayModelSize = sf::Vector2f(jsonFile[field][0].value("width", 0.f), jsonFile[field][1].value("height", 0.f));

    if (jsonFile["particles-cast"].size() > 0)
    {
        this->particlesCast.color = sf::Color(jsonFile["particles-cast"].value("red", 255),
                                              jsonFile["particles-cast"].value("green", 255),
                                              jsonFile["particles-cast"].value("blue", 255),
                                              jsonFile["particles-cast"].value("alpha", 0));
        
        this->particlesCast.count = jsonFile["particles-cast"].value("count", 6);
        this->particlesCast.duration = jsonFile["particles-cast"].value("duration", 1.0f);
        this->particlesCast.size = jsonFile["particles-cast"].value("size", 25.f);
    }

    if (jsonFile["particles-delay"].size() > 0)
    {
        this->particlesCast.color = sf::Color(jsonFile["particles-delay"].value("red", 255),
                                              jsonFile["particles-delay"].value("green", 255),
                                              jsonFile["particles-delay"].value("blue", 255),
                                              jsonFile["particles-delay"].value("alpha", 0));
        
        this->particlesCast.count = jsonFile["particles-delay"].value("count", 6);
        this->particlesCast.duration = jsonFile["particles-delay"].value("duration", 1.0f);
        this->particlesCast.size = jsonFile["particles-delay"].value("size", 25.f);
    }

    this->particlesDelayFrequency = jsonFile.value("particles-delay-frequency", 0.f);

    return true;
}

float SkillBeam::calculateRange(SkillBeamSession* beam)
{
    float range = this->rangeMax;

    if (beam->sfx)
    {
        if (this->propCollide)
            for (auto& prop : this->manager->props)
                if (Collision::PixelPerfectTestModel(*beam->sfx->model, *prop->model))
                {
                    float distance = MathLib::getDistance(beam->sfx->model->getPosition(PositionRegion::prCenter), prop->model->getPosition(PositionRegion::prCenter));
                    if (distance < range)
                        range = distance;
                }
        if (this->unitCollide)
            for (auto& unit : this->manager->units)
                if (unit->owner != this->unit->owner && unit->alive && Collision::PixelPerfectTestModel(*beam->sfx->model, *unit->model))
                {
                    float distance = MathLib::getDistance(beam->sfx->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter)) + MathLib::getSpriteSize(unit->model->sprite->getGlobalBounds()) * 0.5f;
                    if (distance < range)
                        range = distance;
                }
    }
    
    return range;
}

bool SkillBeam::activate(SkillBeamSession* beam)
{
    if (!beam->active)
        return false;

    this->manager->playSound(this->soundName);
    beam->active = false;

    beam->rangePoint.x += beam->speed.x;
    beam->rangePoint.y += beam->speed.y;  

    SpecialEffect* specialEffect = new SpecialEffect(this->manager);
    specialEffect->load(this->specialEffectTexture, beam->rangePoint);
    specialEffect->propertyType = SpecialEffectProperty::sepCombat;
    this->manager->addSpecialEffect(*specialEffect);
    specialEffect->model->sprite->setScale(this->scale, this->scale);

    sf::Vector2f originalDimension(specialEffect->model->sprite->getGlobalBounds().width, specialEffect->model->sprite->getGlobalBounds().height);

    specialEffect->model->sprite->setOrigin(sf::Vector2f(0.f,
                                                         specialEffect->model->sprite->getGlobalBounds().height / 2.f));

    specialEffect->model->sprite->setScale((this->rangeMax / specialEffect->model->sprite->getGlobalBounds().width) *
                                            this->scale,
                                            this->scale);
    specialEffect->model->colorChangeTrigger(this->beamColor);

    specialEffect->limitedTime = true;
    specialEffect->timeLimitMax = specialEffect->model->getAnimationTime("stand");

    if (this->angle)
        specialEffect->setAngle(beam->angle);

    if (this->environmentDestroy)
        this->manager->environmentsDestroy(specialEffect->model);
    beam->sfx = specialEffect;

    this->unit->model->generateParticles(PositionRegion::prCenter,
                                         false,
                                         this->particlesCast.color,
                                         this->particlesCast.count,
                                         this->particlesCast.duration,
                                         this->particlesCast.size);

    float range = this->calculateRange(beam);
    if (range != this->rangeMax)
    {
        specialEffect->model->sprite->setOrigin(sf::Vector2f(0.f, originalDimension.y / 2.f));
        specialEffect->model->sprite->setScale((range / originalDimension.x) * this->scale, this->scale);
    }

    if (this->textureSfxLanding != "")
        sfxlib::add(this->manager,
                    this->textureSfxLanding,
                    "",
                    MathLib::getPoint(this->positionBegin, beam->angle, range),
                    "",
                    0.f,
                    this->scale,
                    0.f,
                    false,
                    false,
                    nullptr,
                    true,
                    true,
                    true);

    this->dealDamage(beam);

    if (!beam->active)
        beam->sfx = nullptr;

    this->manager->shakeCameraSet(this->cameraShakeBeam);

    return true;
}

bool SkillBeam::dealDamage(SkillBeamSession* beam)
{
    if (!beam->sfx)
        return false;

    for (auto& unit : manager->units)
    {
        if (unit->owner != this->unit->owner && unit->alive &&
            Collision::PixelPerfectTestModel(*beam->sfx->model, *unit->model))
        {
            bool damageEnabled = true;
            for (auto index : beam->collidedUnits)
                if (damageEnabled && index == unit->getId())
                    damageEnabled = false;

            if (damageEnabled)
            {
                beam->collidedUnits.emplace_back(unit->getId());

                this->manager->shakeCameraSet(this->cameraShakeDamage);

                Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

                Damage::dealDamage(this->manager,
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

                for (auto& debuffIndex : this->buffs)
                    debuffIndex->addSession(unit);

                if (this->textureSfxDamage != "")
                    sfxlib::add(this->manager,
                                this->textureSfxDamage,
                                "",
                                unit->model->getPosition(PositionRegion::prCenter),
                                "",
                                0.f,
                                this->sfxDamageScale,
                                0.f,
                                false,
                                false,
                                nullptr,
                                true,
                                true,
                                true, 
                                "", 
                                true);

                unit->model->generateParticles(PositionRegion::prCenter,
                                               false,
                                               this->particles.color,
                                               this->particles.count,
                                               this->particles.duration,
                                               this->particles.size);
            }
        }
    }

    return true;
}

bool SkillBeam::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        SkillBeamSession *beam = new SkillBeamSession;
        this->beamList.emplace_back(beam);
        if (this->angle)
            beam->angle = this->unit->movement->calculateAngle(this->positionBegin, this->positionEnd);

        beam->initialPosition = this->positionBegin;

        if (this->delayTimeMax > 0.f && this->delayModelColor.a > 0)
        {
            SpecialEffect* specialEffect = new SpecialEffect(this->manager, true, true, SpecialEffectType::setShape);
            specialEffect->propertyType = SpecialEffectProperty::sepCombat;
            specialEffect->shape = new sf::RectangleShape(sf::Vector2f(1.f, 1.f));
            specialEffect->shape->setFillColor(this->delayModelColor);
            specialEffect->shape->setPosition(beam->initialPosition);

            dynamic_cast<sf::RectangleShape*>(specialEffect->shape)->setSize(sf::Vector2f(this->delayModelSize.x, 1.f));
            dynamic_cast<sf::RectangleShape*>(specialEffect->shape)->setScale(sf::Vector2f(this->rangeMax / this->delayModelSize.x * this->scale,
                                                                                           this->scale));
            specialEffect->shape->setOrigin(sf::Vector2f(0.f, 0.f));

            if (this->angle)
                dynamic_cast<sf::RectangleShape*>(specialEffect->shape)->setRotation(beam->angle *-1);

            specialEffect->limitedTime = true;
            specialEffect->timeLimitMax = this->delayTimeMax;
            specialEffect->growth = true;
            specialEffect->growthSize = sf::Vector2f(0.f, this->delayModelSize.y);
            specialEffect->growthTime = this->delayTimeMax;
            this->manager->addSpecialEffect(*specialEffect);
        }
    }

    std::list<SkillBeamSession*> listBeam;
    listBeam.clear();

    for (auto &beam : this->beamList)
        if (beam->active)
        {
            if (this->delayTimeMax > 0.f && beam->delayTime < this->delayTimeMax)
            {
                beam->particlesDelayFrequency += this->particlesDelayFrequency > 0.f ? timer : 0.f;
                if (beam->particlesDelayFrequency >= this->particlesDelayFrequency)
                {
                    beam->particlesDelayFrequency = 0.f;
                    this->unit->model->generateParticles(PositionRegion::prCenter,
                                                         false,
                                                         this->particlesDelay.color,
                                                         this->particlesDelay.count,
                                                         this->particlesDelay.duration,
                                                         this->particlesDelay.size);
                }
                beam->delayTime += timer;
                continue;
            }

            if (beam->speed.x == 0.f)
            {
                beam->speed.x = 1.f * cos(beam->angle * M_PI / 180 * -1);
                beam->speed.y = 1.f * sin(beam->angle * M_PI / 180 * -1);
                beam->rangePoint = beam->initialPosition;
            }

            this->activate(beam);

            if (!beam->active)
            {
                beam->collidedUnits.clear();
                listBeam.emplace_back(beam);      
            }

        }

    for (auto& beam : listBeam)
    {
        this->beamList.remove(beam);
        delete beam;
    }

    return true;
}
