#include "dialogBox.hpp"
#include "../manager.hpp"
#include "../library/textLib.hpp"

DialogMessageBox::DialogMessageBox(std::string title, std::string description, Manager* manager, std::string portrait, std::string animation, int id)
{
    this->active = false;
    this->alreadyCinematic = false;
    this->isTyping = false;
    this->manager = manager;
    this->title = title;
    this->description = TextLib::stringToWideString(description);
    this->descriptionTyping = TextLib::stringToWideString(description);
    this->optionSelected = -1;
    this->labelHotkeyAlphaIndex = -1;
    this->id = id;
    this->typingSpeechTime = 0.f;
    this->typingSpeechTimeMax = 0.1f;
    this->options.clear();
   
    this->frameTitle = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->frameDescription = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->frameSize = sf::Vector2f(0.f, 0.f);
    
    this->labelTitle = new sfe::RichText;
    this->labelTitle->setFont(*this->manager->font);
    this->labelTitle->setPosition(sf::Vector2f(0.f, 0.f));

    this->labelDescription = new sfe::RichText;
    this->labelDescription->setFont(*this->manager->font);
    this->labelDescription->setPosition(sf::Vector2f(0.f, 0.f));

    this->labelHotkey = new sfe::RichText;
    this->labelHotkey->setFont(*this->manager->font);
    this->labelHotkey->setPosition(sf::Vector2f(0.f, 0.f));
   
    this->icon = nullptr;
    if (portrait != "")
    {
        this->icon = new Model(this->manager);
        this->icon->load("portraits/"+portrait, sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
        this->icon->animationName = animation;
    } 
    
    this->button = new Model(this->manager);
    this->button->load("interface/button-ok", sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);

    this->updateScale();
    this->reload();
    
    this->show();
}

DialogMessageBox::~DialogMessageBox()
{
    this->clearOptions();

    if (this->icon != nullptr)
        delete this->icon;

    delete this->button;
    delete this->frameTitle;
    delete this->frameDescription;
    delete this->labelTitle;
    delete this->labelDescription;
    delete this->labelHotkey;
}

bool DialogMessageBox::clearOptions()
{
    for (auto& option : this->options)
    {
        delete option.labelOption;
        delete option.frameOption;
        option.description = "";
    }
    this->options.clear();

    return true;
}

bool DialogMessageBox::addOption(std::string optionText)
{
    this->optionSelected = -1;

    DialogBoxOption option;
    option.description = optionText;
    option.hotkey = this->options.size() + 10;

    option.labelOption = new sfe::RichText;
    option.labelOption->setFont(*this->manager->font);
    option.labelOption->setPosition(sf::Vector2f(0.f, 0.f));

    option.frameOption = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
  
    if (this->options.size() == 0)
        option.focused = true;
    else
        option.focused = false;

    this->options.push_back(option);

    return true;
}

bool DialogMessageBox::addOptions(std::vector<std::string> options)
{
    this->optionSelected = -1;
    this->clearOptions();
    int textSize = this->getTextSize();

    for (auto& optionIndex : options)
        this->addOption(optionIndex);

    this->resize();

    return true;
}

bool DialogMessageBox::optionClick(int key)
{
    this->optionSelected = key;
    return this->close(sf::Vector2f(0.f, 0.f), true);
}

bool DialogMessageBox::optionArrowMove(bool moveDown)
{
    int focusedOption = -1;
    int index = -1;

    for (auto& option : this->options)
    {
        index++;

        if (option.focused)
        {
            option.focused = false;
            if (moveDown)
            {
                focusedOption = index + 1;
                if (focusedOption >= this->options.size())
                    focusedOption = 0;
            }
            else
            {
                focusedOption = index - 1;
                if (focusedOption < 0)
                    focusedOption = this->options.size() - 1;
            }

            break;     
        }       

    }

    index = -1;

    for (auto& option : this->options)
    {
        index++;

        if (focusedOption == index)
        {
            option.focused = true;
            break;
        }
    }

    return true;
}

bool DialogMessageBox::optionCheckClick(int key)
{
    int optionIndex = 0;
    for (auto& option : this->options)
    {
        if (option.hotkey == key)
            return optionClick(optionIndex);
        optionIndex++;
    }      

    return false;
}

bool DialogMessageBox::optionCheckClick(sf::Vector2f positionCursor)
{
    int optionIndex = 0;
    for (auto& option : this->options)
    {
        if (option.labelOption->getGlobalBounds().contains(positionCursor))
            return optionClick(optionIndex);
        optionIndex++;
    }     

    return false;
}

bool DialogMessageBox::updateScale()
{
    this->labelTitle->setCharacterSize(this->manager->fontSizeVeryLarge);
    this->labelDescription->setCharacterSize(this->manager->fontSizeLarge);
    this->labelHotkey->setCharacterSize(this->manager->fontSizeLarge);
    
    for (auto& option : this->options)
        option.labelOption->setCharacterSize(this->manager->fontSizeLarge);

    if (this->icon != nullptr)
        this->icon->sprite->setScale(1.f, 1.f);

    this->button->sprite->setScale(1.f, 1.f);
    this->frameTitle->setFillColor(sf::Color(100, 100, 100, 200));
    this->frameDescription->setFillColor(sf::Color(100, 100, 100, 200));
    this->frameSize = sf::Vector2f(500.f, 100.f);

    return true;
}

bool DialogMessageBox::updateTooltip()
{
    if (this->options.size() > 0)
        return false;

    this->labelHotkey->setPosition(this->button->sprite->getGlobalBounds().left - this->labelHotkey->getGlobalBounds().width - 5.f, this->button->sprite->getGlobalBounds().top);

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

bool DialogMessageBox::updateTyping(float timer)
{
    if (!this->isTyping)
        return false;

    this->typingSpeechTime += timer;
    if (this->typingSpeechTimeMax <= this->typingSpeechTime)
    {
        this->typingSpeechTime = 0.f;
        this->manager->playSound("hud/speech");
    }

    int count = TextLib::updateLabelColor(this->labelDescription, this->descriptionTyping, this->manager, sf::Color::White, this->getTextSize(), true);

    this->descriptionTyping.erase(0, count);

    this->labelDescription->clear();
    TextLib::updateLabelColor(this->labelDescription, 
                              this->description.substr(0, this->description.size() - this->descriptionTyping.size()), 
                              this->manager, sf::Color::White, this->getTextSize());

    if (this->descriptionTyping == L"")
        this->isTyping = false;

    return true;
}

bool DialogMessageBox::abortTyping()
{
    this->isTyping = false;
    this->descriptionTyping = L"";
    this->labelDescription->clear();
    TextLib::updateLabelColor(this->labelDescription, this->description, this->manager, sf::Color::White, this->getTextSize());
    this->manager->playSound("hud/speech");
    return true;
}

sf::Vector2f DialogMessageBox::updateOptions(sf::Vector2f positionCursor)
{
    sf::Vector2f position(this->labelDescription->getPosition().x, this->labelDescription->getPosition().y + this->labelDescription->getGlobalBounds().height);
    sf::Vector2f size(0.f, 0.f);
    bool hover = false;
    for (auto& option : this->options)
    {
        option.labelOption->setPosition(position.x, position.y + 5.f);
        
        option.frameOption->setPosition(option.labelOption->getPosition().x - 5.f, option.labelOption->getPosition().y);
        option.frameOption->setSize(sf::Vector2f(option.labelOption->getGlobalBounds().width + 10.f, option.labelOption->getGlobalBounds().height));

        position = sf::Vector2f(position.x, option.labelOption->getPosition().y + option.labelOption->getGlobalBounds().height);
        
        if (option.labelOption->getGlobalBounds().width > size.x)
            size.x = option.labelOption->getGlobalBounds().width;

        size.y += option.labelOption->getGlobalBounds().height;

        if (option.labelOption->getGlobalBounds().contains(positionCursor) && !hover)
        {
            hover = true;
            option.frameOption->setFillColor(sf::Color(150,255,100,150));
        }
        else if (option.focused)
            option.frameOption->setFillColor(sf::Color(255, 255, 255, 100));
        else
            option.frameOption->setFillColor(sf::Color(0, 0, 0, 0));
    }
           
    return size;
}

bool DialogMessageBox::update(float timer, sf::Vector2f position, sf::Vector2f positionCursor)
{
    if (!this->active)
        return false;
  
    this->button->playAnimation("stand", 0.f, timer);

    this->updateScale();

    sf::Vector2f iconSize(0.f, 0.f);
    if (this->icon != nullptr)
    {
        this->icon->playAnimation(this->icon->animationName, 0.f, timer, true);
        this->icon->sprite->setScale(-2.f, 2.f);
        this->icon->sprite->setOrigin(this->icon->sprite->getGlobalBounds().width / 2.f, 0.f);
        iconSize = sf::Vector2f(this->icon->sprite->getGlobalBounds().width, this->icon->sprite->getGlobalBounds().height);
    }

    this->updateOptions(positionCursor);

    if (this->icon != nullptr)
        this->icon->sprite->setPosition(sf::Vector2f(
            this->frameDescription->getPosition().x + this->frameDescription->getGlobalBounds().width - this->icon->sprite->getGlobalBounds().width,
            this->frameDescription->getPosition().y - this->icon->sprite->getGlobalBounds().height));

    this->updateTooltip();
    this->updateOptions(positionCursor);
    this->updateTyping(timer);

    return true;
}

bool DialogMessageBox::show()
{   
    this->optionSelected = -1;

    this->alreadyCinematic = (this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic);
    if (this->manager->currentGameEvent == CurrentGameEvent::cgeStage)
        this->manager->currentGameEvent = CurrentGameEvent::cgeCinematic;
    this->active = true;

    for (auto& unit : this->manager->units)
        if (unit->hero)
            unit->movement->setMoving(false);

	return true;
}

bool DialogMessageBox::updateMouseClick()
{
    this->manager->clientFreezeClick = true;
    for (auto& player : this->manager->players)
        if (player->type == playerType::ptHuman && player->control->mouseButtonPressed)
        {
            player->control->freezeClick = false;
            player->control->mouseButtonPressed = false;
        }

    return true;
}

bool DialogMessageBox::close(sf::Vector2f cursor, bool forced)
{
    if ((!this->button->sprite->getGlobalBounds().contains(cursor) && !forced) || !this->active || (this->optionSelected == -1 && this->options.size() > 0))
        return false;

    if (this->isTyping)
    {
        this->abortTyping();
        return false;
    }
    
    this->active = false;
    if (this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic && !this->alreadyCinematic)
        this->manager->currentGameEvent = CurrentGameEvent::cgeStage;

    this->clearOptions();

    this->updateMouseClick();

    this->manager->updateTrigger(0.01f, EventTriggered::etgDialogBoxClose);
    return true;
}

int DialogMessageBox::getTextSize()
{
    int textSize = 80;
    if (!this->manager->fullscreenMode)
        textSize = 48;
    return textSize;
}

bool DialogMessageBox::resize()
{
    this->labelTitle->clear();
    this->labelDescription->clear();
    this->labelHotkey->clear();

    TextLib::updateLabelColor(this->labelTitle, title, this->manager, sf::Color(255, 160, 0, 255));
    TextLib::updateLabelColor(this->labelDescription, this->description, this->manager, sf::Color::White, this->getTextSize());

    this->isTyping = true;
    this->descriptionTyping = this->description;

    int optionIndex = 1;
    for (auto& option : this->options)
    {
        option.labelOption->clear();
        *option.labelOption << sf::Color::Green << "[ " << boost::lexical_cast<std::string>(optionIndex) << " ]" << sf::Color::White << " --> ";
        TextLib::updateLabelColor(option.labelOption, option.description, this->manager, sf::Color::White, this->getTextSize());
        optionIndex++;
    }

    *this->labelHotkey << sf::Color(255, 160, 0, 255) << "[" << this->manager->language->getFieldW("HUD", "PRESS") << " " << this->manager->language->getFieldW("HUD", "SPACE") << "]" << sf::Color::White;

    sf::Vector2f position = sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y);

    sf::Vector2f screenPosition = sf::Vector2f(position.x + this->manager->view->getSize().x * 0.10f, position.y - this->manager->view->getSize().y * 0.30f);

    if (this->options.size() > 7)
        screenPosition.y -= this->manager->view->getSize().y * 0.05f * (this->options.size() - 7);

    this->labelDescription->setPosition(sf::Vector2f(screenPosition.x, screenPosition.y - this->labelDescription->getGlobalBounds().height));

    sf::Vector2f optionsSize = this->updateOptions(sf::Vector2f(0.f, 0.f));

    if (this->labelDescription->getGlobalBounds().height + optionsSize.y > this->frameSize.y)
        this->frameSize.y = this->labelDescription->getGlobalBounds().height + optionsSize.y;

    sf::Vector2f iconSize(0.f, 0.f);
    if (this->icon != nullptr)
        iconSize = sf::Vector2f(this->icon->sprite->getGlobalBounds().width, this->icon->sprite->getGlobalBounds().height);
    
    if (this->labelDescription->getGlobalBounds().width > this->frameSize.x)
        this->frameSize.x = this->labelDescription->getGlobalBounds().width;
    if (iconSize.x + this->frameTitle->getGlobalBounds().width > this->frameSize.x)
        this->frameSize.x = iconSize.x + this->frameTitle->getGlobalBounds().width;

    this->frameDescription->setSize(sf::Vector2f(this->frameSize.x + 15.f, this->frameSize.y + this->button->sprite->getGlobalBounds().height));
    this->frameDescription->setPosition(sf::Vector2f(this->labelDescription->getPosition().x - 5.f, this->labelDescription->getPosition().y));

    this->labelTitle->setPosition(sf::Vector2f(this->labelDescription->getPosition().x, this->labelDescription->getPosition().y - this->labelTitle->getGlobalBounds().height));

    this->frameTitle->setSize(sf::Vector2f(this->labelTitle->getGlobalBounds().width + 15.f, this->labelTitle->getGlobalBounds().height));
    this->frameTitle->setPosition(sf::Vector2f(this->frameDescription->getPosition().x, this->labelTitle->getPosition().y));

    this->button->sprite->setPosition(sf::Vector2f(this->frameDescription->getGlobalBounds().width + this->frameDescription->getGlobalBounds().left -
                                                   this->button->sprite->getGlobalBounds().width,
                                                   this->frameDescription->getGlobalBounds().top + this->frameDescription->getGlobalBounds().height -
                                                   this->button->sprite->getGlobalBounds().height));

    this->labelDescription->clear();

    return true;
}

bool DialogMessageBox::reload(std::string portrait, std::string animation)
{
    this->resize();

    if (portrait != "" && portrait != "null")
    {
        if (this->icon == nullptr)
            this->icon = new Model(this->manager);

        if (portrait != this->icon->filename)
        {
            this->icon->load("portraits/" + portrait, sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);
            this->icon->animationName = animation;
        }
            
    }

    if (portrait == "null" && this->icon != nullptr)
    {
        delete this->icon;
        this->icon = nullptr;
    }

    if (this->icon != nullptr && animation != "")
        this->icon->animationName = animation;

    return true;
}
