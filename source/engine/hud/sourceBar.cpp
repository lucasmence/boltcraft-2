#include "sourceBar.hpp"
#include "../manager.hpp"

SourceBar::SourceBar(Manager* manager, sf::Vector2f size, sf::Color color, sf::Color colorExtra)
{
    this->delayTimeInitialMax = 0.50f;
    this->delayTimeMax = 0.25f;
    this->delayTime = 0.f;
    this->valueOld = 0.f;
    this->sizeOld = 0.f;
    this->delayTimeInitial = 0.f;
    this->valueExtraOld = 0.f;
    this->transparencyTimeMax = 0.f;
    this->transparencyTime = 0.f;
    this->value = 0.f;
    this->valueMax = 0.f;
    this->manager = manager;
    this->visible = true;
    this->delay = true;

    this->barBackground = new sf::RectangleShape(size);
    this->barSource = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->barDelay = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));

    this->barSource->setFillColor(color);
    this->barBackground->setFillColor(sf::Color(0, 0, 0, 255));
    this->barDelay->setFillColor(sf::Color(255, 255, 0, 255));

    this->barSourceExtra = nullptr;

    if (colorExtra.a > 0)
    {
        this->barSourceExtra = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->barSourceExtra->setFillColor(colorExtra);
    }
}

SourceBar::~SourceBar()
{
    this->manager->log->append("Destroying sourceBar...");

    delete this->barSource;
    delete this->barDelay;
    delete this->barBackground;

    if (this->barSourceExtra)
        delete this->barSourceExtra;
}

bool SourceBar::reset()
{
    this->delayTime = 0.f;
    this->valueOld = 0.f;
    this->sizeOld = 0.f;
    this->delayTimeInitial = 0.f;
    this->valueExtraOld = 0.f;
    this->barDelay->setSize(sf::Vector2f(0.f, 0.f));

    return true;
}

bool SourceBar::copy(SourceBar* sourceBar)
{
    if (!sourceBar)
        return false;

    this->delayTime = sourceBar->delayTime;
    this->valueOld = sourceBar->valueOld;
    this->sizeOld = sourceBar->sizeOld;
    this->delayTimeInitial = sourceBar->delayTimeInitial;
    this->valueExtraOld = sourceBar->valueExtraOld;

    return true;
}

bool SourceBar::update(float timer, sf::Vector2f position, float value, float valueMax, float valueExtra)
{
    if (this->transparencyTime > 0.f)
    {
        this->transparencyTime -= timer;
        this->setTransparency(this->barSource->getFillColor().a -6.f / this->transparencyTimeMax > 0 ? -6.f / this->transparencyTimeMax : 0, true);
        if (this->transparencyTime <= 0.f)
            this->setTransparency(0);
    }

    this->barBackground->setPosition(position);
    this->barSource->setPosition(position);
    
    if (value <= 0 && valueMax <= 0.f)
        return true;

    this->value = value;
    this->valueMax = valueMax;

    this->barSource->setSize(sf::Vector2f(value / valueMax * this->barBackground->getSize().x, this->barBackground->getSize().y));

    if (this->delay)
    {
        this->barDelay->setPosition(sf::Vector2f(position.x + this->barSource->getSize().x, position.y));

        if (this->delayTimeInitial > 0.f)
            this->delayTimeInitial -= timer;

        if (this->delayTime > 0.f && this->delayTimeInitial <= 0.f)
        {
            this->delayTime -= timer;
            this->barDelay->setSize(sf::Vector2f(this->delayTime / this->delayTimeMax * this->sizeOld, this->barBackground->getSize().y));
        }

        if (this->barDelay->getGlobalBounds().left + this->barDelay->getSize().x > position.x + this->barBackground->getSize().x)
        {
            float differenceSizeDelay = (this->barDelay->getGlobalBounds().left + this->barDelay->getSize().x) - (position.x + this->barBackground->getSize().x);
            this->barDelay->setSize(sf::Vector2f(this->barDelay->getSize().x - differenceSizeDelay, this->barDelay->getSize().y));
        }

        if (value < this->valueOld)
        {
            if (this->delayTime <= 0.f)
            {
                this->barDelay->setSize(sf::Vector2f((this->valueOld / valueMax * this->barBackground->getSize().x) - this->barSource->getSize().x, this->barBackground->getSize().y));
                this->sizeOld = this->barDelay->getSize().x;
            }
            else
            {
                this->sizeOld += (this->valueOld / valueMax * this->barBackground->getSize().x) - this->barSource->getSize().x;
                this->barDelay->setSize(sf::Vector2f(this->sizeOld, this->barBackground->getSize().y));
            }

            this->barDelay->setPosition(sf::Vector2f(position.x + this->barSource->getSize().x, position.y));
            this->delayTime = this->delayTimeMax;
            this->delayTimeInitial = this->delayTimeInitialMax;
        }

        if (value >= valueMax)
            this->delayTime = 0.f;
    } 
        
    this->valueOld = value;

    if (this->barSourceExtra && valueExtra > 0.f)
    {
        if (valueExtra > valueMax)
            valueExtra = valueMax;

        this->barSourceExtra->setSize(sf::Vector2f(valueExtra / valueMax * this->barBackground->getSize().x, this->barBackground->getSize().y));

        if (value < valueMax && valueMax - value > valueExtra)
            this->barSourceExtra->setPosition(sf::Vector2f(position.x + this->barSource->getSize().x, position.y));
        else 
            this->barSourceExtra->setPosition(sf::Vector2f(position.x + this->barBackground->getSize().x - this->barSourceExtra->getSize().x, position.y));
        
    }

    this->valueExtraOld = valueExtra;

    if (this->barDelay->getSize().x > this->barBackground->getSize().x)
        this->barDelay->setSize(sf::Vector2f(this->barBackground->getSize().x, this->barDelay->getSize().y));
    if (this->barDelay->getSize().x + this->barSource->getSize().x > this->barBackground->getSize().x)
        this->barDelay->setSize(sf::Vector2f(this->barBackground->getSize().x - this->barSource->getSize().x, this->barDelay->getSize().y));

    return true;
}

bool SourceBar::draw()
{
    if (!this->visible || (this->transparencyTime <= 0.f && this->transparencyTimeMax > 0.f))
        return false;

    this->manager->draw(*this->barBackground);
    if (this->delayTime > 0.f && this->delay)
        this->manager->draw(*this->barDelay);
    this->manager->draw(*this->barSource);
    
    if (this->barSourceExtra && this->valueExtraOld > 0.f)
        this->manager->draw(*this->barSourceExtra);

    return true;
}

bool SourceBar::drawReset()
{
    this->transparencyTime = this->transparencyTimeMax;
    this->setTransparency(255);

    return true;
}

bool SourceBar::setTransparency(int alpha, bool add)
{
    this->barSource->setFillColor(sf::Color(this->barSource->getFillColor().r, this->barSource->getFillColor().g, this->barSource->getFillColor().b, (add ? this->barSource->getFillColor().a : 0) + alpha));
    if (this->delay)
        this->barDelay->setFillColor(sf::Color(this->barDelay->getFillColor().r, this->barDelay->getFillColor().g, this->barDelay->getFillColor().b, (add ? this->barSource->getFillColor().a : 0) + alpha));
    this->barBackground->setFillColor(sf::Color(this->barBackground->getFillColor().r, this->barBackground->getFillColor().g, this->barBackground->getFillColor().b, (add ? this->barSource->getFillColor().a : 0) + alpha));
    if (this->barSourceExtra)
        this->barSourceExtra->setFillColor(sf::Color(this->barSourceExtra->getFillColor().r, this->barSourceExtra->getFillColor().g, this->barSourceExtra->getFillColor().b, (add ? this->barSource->getFillColor().a : 0) + alpha));
    return true;
}

float SourceBar::getPercentage() const
{
    return this->value / this->valueMax * 100.f > 100.f ? 0.f : this->value / this->valueMax * 100.f;
}