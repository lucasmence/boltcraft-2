#include "../object/object.hpp"
#include "../model/model.hpp"
#include "../movement/movement.hpp"

#pragma once

#ifndef SPECIALEFFECT_HPP
#define SPECIALEFFECT_HPP

enum class SpecialEffectType {setModel, setShape};
enum class SpecialEffectRegion {serCenter, serDefault, serCenterOrigin};
enum class SpecialEffectProperty {sepNone, sepCombat, sepParticles, sepSlider};

class Manager;

class Unit;

class SpecialEffect: public Object
{
    public:
        SpecialEffectType type;
        SpecialEffectProperty propertyType;
        Manager *manager;
        Model *model;
        Unit *target;
        Movement *movement;
        bool fade;
        bool simpleFade;
        bool limitedTime;
        bool active;
        bool useTarget;
        bool behind;
        bool deathAllowed;
        bool deathAnimation;
        bool deathTriggered;
        bool isBeam;
        bool beamAngleCalculated;
        bool hudCanvas;
        bool autoScale;
        bool growth;
        bool busy;
        bool textureRepeat;
        bool mimicTarget;
        bool hudBinded;
        float growthTime;
        float timeLimitMax;
        float timeLimit;
        float timeLimitMaxDeath;
        float scale;
        float angle;
        float fadeSpeed;
        float fadeTime;
        float originalScale;
        std::string animation;
        std::string position;
        Unit* unitBegin;
        Unit* unitEnd;
        sf::Vector2f positionBegin;
        sf::Vector2f positionEnd;
        sf::Vector2f growthSize;
        sf::Shape *shape;
        SpecialEffectRegion region;
        candle::RadialLight light;

        SpecialEffect(Manager *manager, 
                      bool limitedTime = false, 
                      bool deathAllowed = true, 
                      SpecialEffectType type = SpecialEffectType::setModel, 
                      SpecialEffectRegion region = SpecialEffectRegion::serCenter);
        ~SpecialEffect();
        bool load(std::string texturename, sf::Vector2f position);
        bool update(float timer);
        bool updateModel(float timer);
        bool updateShape(float timer);
        bool setAngle(float angle);
        bool setTarget(Unit *unit);
        bool checkDeathAnimation();
        bool updateDeathLimitTimeMax();
        bool movePoint(sf::Vector2f position, float speed);
        bool moveShape();
        sf::Vector2f getPosition(PositionRegion positionRegion);
};

#endif


