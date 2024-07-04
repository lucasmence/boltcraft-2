#include "../object/object.hpp"
#include "../model/model.hpp"

#pragma once 

#ifndef SOURCEBAR_HPP
#define SOURCEBAR_HPP

class SourceBar : public Object
{
public:
    Manager* manager;
    sf::RectangleShape* barSource;
    sf::RectangleShape* barBackground;
    sf::RectangleShape* barDelay;
    sf::RectangleShape* barSourceExtra;

    float delayTimeInitialMax;
    float delayTimeMax;
    float delayTime;
    float delayTimeInitial;
    float valueOld;
    float sizeOld;
    float valueExtraOld; 
    float transparencyTimeMax;
    float transparencyTime;
    float value;
    float valueMax;
    bool visible;
    bool delay;

    SourceBar(Manager* manager, sf::Vector2f size, sf::Color color, sf::Color colorExtra = sf::Color(0, 0, 0, 0));
    ~SourceBar();

    bool reset();
    bool copy(SourceBar* sourceBar);
    bool update(float timer, sf::Vector2f position, float value = 0.f, float valueMax = 0.f, float valueExtra = 0.f);
    bool draw();
    bool drawReset();
    bool setTransparency(int alpha, bool add = false);  
    float getPercentage() const;

};

#endif

