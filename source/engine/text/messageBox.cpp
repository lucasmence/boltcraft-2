#include "messageBox.hpp"
#include "../manager.hpp"
#include "../library/textLib.hpp"

MessageBoxObject::MessageBoxObject(MessageBoxType type, std::string title, std::string description, Manager* manager, std::string slideTexture)
{
    this->active = false;
    this->manager = manager;
    this->type = type;
    this->title = title;
    this->description = description;
    this->labelHotkeyAlphaIndex = -1;

    this->frameTitle = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->frameDescription = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->frameTitle->setFillColor(sf::Color(100,100,100,200));
    this->frameDescription->setFillColor(sf::Color(100, 100, 100, 200));
    this->frameSize = sf::Vector2f(400.f, 40.f);
    
    this->labelTitle = new sfe::RichText;
    this->labelTitle->setFont(*this->manager->font);
    this->labelTitle->setPosition(sf::Vector2f(0.f, 0.f));
    this->labelTitle->setCharacterSize(this->manager->fontSizeNormal);

    this->labelDescription = new sfe::RichText;
    this->labelDescription->setFont(*this->manager->font);
    this->labelDescription->setPosition(sf::Vector2f(0.f, 0.f));
    this->labelDescription->setCharacterSize(this->manager->fontSizeNormal);

    this->labelHotkey = new sfe::RichText;
    this->labelHotkey->setFont(*this->manager->font);
    this->labelHotkey->setPosition(sf::Vector2f(0.f, 0.f));

    this->icon = new Model(this->manager);
    
    this->button = new Model(this->manager);
    this->button->load("interface/button-ok", sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);

    this->slideTexture = slideTexture;
    this->slide = nullptr;
    if (slideTexture != "")
    {
        this->slide = new Model(this->manager);
        this->slide->load(slideTexture, sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
    }
    
    this->reload();
    
    this->show();
}

MessageBoxObject::~MessageBoxObject()
{
    delete this->icon;
    delete this->button;
    delete this->frameTitle;
    delete this->frameDescription;
    delete this->labelTitle;
    delete this->labelDescription;
    delete this->labelHotkey;
    if (this->slide)
        delete this->slide;
}

bool MessageBoxObject::updateScale()
{
    switch (this->manager->currentGameEvent)
    {
        case (CurrentGameEvent::cgeMenu):
        {
            this->labelTitle->setCharacterSize(this->manager->fontSizeMenuNormal);
            this->labelDescription->setCharacterSize(this->manager->fontSizeMenuNormal);
            this->labelHotkey->setCharacterSize(this->manager->fontSizeMenuNormal);
            this->icon->sprite->setScale(3.f, 3.f);
            this->button->sprite->setScale(3.f, 3.f);
            this->frameTitle->setFillColor(sf::Color(100, 100, 100, 220));
            this->frameDescription->setFillColor(sf::Color(100, 100, 100, 220));
            if (this->slide)
                this->slide->sprite->setScale(3.f, 3.f);
            break;
        }
        case (CurrentGameEvent::cgeCinematic):
        {
            this->labelTitle->setCharacterSize(this->manager->fontSizeNormal);
            this->labelDescription->setCharacterSize(this->manager->fontSizeNormal);
            this->labelHotkey->setCharacterSize(this->manager->fontSizeNormal);
            this->icon->sprite->setScale(1.f, 1.f);
            this->button->sprite->setScale(1.f, 1.f);
            this->frameTitle->setFillColor(sf::Color(100, 100, 100, 200));
            this->frameDescription->setFillColor(sf::Color(100, 100, 100, 200));
            if (this->slide)
                this->slide->sprite->setScale(1.f, 1.f);
            break;
        }
    }
    this->frameSize = sf::Vector2f(400.f, 40.f);

    return true;
}

bool MessageBoxObject::updateTooltip()
{
    this->labelHotkey->setPosition(this->button->sprite->getGlobalBounds().left - this->labelHotkey->getGlobalBounds().width - 5.f, 
                                   this->button->sprite->getGlobalBounds().top + this->button->sprite->getGlobalBounds().height - this->labelHotkey->getGlobalBounds().height - 5.f);

    if (this->labelHotkey->getCharacterColor(0, 0).a >= 250)
        this->labelHotkeyAlphaIndex = -1;
    else if (this->labelHotkey->getCharacterColor(0, 0).a <= 25)
        this->labelHotkeyAlphaIndex = 1;

    sf::Color labelHotkeyColor(this->labelHotkey->getCharacterColor(0, 0).r,
        this->labelHotkey->getCharacterColor(0, 0).g,
        this->labelHotkey->getCharacterColor(0, 0).b,
        this->labelHotkey->getCharacterColor(0, 0).a + (this->labelHotkeyAlphaIndex * 5));

    this->labelHotkey->clear();
    *this->labelHotkey << labelHotkeyColor << "[" << this->manager->language->getFieldW("HUD", "PRESS") << " " << this->manager->language->getFieldW("HUD", "SPACE") << "]" << sf::Color::White;

    return true;
}

bool MessageBoxObject::update(float timer, sf::Vector2f position)
{
    if (!this->active)
        return false;

    this->icon->playAnimation("stand", 0.f, timer);
    this->button->playAnimation("stand", 0.f, timer);

    this->updateScale();

    sf::Vector2f screenPosition = sf::Vector2f(position.x + this->manager->view->getSize().x * 0.40f, position.y - this->manager->view->getSize().y * 0.7f);

    this->icon->sprite->setPosition(sf::Vector2f(screenPosition.x - this->icon->sprite->getGlobalBounds().width , screenPosition.y - this->icon->sprite->getGlobalBounds().height));

    this->labelDescription->setPosition(sf::Vector2f(this->icon->sprite->getPosition().x + this->icon->sprite->getGlobalBounds().width + 10.f, this->icon->sprite->getPosition().y));
   
    if (this->icon->sprite->getGlobalBounds().height > this->frameSize.y)
        this->frameSize.y = this->icon->sprite->getGlobalBounds().height;
    if (this->labelDescription->getGlobalBounds().height > this->frameSize.y)
        this->frameSize.y = this->labelDescription->getGlobalBounds().height;

    if (this->labelDescription->getGlobalBounds().width + this->icon->sprite->getGlobalBounds().width > this->frameSize.x)
        this->frameSize.x = this->labelDescription->getGlobalBounds().width + this->icon->sprite->getGlobalBounds().width;
    if (this->labelTitle->getGlobalBounds().width > this->frameSize.x)
        this->frameSize.x = this->labelTitle->getGlobalBounds().width;

    sf::Vector2f buttonExtraSpace(0.f, 0.f);
    if (this->slide)
    {
        this->slide->playAnimation("stand", 0.f, timer);
        this->slide->sprite->setPosition(sf::Vector2f(this->labelDescription->getGlobalBounds().left, 
                                                      this->labelDescription->getGlobalBounds().top + this->labelDescription->getGlobalBounds().height + 10.f));
        buttonExtraSpace = sf::Vector2f(0.f, this->slide->sprite->getGlobalBounds().height + 25.f);

    }

    this->frameDescription->setSize(sf::Vector2f(this->frameSize.x + buttonExtraSpace.x + 30.f, this->frameSize.y + this->button->sprite->getGlobalBounds().height + buttonExtraSpace.y));
    this->frameDescription->setPosition(sf::Vector2f(this->icon->sprite->getPosition().x - 5.f, this->icon->sprite->getPosition().y));

    this->labelTitle->setPosition(sf::Vector2f(this->frameDescription->getPosition().x + 5.f, this->labelDescription->getPosition().y - this->labelTitle->getGlobalBounds().height));

    this->frameTitle->setSize(sf::Vector2f(this->labelTitle->getGlobalBounds().width + 25.f, this->labelTitle->getGlobalBounds().height));
    this->frameTitle->setPosition(sf::Vector2f(this->frameDescription->getPosition().x, this->labelTitle->getPosition().y));

    this->button->sprite->setPosition(sf::Vector2f(this->frameDescription->getGlobalBounds().width + this->frameDescription->getGlobalBounds().left -
                                                   this->button->sprite->getGlobalBounds().width ,
                                                   this->frameDescription->getGlobalBounds().top + this->frameDescription->getGlobalBounds().height -
                                                   this->button->sprite->getGlobalBounds().height));

    this->updateTooltip();

    return true;
}

bool MessageBoxObject::show()
{   
    if (this->manager->currentGameEvent == CurrentGameEvent::cgeStage)
        this->manager->currentGameEvent = CurrentGameEvent::cgeCinematic;
    
    this->active = true;
    this->manager->playSound("hud/info");

    for (auto& unit : this->manager->units)
        if (unit->hero)
            unit->movement->setMoving(false);

	return true;
}

bool MessageBoxObject::close(sf::Vector2f cursor, bool forced)
{
    if ((!this->button->sprite->getGlobalBounds().contains(cursor) && !forced) || !this->active)
        return false;
        
    this->active = false;
    if (this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic)
        this->manager->currentGameEvent = CurrentGameEvent::cgeStage;
    return true;
}

bool MessageBoxObject::resize()
{
    this->labelTitle->clear();
    this->labelDescription->clear();
    this->labelHotkey->clear();

    int textSize = 80;
    if (!this->manager->fullscreenMode)
        textSize = 48;
    TextLib::updateLabelColor(this->labelTitle, title, this->manager, sf::Color(255, 160, 0, 255));
    TextLib::updateLabelColor(this->labelDescription, description, this->manager, sf::Color::White, textSize);
    *this->labelHotkey << sf::Color(255, 160, 0, 255) << "[" << this->manager->language->getFieldW("HUD", "PRESS") << " " << this->manager->language->getFieldW("HUD", "SPACE") << "]" << sf::Color::White;

    return true;
}

bool MessageBoxObject::reload()
{
    this->resize();

    switch (this->type)
    {
    case (MessageBoxType::mbtInfo):
        {
            this->icon->load("interface/icon-info", sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
            break;
        }

        case (MessageBoxType::mbtWarning):
        {
            this->icon->load("interface/icon-warning", sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
            break;
        }
    }

    if (this->slideTexture != "")
    {
        if (slideTexture != "")
            this->slide = new Model(this->manager);

        this->slide->load(slideTexture, sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
    }
    else if (this->slideTexture == "" && this->slide)
    {
        delete this->slide;
        this->slide = nullptr;
    }
        

    return true;
}
