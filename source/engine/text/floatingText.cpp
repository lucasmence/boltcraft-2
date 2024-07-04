#include "floatingText.hpp"
#include "../manager.hpp"
#include "../library/constant.hpp"
#include "../library/mathLib.hpp"
#include <boost/lexical_cast.hpp>
#include <math.h>
#include <iostream>

FloatingText::FloatingText(std::string caption,
                           sf::Vector2f position,
                           FloatingTextType type,
                           int ownerId,
                           float originalValue,
                           Manager *manager,
                           bool critical,
                           bool shield,
                           bool useTooltip,
                           bool bounce)
{
    this->manager = manager;
    sf::Text *localText = new sf::Text;
    this->tooltip = nullptr;
    
    if (useTooltip)
    {
        this->tooltip = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->tooltip->setFillColor(sf::Color(100,100,100,200));
    }
        
    this->ownerId = ownerId;
    this->originalValue = originalValue;
    this->text = localText;
    if (caption != "0")
        this->text->setString(TextLib::stringToWideString(caption));
    else
        this->text->setString("");
    this->text->setCharacterSize(manager->fontSizeTextNormal);
    this->type = type;
    this->timespan = bounce ? 1.f : 1.f;
    this->speed = 0.4f * (bounce ? 2.f : 1.f);
    this->speedFade = bounce ? 2.0f : 2.0f;
    this->critical = critical;
    this->shield = shield;
    this->speedBounce = sf::Vector2f(bounce ? MathLib::getRandomNumber(-2.f, 2.f) * this->speed : 0.f, bounce ? MathLib::getRandomNumber(-2.f, 2.f) * this->speed : 0.f);

    switch (type)
    {
        case FloatingTextType::fttDamagePhysical:
        {
            if (critical)
            {
                this->text->setFillColor(sf::Color(255,0,0,255));
                this->text->setString(caption + "!");
                this->text->setCharacterSize(manager->fontSizeTextLarge);
            }
            else
                this->text->setFillColor(sf::Color(255,25,100,255));
            if (shield)
                this->text->setFillColor(sf::Color(255, 50, 150, 255));
            break;
        }
        case FloatingTextType::fttDamageMagical:
        {
            if (critical)
            {
                this->text->setFillColor(sf::Color(255,0,255,255));
                this->text->setString(caption + "!");
                this->text->setCharacterSize(manager->fontSizeTextLarge);
            }
            else 
                this->text->setFillColor(sf::Color(255,25,255,255));
            if (shield)
               this->text->setFillColor(sf::Color(255, 50, 255, 255));
            position = sf::Vector2f(position.x - 10, position.y + 10);
            break;
        }
        case FloatingTextType::fttDamagePure:
        {
            this->text->setFillColor(sf::Color(255,255,255,255));
            this->text->setCharacterSize(manager->fontSizeTextLarge);
            if (shield)
                this->text->setFillColor(sf::Color(155, 155, 155, 255));
            position = sf::Vector2f(position.x + 10, position.y - 10);
            break;
        }
        case FloatingTextType::fttHeal:
        {
            this->text->setFillColor(sf::Color(100,255,100,255));
            break;
        }
        case FloatingTextType::fttShield:
        {
            this->text->setFillColor(sf::Color(75,150,255,255));
            break;
        }
        case FloatingTextType::fttNeutral:
        {
            this->text->setFillColor(sf::Color(255,255,100,255));
            break;
        }
        case FloatingTextType::fttExp:
        {
            this->text->setFillColor(sf::Color(255,100,255,255));
            this->text->setString(L"+ " + TextLib::stringToWideString(caption) + L" " + constant::getFieldW(manager->constantList, "EXPERIENCE", "HUD"));
            position = sf::Vector2f(position.x + 15, position.y - 15);
            break;
        }
        case FloatingTextType::fttPowerUp:
        {
            this->text->setFillColor(sf::Color(0,255,255,255));
            this->text->setCharacterSize(manager->fontSizeVeryLarge);
            break;
        }
        case FloatingTextType::fttEnergy:
        {
            this->text->setFillColor(sf::Color(100,200,255,255));
            break;
        }
        case FloatingTextType::fttGold:
        {
            this->text->setFillColor(sf::Color(255,255,0,255));
            break;
        }
        case FloatingTextType::fttDialog:
        {
            this->text->setFillColor(sf::Color(255,255,255,255));
            this->timespan = 5.f;
            this->speed = 0.1f;
            this->speedFade = 0.5f;
            this->text->setCharacterSize(manager->fontSizeVeryLarge);
            break;
        }
        default:
        {
            this->text->setFillColor(sf::Color::White);
            break;
        }
    }

    if (shield)
    {
        position = sf::Vector2f(position.x + 20, position.y);
        if (critical)
            this->text->setString(L"[" + TextLib::stringToWideString(caption) + L"!]");
        else
            this->text->setString(L"[" + TextLib::stringToWideString(caption) + L"]");
        this->text->setCharacterSize(manager->fontSizeNormal);
    }

    this->originalPosition = position;
    this->text->setPosition(position);

    this->removable = false;
}

FloatingText::~FloatingText()
{
    this->manager = nullptr;
    delete this->text;
    if (this->tooltip != nullptr)
        delete this->tooltip;
}

bool FloatingText::update(float timer)
{

    if (timer >= 0.f)
    {
        this->timespan -= timer;
        this->text->setPosition(this->text->getPosition().x + this->speedBounce.x, this->text->getPosition().y + (this->speedBounce.y > 0.f ? this->speedBounce.y : -this->speed));
        this->text->setColor(sf::Color(
                             this->text->getColor().r,
                             this->text->getColor().g,
                             this->text->getColor().b,
                             this->text->getColor().a - this->speedFade));
        
        if (this->tooltip != nullptr)
        {
            this->tooltip->setSize(sf::Vector2f(this->text->getGlobalBounds().width, this->text->getGlobalBounds().height));
            this->tooltip->setPosition(sf::Vector2f(this->text->getPosition().x, this->text->getPosition().y + 5.f));

            this->tooltip->setFillColor(sf::Color(this->tooltip->getFillColor().r,
                                                  this->tooltip->getFillColor().g,
                                                  this->tooltip->getFillColor().b,
                                                  this->tooltip->getFillColor().a - this->speedFade));
        }
        
        this->removable = (this->timespan <= 0);
    }

    return true;
}

bool FloatingText::updateValue(float value, bool critical)
{
    this->originalValue += value;

    std::string caption = boost::lexical_cast<std::string>(round(this->originalValue));
    if (caption != "0" && this->type != FloatingTextType::fttPowerUp && this->type != FloatingTextType::fttExp && this->type != FloatingTextType::fttGold)
    {
        this->text->setString(caption);
        if (critical || this->critical)
        {
            this->critical = true;
            switch (this->type)
            {
                case FloatingTextType::fttDamagePhysical:
                {
                    this->text->setFillColor(sf::Color(255,0,0,255));
                    break;
                }
                case FloatingTextType::fttDamageMagical:
                {
                    this->text->setFillColor(sf::Color(255,0,255,255));
                    break;
                }
            }
            this->text->setString(this->text->getString()+"!");
            this->text->setCharacterSize(this->manager->fontSizeVeryLarge);
        }
    }

    else if (this->type == FloatingTextType::fttExp)
        this->text->setString("+ " + caption + " " + constant::getField(this->manager->constantList, "EXPERIENCE", "HUD"));
    else if (this->type == FloatingTextType::fttPowerUp || this->type == FloatingTextType::fttGold)
        this->text->setString("+ " + caption);

    return true;
}

bool FloatingText::reset()
{
    this->timespan = 1.f;
    this->text->setPosition(this->originalPosition);
    this->text->setColor(sf::Color(
                             this->text->getColor().r,
                             this->text->getColor().g,
                             this->text->getColor().b,
                             255));
    return true;
}
