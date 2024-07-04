#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <list>

#pragma once 

#ifndef WEATHER_HPP
#define WEATHER_HPP

enum class WeatherShapeType {wstRectangle, wstCircle};
enum class WeatherEffectType {wetFlash};

struct WeatherShape
{
    sf::Shape* shape;
    sf::Vector2f position;
};

struct WeatherEffect
{
    sf::Shape* shape;
    WeatherEffectType type;
    sf::Color color;
    std::string soundname;
    float cooldownMax;
    float cooldownTime;
    float durationMax;
    float durationTime;
};

class Manager;

class Weather
{
    public:

        Manager* manager;
        sf::Music ambience;
        sf::FloatRect size;
        std::list<WeatherShape> shapeList;
        std::list<WeatherEffect> effectList;
        sf::Color color;
        sf::Vector2u windowSize;
        sf::Vector2f direction;
        sf::Vector2f startPoint;
        sf::Vector2f variation;
        WeatherShapeType shape;
        float speed;
        float chance;
        int frequency;
        bool active;
        bool recycle;
        bool sound;
        bool useSound;

        float elapsedTime;
        
        Weather(std::string name, float chance, Manager *manager);
        ~Weather();
        
        bool update(float timer);

};

#endif

