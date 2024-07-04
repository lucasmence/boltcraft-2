#include "weather.hpp"
#include "../manager.hpp"
#include "../library/json.hpp"

Weather::Weather(std::string name, float chance, Manager* manager)
{
    this->sound = false;
	this->manager = manager;
    this->shapeList.clear();
    this->effectList.clear();
    this->elapsedTime = 0.f;
    this->useSound = false;

    json file = Json::loadFromFile("data/weather/" + name + ".json");

    this->size = sf::FloatRect(file["size"]["x"].value("min", 0.f), file["size"]["y"].value("min", 0.f), file["size"]["x"].value("max", 0.f), file["size"]["y"].value("max", 0.f));
    this->color = sf::Color(file["color"].value("red", 255.f), file["color"].value("green", 255.f), file["color"].value("blue", 255.f), file["color"].value("alpha", 255.f));
    
    std::string shapeType = Json::getString(file.value("shape", "rectangle"));
    if (shapeType == "rectangle")
        this->shape = WeatherShapeType::wstRectangle;
    else if (shapeType == "circle")
        this->shape = WeatherShapeType::wstCircle;

    this->frequency = file.value("frequency", 10);
    this->speed = file.value("speed", 100.f);
    this->variation = sf::Vector2f(file["variation"].value("x", 0.f), file["variation"].value("y", 0.f));
    this->direction = sf::Vector2f(file["direction"].value("x", 0.f), file["direction"].value("y", 0.f));
    this->startPoint = sf::Vector2f(file["start-point"].value("x", 0.f), file["start-point"].value("y", 0.f));
    this->windowSize = sf::Vector2u(this->manager->resolution.x, this->manager->resolution.y);
    this->chance = chance;
    this->active = ((rand() % 100) < (int)this->chance);
    this->recycle = false;
    this->ambience.setLoop(true);

    for (int fieldIndex = 0; fieldIndex < file["effects"].size(); fieldIndex++)
    {
        std::string effectName = Json::getString(file["effects"][fieldIndex].value("type", ""));
        if (effectName != "")
        {
            WeatherEffect effect;
            if (effectName == "flash")
                effect.type = WeatherEffectType::wetFlash;

            effect.color = sf::Color(file["effects"][fieldIndex]["color"].value("red", 255.f),
                                     file["effects"][fieldIndex]["color"].value("green", 255.f),
                                     file["effects"][fieldIndex]["color"].value("blue", 255.f),
                                     file["effects"][fieldIndex]["color"].value("alpha", 255.f));

            effect.cooldownMax = file["effects"][fieldIndex].value("cooldown", 0.f);
            effect.cooldownTime = 0.f;
            effect.durationMax = file["effects"][fieldIndex].value("duration", 0.f);
            effect.durationTime = 0.f;

            effect.soundname = Json::getString(file["effects"][fieldIndex].value("sound", ""));
            
            switch (effect.type)
            {
                case WeatherEffectType::wetFlash:
                {
                    sf::RectangleShape* shape = new sf::RectangleShape;
                    shape->setSize(this->manager->worldMap->globalSize * 1.5f);
                    shape->setFillColor(effect.color);
                    shape->setPosition(sf::Vector2f(-100.f, -100.f));
                    effect.shape = shape;
                }
            }
            this->effectList.emplace_back(effect);
        }    
    }

    if (this->active)
    {
        std::string soundFilename = Json::getString(file.value("sound", ""));
        if (soundFilename != "" )
        {
            this->useSound = true;
            this->ambience.openFromFile("resources/sounds/" + soundFilename +".wav");
            this->ambience.setVolume(file.value("volume", 100.f));
        } 
    }

    file.clear();
}

Weather::~Weather()
{
    for (auto& shape : this->shapeList)
        delete shape.shape;
    this->shapeList.clear();
    for (auto& effect : this->effectList)
        delete effect.shape;
    this->effectList.clear();
}

bool Weather::update(float timer)
{
    if (this->useSound)
    {
        if (!this->active)
        {
            if (this->ambience.getStatus() != sf::Sound::Stopped)
                this->ambience.stop();

            return false;
        }

        if (this->ambience.getStatus() != sf::Sound::Stopped && !this->sound)
            this->ambience.stop();
        else if (this->ambience.getStatus() == sf::Sound::Stopped && this->sound)
            this->ambience.play();
    }
        
    for (auto& shape : this->shapeList)
    {
        if (this->manager->resolution.x != this->windowSize.x && this->startPoint.x > 0.f)
            shape.position = sf::Vector2f((int)(rand() % (int)this->manager->resolution.x) * this->startPoint.x + shape.position.x * this->direction.x,
                                           shape.position.y * this->direction.y);

        if (this->manager->resolution.y != this->windowSize.y && this->startPoint.y > 0.f)
            shape.position = sf::Vector2f(shape.position.x * this->direction.x,
                                          (int)(rand() % (int)this->manager->resolution.y) * this->startPoint.y + shape.position.y * this->direction.y);

        shape.position = sf::Vector2f(shape.position.x + (this->speed / 100.f) * this->direction.x,
                                      shape.position.y + (this->speed / 100.f) * this->direction.y);
        if (shape.position.y >= this->manager->resolution.y * this->manager->screenScale || shape.position.x >= this->manager->resolution.x * this->manager->screenScale)
        {
            if (!this->recycle) this->recycle = true;
            shape.position = sf::Vector2f(shape.position.x * this->startPoint.x, shape.position.y * this->startPoint.y);
        }
        shape.shape->setPosition(sf::Vector2f(this->manager->viewPosition.x + shape.position.x, 
                                              this->manager->viewPosition.y + shape.position.y));
    }  

    this->windowSize = sf::Vector2u(this->manager->resolution.x, this->manager->resolution.y);

    this->elapsedTime += timer;
    if (this->elapsedTime >= 0.25f && !this->recycle)
    {
        this->elapsedTime = 0.f;

        for (int index = 0; index < frequency / 4.f; index++)
        {
            WeatherShape weatherShape;
            weatherShape.position = sf::Vector2f((((int)(rand() % (int)this->manager->resolution.x * this->manager->screenScale)) * this->startPoint.x) + (int)(rand() % (1+(int)this->variation.x)),
                                                (((int)(rand() % (int)this->manager->resolution.y * this->manager->screenScale)) * this->startPoint.y) + (int)(rand() % (1+(int)this->variation.y)));
            switch (this->shape)
            {
                case WeatherShapeType::wstCircle:
                {
                    sf::CircleShape* shape = new sf::CircleShape;
                    shape->setRadius((int)this->size.left + rand() % (int)this->size.width);
                    shape->setFillColor(this->color);
                    shape->setPosition(weatherShape.position);
                    weatherShape.shape = shape;
                    break;
                }
                case WeatherShapeType::wstRectangle:
                {
                    sf::RectangleShape* shape = new sf::RectangleShape;
                    shape->setSize(sf::Vector2f((int)this->size.left + rand() % (int)this->size.width, 
                                                (int)this->size.top + rand() % (int)this->size.height));
                    shape->setFillColor(this->color);
                    shape->setPosition(weatherShape.position);
                    weatherShape.shape = shape;
                    break;
                }
            }  

            this->shapeList.emplace_back(weatherShape);
        }
    }

    for (auto& effect : this->effectList)
    {
        effect.cooldownTime += timer;
        if (effect.durationTime < effect.durationMax)
            effect.durationTime += timer;
        if (effect.cooldownMax <= effect.cooldownTime)
        {
            if (this->sound)
                this->manager->playSound(effect.soundname);
            effect.cooldownTime = 0.f;
            if (effect.durationTime >= effect.durationMax)
                effect.durationTime = 0.f;
        }   
    }

	return true;
}