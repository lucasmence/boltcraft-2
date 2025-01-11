#include "menu.hpp"
#include "../manager.hpp"
#include "../text/language.hpp"
#include "../control/keyboard.hpp"
#include "../library/searchLib.hpp"
#include "../library/mathLib.hpp"
#include "../library/textLib.hpp"
#include <fstream>
#include <boost/algorithm/string.hpp>

Menu::Menu(sf::Font *font, Manager *manager)
{
    this->initialization = false;
    this->reset = false;
    this->loaded = false;
    this->keyPressWaiting = false;
    this->font = font;
    this->manager = manager;
    this->timeMaxEvent = 0.f;
    this->selectedHero = -1;
    this->lastSelectedOption = -1;
    this->introFade = false;
    this->languagePauseWarning = false;
    this->updateVideo = false;
    this->playerName = "";
    this->stageName = "";
    this->frameId = "intro";
    this->screenType = ScreenType::stMenu;
    this->creditsIntervalMax = 6.f;
    this->creditsInterval = 0.f;
    this->creditsFrameLimit = 3;
    this->heroPageLimit = 6;
    this->selectedHoverOption = 0;
    this->menuMapSelected = {"", sf::Vector2f(0.f, 0.f), sf::Vector2f(0.f, 0.f), 0.f};
    this->menuScreenPosition = sf::Vector2f(0.f, 0.f);

    this->saveOptionsList.clear();
    this->saveOptionsLabelList.clear();
    this->saveOptionsDeleteList.clear();
    this->customMapList.clear();
    this->customMapOptionsList.clear();
    this->musicList.clear();
    this->menuMaps.clear();

    this->options.clear();
    this->subOptions.clear();
    this->listCredits.clear();
    this->listCreditsCaption.clear();

    this->focusOption = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
    this->focusOption->setFillColor(sf::Color(100, 100, 255, 200));

    this->optionCount = 0;

    this->background = new sf::RectangleShape(sf::Vector2f(1.f, 1.f));
    this->background->setFillColor(sf::Color(30, 30, 30, 255));
    this->extraViewPosition = sf::Vector2f(0.f, 0.f);

    this->backgroundPressKeyWait = new sf::RectangleShape(sf::Vector2f(1.f, 1.f));
    this->backgroundPressKeyWait->setFillColor(sf::Color(100, 100, 100, 200));

    this->labelPressKeyWait = new sf::Text();
    this->labelPressKeyWait->setFont(*this->font);
    this->labelPressKeyWait->setCharacterSize(this->manager->fontSizeMenuNormal);
    this->labelPressKeyWait->setString("");
    this->labelPressKeyWait->setColor(sf::Color(255, 255, 0, 255));
}

Menu::~Menu()
{
    this->options.clear();
    this->subOptions.clear();

    for (auto &frameModel : this->models)
    {
        if (frameModel.model)
        {
            this->manager->delModel(frameModel.model);
            frameModel.model = nullptr;

            delete frameModel.transition;
        }
        else if (frameModel.shape)
        {
            delete frameModel.shape;
            frameModel.shape = nullptr;
        }
        
        frameModel.transition = nullptr;
    }

    this->models.clear();

    for (auto &frameLabel : this->labels)
    {
        delete frameLabel.transition;

        frameLabel.transition = nullptr;
    }

    this->labels.clear();

    delete this->font;

    delete this->focusOption;

    delete this->background;

    delete this->backgroundPressKeyWait;

    delete this->labelPressKeyWait;
}

bool Menu::mousePress(sf::Event::MouseButtonEvent key, Manager& manager)
{
    if (this->screenType == ScreenType::stCredits)
        return false;

    if ((this->frameId == "controls-mouse" && this->selectedOption < 9) || (this->frameId == "controls-keyboard" && this->selectedOption < 13))
    {
        this->changeOptionValueMouse(this->frameId, this->selectedOption, key);
    }
}

bool Menu::keyPress(sf::Keyboard::Key key, Manager &manager)
{
    if (this->screenType == ScreenType::stCredits)
        return false;

    if (key == sf::Keyboard::Down || key == sf::Keyboard::Up)
    {
        if (key == sf::Keyboard::Down)
            this->selectedOption++;
        else if (key == sf::Keyboard::Up)
            this->selectedOption--;
        else if (this->selectedOption < 0)
            this->selectedOption = 0; 
    }
    else if ((key == sf::Keyboard::Left || key == sf::Keyboard::Right) && this->frameId == "start-select-hero")
    {
        if (key == sf::Keyboard::Right)
            this->selectedOption++;
        else if (key == sf::Keyboard::Left)
            this->selectedOption--;
        else if (this->selectedOption < 0)
            this->selectedOption = 0;
    }
    else if (key == sf::Keyboard::Enter)
        this->manager->playSound("hud/click-01");

    std::string optionMoveTo = this->getOptionMoveTo(this->frameId, this->selectedOption);

    if (this->frameId == "intro")
    {
        if (!this->manager->globalSettings.tutorialStarted)
        {
            this->openTutorial();
        } 
        else 
        {
            this->manager->music->play();
            this->changeFrame("main-menu");
            this->manager->crashLogCheck();
        }  
    }
    else if (this->frameId == "options-start")
    {
        if (optionMoveTo == "intro")
        {
            this->changeFrame("intro");
            this->manager->music->pause();
        }
        else if (optionMoveTo == "options-language")
        {
            this->languageOptionChangeStart();
        } 
    }
    else if (key == sf::Keyboard::Enter)
    {
        /*QUIT*/
        if (optionMoveTo == "quit")
        {
            this->manager->closeGame();
        }

        /*BACK TO MAIN MENU*/
        else if (optionMoveTo == "back-main-menu")
        {
            this->manager->unloadAllStages();
            this->manager->currentGameEvent = CurrentGameEvent::cgeMenu;
            this->selectMenuMap();
            this->name = "main";
            this->reset = true;
        }

        /*MAIN-MENU*/
        else if (this->frameId == "main-menu")
        {
            if (optionMoveTo == "start-select-hero")
            {
                this->selectedOption = 0;
                this->changeFrame("start-select-hero");

                if (this->heroList.size() > 1)
                {
                    this->selectedHero = 1;
                    this->selectedOption = 1;
                }

                this->optionSelectUpdate();
                
            }
            else if (optionMoveTo == "load-game")
            {
                this->loadGameMenu();
            }
            else if (optionMoveTo == "options")
            {
                this->selectedOption = 0;
                this->changeFrame("options");
            }
            else if (optionMoveTo == "credits")
            {
                this->openCredits();
            }  
            else if (optionMoveTo == "tutorial")
            {
                this->openTutorial();
            }
        }

        /*VIDEO*/
        else if (this->frameId == "controls-video")
        {
            if (optionMoveTo == "fullscreen")
                this->changeOptionValue("controls-video", 0, -this->getOptionValue("controls-video", 0) + 1);
            else if (optionMoveTo == "video-save" || optionMoveTo == "options")
            {
                if (optionMoveTo == "video-save")
                {
                    this->updateVideo = true;
                    this->saveOptions(this->frameId);
                    this->manager->loadOptions();
                }
                this->resetMenuOptionValue(this->frameId);
                this->selectedOption = 0;
                this->changeFrame("options");
            }
        }

        /*MOVEMENT*/
        else if (this->frameId == "controls-movement")
        {
            if (optionMoveTo == "controls-key")
            {
                this->changeOptionValue("controls-movement", 0, -this->getOptionValue("controls-movement", 0) + 1);
            }
            else if (optionMoveTo == "controls-config")
            {
                this->selectedOption = 0;
                if (this->getOptionValue("controls-movement", 0) == 0)
                    this->changeFrame("controls-mouse");
                else
                    this->changeFrame("controls-keyboard");
            }
            else if (optionMoveTo == "controls-item")
            {
                this->selectedOption = 0;
                this->changeFrame("controls-item");
            }
            else if (optionMoveTo == "controls-save")
            {
                this->saveOptions(this->frameId);
                this->selectedOption = 0;
                this->changeFrame("options");
            }
            else if (optionMoveTo == "options")
            {
                this->resetMenuOptionValue(this->frameId);
                this->selectedOption = 0;
                this->changeFrame("options");
            }
        }  

        /*START SELECT HERO*/
        else if (this->frameId == "start-select-hero")
        {
            if (this->selectedOption < this->heroPageLimit)
            {
                this->selectedHero = this->selectedOption;
                this->selectedOption = 0;
                this->playerName = "";
                this->nameLabel.label->setString(TextLib::fixedSize(this->playerName, 15, "-"));
                this->changeFrame("start-name");
            }
            else if (this->selectedOption == this->heroPageLimit)
            {
                this->selectedOption = 0;
                this->changeFrame("main-menu");
            }  
        }

        /*START NAME*/
        else if (this->frameId == "start-name")
        {
            if (this->selectedOption == 0 && this->playerName != "")
            {
                this->selectedOption = 0;
                if (this->manager->globalSettings.extraModes || this->manager->globalSettings.debugMode)
                    this->changeFrame("start-settings");
                else
                    this->loadCampaign();
            }
            else if (this->selectedOption == 0 && this->playerName == "")
            {
                this->manager->addMessageBox(MessageBoxType::mbtWarning, this->manager->language->getField("MAIN-MENU", "WARNING-CAPTION"),
                    this->manager->language->getField("MAIN-MENU", "WARNING-PLAYER-NAME-EMPTY"));
            }
            else if (this->selectedOption == 1)
            {
                this->selectedOption = 0;
                this->changeFrame("start-select-hero");

                if (this->heroList.size() > 1)
                {
                    this->selectedHero = 1;
                    this->selectedOption = 1;
                }

                this->optionSelectUpdate();
            }
        }

        /*START SETTINGS*/
        else if (this->frameId == "start-settings")
        {
            if (optionMoveTo == "game-settings")
            {
                this->changeOptionValue("start-settings", 0, -this->getOptionValue("start-settings", 0) + 1);
            }
            else if (optionMoveTo == "hardcore")
            {
                this->changeOptionValue("start-settings", 50, -this->getOptionValue("start-settings", 50) + 1);
            }
            else if (optionMoveTo == "start" && this->playerName != "")
            {
                this->selectedOption = 0;
                if (this->manager->globalSettings.debugMode)
                    this->changeFrame("start-game-mode");
                else
                    this->loadCampaign();
            }
            else if (optionMoveTo == "start-name")
            {
                this->selectedOption = 0;
                this->changeFrame("start-name");
            }

        }

        /*START GAME MODE*/
        else if (this->frameId == "start-game-mode")
        {
            if (optionMoveTo == "start-settings")
            {
                this->selectedOption = 0;
                this->changeFrame("start-settings");
            } 
            else if (optionMoveTo == "start")
            {
                this->loadCampaign();
            }
            else if (optionMoveTo == "custom-map")
            {
                this->customMapMenu();
            }
        }
        
        /*OPTIONS*/
        else if (this->frameId == "options")
        {
            if (optionMoveTo == "main-menu")
            {
                this->saveOptions(this->frameId);
                this->manager->loadOptions();
                this->selectedOption = 0;

                if (this->name == "pause")
                    this->changeFrame("pause");
                else
                    this->changeFrame("main-menu");
            }
            else if (optionMoveTo == "options-language")
            {
                this->languageOptionChange();
            }
            else if (optionMoveTo == "controls-movement")
            {
                this->selectedOption = 0;
                this->changeFrame("controls-movement");
            }
            else if (optionMoveTo == "controls-video")
            {
                this->selectedOption = 0;
                this->changeFrame("controls-video");
            }
            else if (optionMoveTo == "controls-sound")
            {
                this->selectedOption = 0;
                this->changeFrame("controls-sound");
            }
        } 

        /*LOAD GAME*/
        else if (this->frameId == "load-game")
        {
            if (this->selectedOption == 6)
            {
                this->updateSaveIndex(1);
            }
            else if (this->selectedOption == 5)
            {
                this->updateSaveIndex(-1);
            }
            else if (this->selectedOption <= 4)
            {
                this->loadGameSelect();
            }
            else if (this->selectedOption >= 8 && this->selectedOption <= 12)
            {
                if (this->lastSelectedOption != this->selectedOption)
                {
                    this->lastSelectedOption = this->selectedOption;
                    this->manager->addMessageBox(MessageBoxType::mbtWarning, this->manager->language->getField("MAIN-MENU", "WARNING-CAPTION"),
                        this->manager->language->getField("MAIN-MENU", "WARNING-SAVE-CONFIRM-DELETE"));
                }
                else
                {
                    this->lastSelectedOption = -1;
                    this->loadGameDelete();
                }   
            }
            else if (this->selectedOption == 7)
            {
                this->selectedOption = 0;
                this->changeFrame("main-menu");
            }

            if (!(this->selectedOption >= 8 && this->selectedOption <= 12))
                this->lastSelectedOption = -1;
        }

        /*START CUSTOM MAP*/
        else if (this->frameId == "start-custom-map")
        {
            if (this->selectedOption == 9)
            {
                this->selectedOption = 0;
                this->changeFrame("start-game-mode");
            }
            else if (key == sf::Keyboard::Enter && this->frameId == "start-custom-map" && this->selectedOption == 7)
            {
                this->updateCustomMapIndex(-1);
            }
            else if (key == sf::Keyboard::Enter && this->frameId == "start-custom-map" && this->selectedOption == 8)
            {
                this->updateCustomMapIndex(1);
            }
            else if (key == sf::Keyboard::Enter && this->frameId == "start-custom-map" && this->selectedOption <= 6)
            {
                this->customMapSelect();
                this->saveHero();
                this->loadPlayers(manager);
                save::loadGameWorld(this->manager);
            }
        }

        /*SOUND*/
        else if (this->frameId == "controls-sound")
        {
            if (optionMoveTo == "music-volume-plus")
            {
                manager.volumeMusic++;
                if (manager.volumeMusic > 5)
                    manager.volumeMusic = 5;

                this->findModel("music-volume-model").model->animationName = "stand" + boost::lexical_cast<std::string>(manager.volumeMusic);
                if (manager.music->Playing)
                    manager.music->setVolume(manager.volumeMusic * this->manager->globalSettings.volumeMusic);
            }
            else if (optionMoveTo == "music-volume-minus")
            {
                manager.volumeMusic--;
                if (manager.volumeMusic < 0)
                    manager.volumeMusic = 0;

                this->findModel("music-volume-model").model->animationName = "stand" + boost::lexical_cast<std::string>(manager.volumeMusic);
                if (manager.music->Playing)
                    manager.music->setVolume(manager.volumeMusic * this->manager->globalSettings.volumeMusic);
            }
            else if (optionMoveTo == "general-volume-plus")
            {
                manager.volumeGeneral++;
                if (manager.volumeGeneral > 5)
                    manager.volumeGeneral = 5;

                this->findModel("general-volume-model").model->animationName = "stand" + boost::lexical_cast<std::string>(manager.volumeGeneral);
            }
            else if (optionMoveTo == "general-volume-minus")
            {
                manager.volumeGeneral--;
                if (manager.volumeGeneral < 0)
                    manager.volumeGeneral = 0;

                this->findModel("general-volume-model").model->animationName = "stand" + boost::lexical_cast<std::string>(manager.volumeGeneral);
            }
            else if (optionMoveTo == "sound-save")
            {
                this->saveOptions(this->frameId, &manager);
                this->manager->loadOptions();
                this->selectedOption = 0;
                this->changeFrame("options");
            }
            else if (optionMoveTo == "options")
            {
                this->selectedOption = 0;
                this->changeFrame("options");
            }
        }   

        /*GAME OVER*/
        else if (this->frameId == "game-over")
        {
            if (optionMoveTo == "try-again")
            {
                this->manager->unloadAllStages();
                this->loadPlayers(manager);
                if (!save::loadGameWorld(this->manager))
                {
                    this->saveHero();
                    this->loadPlayers(manager);
                    save::loadGameWorld(this->manager);
                }
            }
            
        }

        /*PAUSE*/
        else if (this->frameId == "pause")
        {
            if (optionMoveTo == "resume")
                this->manager->resumeGame();
        }

        /*KEYBINDING*/
        else if ((this->frameId == "controls-mouse" && optionMoveTo != "options-mouse-key") || 
                 (this->frameId == "controls-keyboard" && optionMoveTo != "options-keyboard-key") ||
                 (this->frameId == "controls-item" && optionMoveTo != "options-item-key"))
        {
            if ((this->frameId == "controls-keyboard" && optionMoveTo == "options-keyboard-save") || 
                (this->frameId == "controls-mouse" && optionMoveTo == "options-mouse-save") ||
                (this->frameId == "controls-item" && optionMoveTo == "options-item-save"))
                this->saveOptions(this->frameId);
            else if ((this->frameId == "controls-mouse" && optionMoveTo == "options-mouse-default") ||
                     (this->frameId == "controls-keyboard" && optionMoveTo == "options-keyboard-default") ||
                     (this->frameId == "controls-item" && optionMoveTo == "options-item-default"))
                this->resetMenuOptionValueToDefault(this->frameId);
            this->selectedOption = 0;
            this->resetMenuOptionValue(this->frameId);
            this->changeFrame("controls-movement");
        } 
        else if (((this->frameId == "controls-mouse" && optionMoveTo == "options-mouse-key") ||
                  (this->frameId == "controls-keyboard" && optionMoveTo == "options-keyboard-key")) ||
                  (this->frameId == "controls-item" && optionMoveTo == "options-item-key"))
        {
            this->keyPressWaiting = !this->keyPressWaiting;
            if (this->keyPressWaiting)
                this->labelPressKeyWait->setString(this->manager->language->getField("MAIN-MENU", "INFO-KEYBOARD-PRESS-WAIT"));      
        }
        else if (this->frameId == "controls-item" && optionMoveTo == "options-mouse-storage")
        {
            this->changeOptionValue("controls-item", 10, -this->getOptionValue("controls-item", 10) + 1);
        }
    }

    else if (((this->frameId == "controls-mouse" && optionMoveTo == "options-mouse-key") ||
              (this->frameId == "controls-keyboard" && optionMoveTo == "options-keyboard-key")) ||
              (this->frameId == "controls-item" && optionMoveTo == "options-item-key"))
    {
        this->changeOptionValueKey(this->frameId, this->selectedOption, key); 
    }
   
    return true;
}

bool Menu::optionSelectUpdate(bool forceUpdate)
{
    if (this->frameId == "start-select-hero" || forceUpdate)
    {
        if (this->heroLabelList.size() <= 0 || this->selectedOption < 0 || this->selectedOption > this->heroLabelList.size() - 1)
            return false;

        sf::Vector2f positionLabel(250.f, 575.f);
        sf::Vector2f positionLabelIncrease(350.f, 0.f);

        sf::Vector2f positionModel(210.f, 275.f);
        sf::Vector2f positionModelIncrease(350.f, 0.f);

        sf::Vector2f scaleModel(4.f, 4.f);

        int index = 0;

        for (auto& heroLabel : this->heroLabelList)
        {
            this->moveObject(heroLabel, sf::Vector2f(positionLabel.x + positionLabelIncrease.x * index, positionLabel.y + positionLabelIncrease.y * index));
            this->findLabel(heroLabel).visible = true;

            index++;
        }

        index = 0;

        for (auto& heroModel : this->heroModelList)
        {
            this->moveObject(heroModel, sf::Vector2f(positionModel.x + positionModelIncrease.x * index, positionModel.y + positionModelIncrease.y * index));
            this->findModel(heroModel).visible = true;
            this->findModel(heroModel).model->sprite->setScale(scaleModel);

            index++;
        }  
    }

    return true;
}

bool Menu::loadPlayers(Manager &manager)
{
    this->manager->generatePlayer("Player", playerType::ptHuman);
    this->manager->generatePlayer("CPU", playerType::ptCpu);

    return true;
}

bool Menu::loadGame(std::string filename)
{
    this->loadPlayers(*this->manager);
    this->manager->loadHud();
    this->manager->savefile = "";
    save::loadGameWorld(this->manager, filename);
    return true;
}

bool Menu::saveOptions(std::string frame, Manager *manager)
{
    json file = Json::loadFromFile("data/options/options.json");

    MenuOption option;
    for (auto &option : this->subOptions)
        if (option->frameId == frame)
            switch (option->optionType)
            {

                case (OptionType::otString):
                {
                    file[option->field] = option->label->getString();
                    break;
                }
                case (OptionType::otInteger):
                {
                    file[option->field] = option->value;
                    for (auto value : option->listValues)
                        if (value.value == option->value)
                            file[option->field] = value.realValue;
                    break;
                }
                case (OptionType::otBoolean):
                {
                    file[option->field] = (bool)option->value;
                    for (auto value : option->listValues)
                        if (value.value == option->value)
                            file[option->field] = (bool)value.realValue;
                    break;
                }
            }

    if (manager != nullptr)
    {
        file["sound-volume-general"] = manager->volumeGeneral;
        file["sound-volume-music"] = manager->volumeMusic;
        file["extra-modes"] = manager->globalSettings.extraModes;
        file["tutorial-started"] = manager->globalSettings.tutorialStarted;
    }

    if (this->manager->globalSettings.languageChanged)
        file["misc-language-changed"] = true;

    std::ofstream fileStream("data/options/options.json");
    fileStream << file;

    file.clear();

    return true;
}

bool Menu::saveHero()
{
    std::string heroName = this->heroFilenameList.at(this->selectedHero);

    if (heroName == "")
        return false;
    
    if (this->stageName == "")
        return false;

    save::newGame(this->manager, this->playerName, heroName, this->stageName);

    return true;
}

bool Menu::addOptionValue(std::string frame, int id, MenuOptionValue optionValue)
{
    for (auto &option : this->subOptions)
        if (option->frameId == frame && option->id == id)
            option->listValues.emplace_back(optionValue);
    return true;
}

bool Menu::changeOptionValue(std::string frame, int id, int value)
{
    for (auto &option : this->subOptions)
        if (option->frameId == frame && option->id == id)
        {
            bool valueFound = false;
            option->value = value;
            option->optionKeyType = OptionKeyType::oktNumber;

            for (auto optionValue : option->listValues)
                if (optionValue.value == option->value)
                {
                    option->label->setString(optionValue.description);
                    option->stringValue = optionValue.stringValue;
                    valueFound = true;
                    break;
                }

            if (!valueFound)
            {
                option->value = 0;

                for (auto optionValue : option->listValues)
                    if (optionValue.value == option->value)
                    {
                        option->label->setString(optionValue.description);
                        option->stringValue = optionValue.stringValue;
                        break;
                    }
            }
                                
        }

    return true;
}

bool Menu::checkOptionValueSwap(std::string frame, int id, int value, int olderValue, sf::String olderDescription, OptionKeyType optionKeyType)
{
    return false; //not used for now

    for (auto& optionIndex : this->subOptions)
        if (!(frame == optionIndex->frameId && id == optionIndex->id))
            if (optionIndex->value == value && optionIndex->optionKeyType == optionKeyType)
            {
                optionIndex->value = olderValue;
                optionIndex->label->setString(olderDescription);
            }

    return true;
}

bool Menu::changeOptionValueMouse(std::string frame, int id, sf::Event::MouseButtonEvent key)
{
    if (this->screenType == ScreenType::stCredits || !this->keyPressWaiting)
        return false;

    this->keyPressWaiting = false;
    std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string word = Keyboard::verifyButton(key);

    if (word != "")
        for (auto& option : this->subOptions)
            if (option->frameId == frame && option->id == id)
            {
                int olderValue = option->value;
                sf::String olderDescription = option->label->getString();
                option->value = alphabet.find(word);
                option->label->setString(word);
                option->optionKeyType = OptionKeyType::oktMouse;
                this->checkOptionValueSwap(frame, id, option->value, olderValue, olderDescription, option->optionKeyType);               
                break;
            }
        
    return (word != "");
}

bool Menu::changeOptionValueKey(std::string frame, int id, sf::Keyboard::Key key)
{
    if (this->screenType == ScreenType::stCredits || !this->keyPressWaiting)
        return false;

    this->keyPressWaiting = false;
    std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string word = Keyboard::verifyKey(key);

    if (word != "")
        for (auto& option : this->subOptions)
            if (option->frameId == frame && option->id == id)
            {
                int olderValue = option->value;
                sf::String olderDescription = option->label->getString();
                option->value = alphabet.find(word);
                option->label->setString(word);
                if (TextLib::numbersOnly(word))
                    option->optionKeyType = OptionKeyType::oktNumber;
                else
                    option->optionKeyType = OptionKeyType::oktKey;
                this->checkOptionValueSwap(frame, id, option->value, olderValue, olderDescription, option->optionKeyType);
                break;
            } 

    return (word != "");
}

int Menu::getOptionValue(std::string frame, int id)
{
    for (auto &option : this->subOptions)
        if (option->frameId == frame && option->id == id)
            return option->value;
    return 0;
}

std::string Menu::getOptionValueString(std::string frame, int id)
{
    for (auto& option : this->subOptions)
        if (option->frameId == frame && option->id == id)
            return option->stringValue;
    return "";
}

std::string Menu::getOptionMoveTo(std::string frame, int index)
{
    int selectedIndex = 0;

    for (auto& option : this->options)
    {
        if (frame == option->frameId)
        {
            if (selectedIndex == index)
                return option->moveTo;
            selectedIndex++;
        }  
    }

    return "";
}

int Menu::findOptionValue(sf::String description, std::string fieldType)
{
    if (fieldType == "")
        return -1;

    for (auto& item : this->subOptions)
        for (auto& value : item->listValues)
            if (value.description == description && value.fieldType == fieldType)
                return value.value;      
            
    return -1;
}

MenuOption* Menu::addOption(std::string frame,
                            std::string description, 
                            sf::Vector2f position, 
                            int fontSize, 
                            std::string name, 
                            bool hoverEvent, 
                            int size,
                            std::string group,
                            std::string tag,
                            bool visible,
                            bool center,
                            std::string moveTo)
{
    if (size <= 0)
        size = description.length();

    sf::Text *text = new sf::Text;
    this->createLabel(text, TextLib::fixedSize(description, size), fontSize, position);
    FrameText& frameText = addLabelClass(*text, frame, name, group, tag, ScreenType::stMenu, visible, 0, center);

    MenuOption* option = new MenuOption();

    option->label = text;
    option->id = this->optionCount;
    option->frameId = frame;
    option->hoverEvent = hoverEvent;
    option->name = name;
    option->originalColor = sf::Color(255, 255, 255, 255);
    option->position = position;
    option->moveTo = moveTo;

    this->optionCount++;

    this->options.emplace_back(option);

    return option;
}

bool Menu::updateLastOptionDescription()
{
    for (auto& value : this->subOptions.back()->listValues)
        if (value.value == this->subOptions.back()->value)
        {
            this->subOptions.back()->label->setString(value.description);
            return true;
        }
            
    return false;
}

bool Menu::loadCampaign()
{
    this->manager->worldMap->seed = 0;
    this->manager->worldMap->generateSeed();
    this->stageName = constant::getField(this->manager->constantList, "CAMPAIGN-START");
    this->manager->globalSettings.gameMode = this->getOptionValueString("start-settings", 0);
    this->manager->globalSettings.hardcore = this->getOptionValue("start-settings", 50);
    this->saveHero();
    this->loadPlayers(*this->manager);
    save::loadGameWorld(this->manager);

    return true;
}

bool Menu::resetMenuOptionPosition()
{
    for (auto& option : this->subOptions)
    {
        if (option->label)
            option->label->setPosition(option->position);
    }
    return true;
}

bool Menu::resetMenuOptionValueToDefault(std::string frameId)
{
    json file = Json::loadFromFile("data/options/options-default.json");

    for (auto& option : this->subOptions)
        if (option->frameId == frameId)
            this->loadOptionValue(option->description, option->field, file, option->optionType, option);

    file.clear();
    this->saveOptions(frameId, this->manager);
    return true;
}

bool Menu::resetMenuOptionValue(std::string frameId)
{
    json file = Json::loadFromFile("data/options/options.json");
    
    for (auto& option : this->subOptions)
        if (option->frameId == frameId)
            this->loadOptionValue(option->description, option->field, file, option->optionType, option);   

    file.clear();

    return true;
}

bool Menu::loadOptionValue(std::string description, std::string field, json& file, OptionType optionType, MenuOption* option)
{
    switch (optionType)
    {
        case (OptionType::otString):
        {
            option->label->setString(file.value(field, description));

            std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
            std::string word = Json::getString(file[field]);

            option->optionKeyType = OptionKeyType::oktKey;
            if (description == "Mouse-Left" || description == "Mouse-Right" || description == "Mouse-Middle")
                option->optionKeyType = OptionKeyType::oktMouse;
            if (word == "")
            {
                word = description;
            }  
            option->value = alphabet.find(word);
            break;
        }

        case (OptionType::otInteger):
        {
            option->label->setString(std::to_string(file.value(field, 0)));
            option->value = file.value(field, 0);
            option->optionKeyType = OptionKeyType::oktNumber;
            break;
        }

        case (OptionType::otBoolean):
        {
            option->label->setString(std::to_string(file.value(field, 0)));
            option->value = file.value(field, 0);
            option->optionKeyType = OptionKeyType::oktNone;
            break;
        }
    }

    if (description == "[]")
        switch (option->value)
        {
            case 1:
            {
                option->label->setString("[X]");
                option->optionKeyType = OptionKeyType::oktNone;
                break;
            }
            case 0:
            {
                option->label->setString("[ ]");
                option->optionKeyType = OptionKeyType::oktNone;
                break;
            }
        }

    return true;
}

MenuOption* Menu::addSubOption(std::string frame,
                               std::string description,
                               std::string field,
                               sf::Vector2f position,
                               json &file,
                               int fontSize,
                               OptionType optionType,
                               std::string name, 
                               std::string group, 
                               std::string tag)
{
    sf::Text *text = new sf::Text;
    this->createLabel(text, description, fontSize, position);
    FrameText& frameText = addLabelClass(*text, frame, name, group, tag);
    text->setFillColor(sf::Color(255, 255, 0, 255));

    MenuOption* option = new MenuOption();

    option->label = text;
    option->field = field;
    option->id = this->optionCount;
    option->frameId = frame;
    option->optionType = optionType;
    option->originalColor = sf::Color(255, 255, 255, 255);
    option->value = 0;
    option->position = position;
    option->description = description;

    this->loadOptionValue(description, field, file, optionType, option);

    this->optionCount++;
    this->subOptions.emplace_back(option);

    return option;
}

bool Menu::loadMenuMaps()
{
    json jsonFile = Json::loadFromFile("data/options/constants.json");

    this->menuMaps.clear();
    this->musicList.clear();

    std::string dataGroup = "MENU-MAP";

    for (int fieldIndex = 0; fieldIndex < jsonFile[dataGroup].size(); fieldIndex++)
        this->menuMaps.push_back(MenuMap{ Json::getString(jsonFile[dataGroup][fieldIndex].value("map", "")), 
                                          sf::Vector2f(jsonFile[dataGroup][fieldIndex].value("x", 0.f), jsonFile[dataGroup][fieldIndex].value("y", 0.f)),
                                          sf::Vector2f(jsonFile[dataGroup][fieldIndex].value("x-max", 0.f), 
                                                       jsonFile[dataGroup][fieldIndex].value("y-max", 0.f)),
                                          jsonFile[dataGroup][fieldIndex].value("duration", 0.f)});

   dataGroup = "MENU-MUSIC";

    for (int fieldIndex = 0; fieldIndex < jsonFile[dataGroup].size(); fieldIndex++)
        this->musicList.push_back(Json::getString(jsonFile[dataGroup][fieldIndex].value("value", "")));

    jsonFile.clear();
    return true;
}

bool Menu::selectMenuMap()
{
    MenuMap map = this->menuMaps.at(rand() % this->menuMaps.size());  
    this->manager->worldMap->loadMap(*this->manager, map.name, false, MapLoadType::mltMenu, map.position);
    this->menuMapSelected = map;

    if (map.duration > 0.f)
    {
        this->manager->viewPosition.x = 0.f - (this->manager->resolution.x / 2);
        this->manager->viewPosition.y = 0.f - (this->manager->resolution.y / 2);
        this->manager->setCameraTimer(this->menuMapSelected.duration, this->menuMapSelected.positionMax);
        this->menuScreenPosition = sf::Vector2f(0.f, 0.f);
    }
        
    return true;
}

bool Menu::loadCredits(sf::Vector2f screenEdge)
{
    this->creditsFrameList =
    {
        "credits-initialization",
        "boltcraft-version",
        "engine",
        "created-by",
        "testers",
        "gameplay-feedback",
        "features-feedback",
        "art-feedback",
        "music-feedback",
        "legacy-testers",
        "libraries",
        "tools",
        "websites",
        "special-thanks-to",
        "translation",
        "thank-you",
        "the-end"
    };

    this->listCredits = 
    {
        /**/                  "",
        /*version*/           "2.44 - Redux Edition",
        /*engine*/            "",
        /*created-by*/        "Mence",
        /*testers*/           "Tobi\nSuco de Fruta\nDaParasite\nMarcosGameDev\nSenhorDino",
        /*gameplay feedback*/ "Tobi\nDaParasite\nMarcosGameDev\nSenhorDino",
        /*features feedback*/ "DaParasite\nMarcosGameDev\nSenhorDino",
        /*art feedback*/      "Tobi",
        /*music feedback*/    "Tobi\nDaParasite",
        /*legacy testers*/    "Alexandre Ikeda\nSenhorDino\nTobi\nMarcosGameDev\nSuco de Fruta\nYamiFugetsu",
        /*libraries*/         "SFML\nCandleLight\nnlohmann-json\nboost",
        /*tools*/             "GIMP\nLibreSprite\nSynthFont\nVSCodium",
        /*websites*/          "freesound.com\nitch.io",
        /*special-thanks-to*/ "",
        /*translation*/       "",
        /*thank-you*/         "",
        /*the-end*/           ""
    };
    
    int index = 0;
    for (auto& name : this->listCredits)
    {
        this->addLabelComplete(name,
                               this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 500.f), this->creditsFrameList.at(index),
                               "", 0, "", "", ScreenType::stCredits);
        index++;
    }   

    index = 0;

    this->addModel("interface/logo", sf::Vector2f(screenEdge.x + 250.f, 400.f), 1.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);
    this->listCreditsCaption.emplace_back("");

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "VERSION"), 
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "VERSION", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "VERSION"));

    this->addModel("environment/portal", sf::Vector2f(screenEdge.x + 700.f, 750.f), 1.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addModel("interface/monolith-logo", sf::Vector2f(screenEdge.x + 250.f, 200.f), 1.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);
    this->listCreditsCaption.emplace_back("");

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "CREATED-BY"), 
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "CREATED-BY", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "CREATED-BY"));

    this->addModel("unit/hunter", sf::Vector2f(screenEdge.x + 600.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "TESTERS"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "TESTERS", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "TESTERS"));

    this->addModel("unit/warrior", sf::Vector2f(screenEdge.x + 600.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);
    this->addModel("unit/mage", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "GAMEPLAY-FEEDBACK"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "GAMEPLAY-FEEDBACK", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "GAMEPLAY-FEEDBACK"));

    this->addModel("unit/skeleton", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "FEATURES-FEEDBACK"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "FEATURES-FEEDBACK", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "FEATURES-FEEDBACK"));

    this->addModel("unit/chicken", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "ART-FEEDBACK"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "ART-FEEDBACK", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "ART-FEEDBACK"));

    this->addModel("unit/beetle-spitter", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "MUSIC-FEEDBACK"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "MUSIC-FEEDBACK", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "MUSIC-FEEDBACK"));

    this->addModel("unit/rogue", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "LEGACY-TESTERS"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "LEGACY-TESTERS", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "LEGACY-TESTERS"));

    this->addModel("unit/dummy", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "LIBRARIES"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "LIBRARIES", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "LIBRARIES"));

    this->addModel("unit/mushroom-villager-blue", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "TOOLS"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "TOOLS", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "TOOLS"));

    this->addModel("unit/golden-chest", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "WEBSITES"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "WEBSITES", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "WEBSITES"));

    this->addModel("unit/necromancer", sf::Vector2f(screenEdge.x + 800.f, 600.f), 4.f, this->creditsFrameList.at(index), "", "", true, ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "SPECIAL-THANKS-TO"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "SPECIAL-THANKS-TO", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "SPECIAL-THANKS-TO"));

    this->addLabelComplete(this->manager->language->getField("CREDITS", "YOU"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 500.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "YOU", ScreenType::stCredits);

    index++;

    this->addLabelComplete(this->manager->language->getField("CREDITS", "TRANSLATION-BY"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 400.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "TRANSLATION-BY", ScreenType::stCredits);
    this->labels.back().label->setColor(sf::Color::Yellow);
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "TRANSLATION-BY"));

    this->addLabelComplete(this->manager->language->getField("CREDITS", "TRANSLATION-AUTHOR"),
                           this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x, 500.f), this->creditsFrameList.at(index),
                           "", 0, "CREDITS", "TRANSLATION-AUTHOR", ScreenType::stCredits);

    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "THANK-YOU"));
    this->listCreditsCaption.emplace_back(this->manager->language->getField("CREDITS", "THE-END"));

    return true;
}

bool Menu::loadHeroesDescription()
{
    this->heroDescriptionList.clear();

    std::vector<std::string> fileList = SearchLib::getFileList("characters/heroes", ".json");

    int heroCount = 0;

    for (auto& filename : fileList)
    {
        json file = Json::loadFromFile("data/characters/heroes/" + filename + ".json");

        heroDescriptionList.emplace_back(this->manager->language->getField("HUD", file.value("caption-menu", "UNKNOWN") + "-DESCRIPTION"));

        heroCount++;

        if (this->heroPageLimit <= heroCount)
            break;
    }

    return true;
}

bool Menu::loadHeroes(sf::Vector2f screenEdge)
{
    this->heroList.clear();
    this->heroFilenameList.clear();
    this->heroModelList.clear();
    this->heroLabelList.clear();
    this->heroDescriptionList.clear();

    int heroCount = 0;

    std::vector<std::string> fileList = SearchLib::getFileList("characters/heroes", ".json");

    FrameModel editModel;
    sf::Vector2f edgeSum(0.f, 0.f), edgePerLevel(0.f, 0.f);
    
    for (auto& filename : fileList)
    {
        json file = Json::loadFromFile("data/characters/heroes/" + filename + ".json");
        
        this->addOption("start-select-hero", this->manager->language->getField("MAIN-MENU", file.value("caption-menu", "UNKNOWN")),
                           sf::Vector2f(screenEdge.x + edgeSum.x + 530.f, 575.f + edgeSum.y),
                           this->manager->fontSizeMenuNormal,
                           file.value("caption-menu", "UNKNOWN") + "-label", 
                           true, 
                           0, 
                           "MAIN-MENU", 
                           file.value("caption-menu", "UNKNOWN"), true);

         editModel = this->addModel(file.value("texture", ""),
                                    sf::Vector2f(screenEdge.x, 350.f),
                                    4.f,
                                    "start-select-hero",
                                    file.value("caption-menu", "UNKNOWN") + "-model",
                                    "",
                                    false);
         editModel.transition->type = TransitionType::ttRightToLeft;

         heroList.emplace_back(file.value("caption-menu", "UNKNOWN"));
         heroFilenameList.emplace_back("characters/heroes/" + filename);
         heroLabelList.emplace_back(file.value("caption-menu", "UNKNOWN") + "-label");
         heroModelList.emplace_back(file.value("caption-menu", "UNKNOWN") + "-model");
         heroDescriptionList.emplace_back(this->manager->language->getField("HUD", file.value("caption-menu", "UNKNOWN") + "-DESCRIPTION"));
        
        edgeSum = sf::Vector2f(edgeSum.x + edgePerLevel.x, edgeSum.y + edgePerLevel.y);
        heroCount++;

        if (this->heroPageLimit <= heroCount)
            break;
    }

    if (this->heroList.size() < this->heroPageLimit)
        this->heroPageLimit = this->heroList.size();

    this->optionCount = this->heroPageLimit;

    return true;
}

bool Menu::load(std::string menu)
{
    this->name = menu;

    json jsonFile = Json::loadFromFile("data/options/constants.json");

    this->optionCount = 0;

    sf::Vector2f screenEdge(jsonFile["MENU-BUILD-CONFIG"][0].value("screen-edge-x", 0.f), jsonFile["MENU-BUILD-CONFIG"][0].value("screen-edge-y", 0.f));

    std::string dataGroup = "MENU-BUILD-LABELS";
    for (int fieldIndex = 0; fieldIndex < jsonFile[dataGroup].size(); fieldIndex++)
    {
        if (!(jsonFile[dataGroup][fieldIndex].value("enabled", true)))
            continue;

        this->addLabelComplete(this->manager->language->getField(Json::getString(jsonFile[dataGroup][fieldIndex].value("category", "")), Json::getString(jsonFile[dataGroup][fieldIndex].value("fieldname", ""))),
                               jsonFile[dataGroup][fieldIndex].value("font-size", this->manager->fontSizeMenuNormal),
                               sf::Vector2f(screenEdge.x + jsonFile[dataGroup][fieldIndex].value("x", 0.f), jsonFile[dataGroup][fieldIndex].value("y", 0.f)),
                               Json::getString(jsonFile[dataGroup][fieldIndex].value("frame", "")), 
                               Json::getString(jsonFile[dataGroup][fieldIndex].value("name", "")), 
                               jsonFile[dataGroup][fieldIndex].value("size", 0),
                               Json::getString(jsonFile[dataGroup][fieldIndex].value("category", "")),
                               Json::getString(jsonFile[dataGroup][fieldIndex].value("fieldname", "")), 
                               (Json::getString(jsonFile[dataGroup][fieldIndex].value("category", ""))) == "credits" ? ScreenType::stCredits : ScreenType::stMenu, 
                               jsonFile[dataGroup][fieldIndex].value("center", false));

        this->changeLabelColor(Json::getString(jsonFile[dataGroup][fieldIndex].value("name", "")), sf::Color(jsonFile[dataGroup][fieldIndex].value("red", 255), 
                                                                                                             jsonFile[dataGroup][fieldIndex].value("green", 255), 
                                                                                                             jsonFile[dataGroup][fieldIndex].value("blue", 255), 
                                                                                                             jsonFile[dataGroup][fieldIndex].value("alpha", 255)));
    }
        
    dataGroup = "MENU-BUILD-ITEMS";
    for (int fieldIndex = 0; fieldIndex < jsonFile[dataGroup].size(); fieldIndex++)
    {
        if (!(jsonFile[dataGroup][fieldIndex].value("enabled", true)))
            continue;

        this->optionCount = (jsonFile[dataGroup][fieldIndex].value("reset", false)) ? 0 : this->optionCount;

        this->addOption(Json::getString(jsonFile[dataGroup][fieldIndex].value("frame", "")),
                        this->manager->language->getField(Json::getString(jsonFile[dataGroup][fieldIndex].value("category", "")), Json::getString(jsonFile[dataGroup][fieldIndex].value("fieldname", ""))),
                        sf::Vector2f(screenEdge.x + jsonFile[dataGroup][fieldIndex].value("x", 0.f), jsonFile[dataGroup][fieldIndex].value("y", 0.f)),
                        jsonFile[dataGroup][fieldIndex].value("font-size", this->manager->fontSizeMenuNormal),
                        Json::getString(jsonFile[dataGroup][fieldIndex].value("name", "")),
                        jsonFile[dataGroup][fieldIndex].value("hover-event", false),
                        jsonFile[dataGroup][fieldIndex].value("size", 0),
                        Json::getString(jsonFile[dataGroup][fieldIndex].value("category", "")),
                        Json::getString(jsonFile[dataGroup][fieldIndex].value("fieldname", "")),
                        jsonFile[dataGroup][fieldIndex].value("visible", true),
                        jsonFile[dataGroup][fieldIndex].value("center", false),
                        Json::getString(jsonFile[dataGroup][fieldIndex].value("move-to", "")));
    } 


    this->addModel("interface/logo", sf::Vector2f(screenEdge.x + 650.f, 34.f), 1.00f, "", "game-model", "", true, ScreenType::stMenu, true);

    this->addLabelComplete(this->manager->globalSettings.author + " - " + this->manager->globalSettings.version, 
                           this->manager->fontSizeMenuTiny, 
                           sf::Vector2f(screenEdge.x + jsonFile["MENU-BUILD-CONFIG"][1].value("author-x", 0.f), jsonFile["MENU-BUILD-CONFIG"][1].value("author-y", 0.f)),
                           "", 
                           "author-caption", 
                           0, 
                           "", 
                           "", 
                           ScreenType::stMenu, 
                           true);

    this->addLabelComplete(this->manager->language->getField("LOADING", "CAPTION"), 
                           this->manager->fontSizeMenuLarge, 
                           sf::Vector2f(screenEdge.x + 50.f + this->manager->getWindowDimension().width / 2.f, this->manager->getWindowDimension().height / 2.f + 200.f), 
                           "loading", 
                           "", 
                           0, 
                           "LOADING", 
                           "CAPTION");
    this->labels.back().transition->enabled = false;

    this->changeLabelColor("author-caption", sf::Color(jsonFile["MENU-BUILD-CONFIG"][1].value("red", 255), 
                                                       jsonFile["MENU-BUILD-CONFIG"][1].value("green", 255), 
                                                       jsonFile["MENU-BUILD-CONFIG"][1].value("blue", 255), 
                                                       jsonFile["MENU-BUILD-CONFIG"][1].value("alpha", 255)));

    this->addModel("interface/sword", sf::Vector2f(screenEdge.x + 600.f, 300.f), 6.f, "controls-mouse", "controls-weapon-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/spell", sf::Vector2f(screenEdge.x + 900.f, 300.f), 1.f, "controls-mouse", "controls-spells-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/rest", sf::Vector2f(screenEdge.x + 250.f, 575.f), 3.f, "controls-mouse", "controls-rest-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/interact", sf::Vector2f(screenEdge.x + 600.f, 550.f), 2.f, "controls-mouse", "controls-interact-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/bag-icon", sf::Vector2f(screenEdge.x + 950.f, 575.f), 4.f, "controls-mouse", "controls-bag-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 300.f, 730.f), 4.f, "controls-mouse", "controls-back-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 900.f, 730.f), 4.f, "controls-mouse", "controls-save-frame", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 640.f, 730.f), 4.f, "controls-mouse", "controls-save-frame-joystick", "", true, ScreenType::stMenu, true);

    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 300.f, 730.f), 4.f, "controls-item", "controls-back-frame-item", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 900.f, 730.f), 4.f, "controls-item", "controls-save-frame-item", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 200.f, 325.f), 4.f, "controls-item", "controls-frame-item-0", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 300.f, 325.f), 4.f, "controls-item", "controls-frame-item-1", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 400.f, 325.f), 4.f, "controls-item", "controls-frame-item-2", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 500.f, 325.f), 4.f, "controls-item", "controls-frame-item-3", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 600.f, 325.f), 4.f, "controls-item", "controls-frame-item-4", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 700.f, 325.f), 4.f, "controls-item", "controls-frame-item-5", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 800.f, 325.f), 4.f, "controls-item", "controls-frame-item-6", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 900.f, 325.f), 4.f, "controls-item", "controls-frame-item-7", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 1000.f, 325.f), 4.f, "controls-item", "controls-frame-item-8", "", true, ScreenType::stMenu);
    this->addModel("interface/item", sf::Vector2f(screenEdge.x + 1100.f, 325.f), 4.f, "controls-item", "controls-frame-item-9", "", true, ScreenType::stMenu);
    this->addModel("interface/auto-sort", sf::Vector2f(screenEdge.x + 200.f, 600.f), 2.f, "controls-item", "controls-auto-sort-frame-item", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 640.f, 730.f), 4.f, "controls-item", "controls-save-frame-joystick", "", true, ScreenType::stMenu, true);

    this->addModel("interface/joystick", sf::Vector2f(screenEdge.x + 200.f, 300.f), 4.f, "controls-keyboard", "controls-joystick-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/sword", sf::Vector2f(screenEdge.x + 600.f, 300.f), 6.f, "controls-keyboard", "controls-weapon-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/spell", sf::Vector2f(screenEdge.x + 900.f, 300.f), 1.f, "controls-keyboard", "controls-spells-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/rest", sf::Vector2f(screenEdge.x + 250.f, 575.f), 3.f, "controls-keyboard", "controls-rest-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/interact", sf::Vector2f(screenEdge.x + 600.f, 550.f), 2.f, "controls-keyboard", "controls-interact-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/bag-icon", sf::Vector2f(screenEdge.x + 950.f, 575.f), 4.f, "controls-keyboard", "controls-bag-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 300.f, 730.f), 4.f, "controls-keyboard", "controls-back-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 900.f, 730.f), 4.f, "controls-keyboard", "controls-save-frame-joystick", "", true, ScreenType::stMenu);
    this->addModel("interface/sphere", sf::Vector2f(screenEdge.x + 640.f, 730.f), 4.f, "controls-keyboard", "controls-save-frame-joystick", "", true, ScreenType::stMenu, true);

    this->optionCount = 0;
    this->loadHeroes(screenEdge);
    this->addOption("start-select-hero", this->manager->language->getField("MAIN-MENU", "BACK"), sf::Vector2f(screenEdge.x + 575.f, 700.f), this->manager->fontSizeMenuNormal, "", true, 0, "MAIN-MENU", "BACK");

    this->optionCount = 0;
    MenuOptionValue optionValue;
    json file = Json::loadFromFile("data/options/options.json");

    auto languageList = SearchLib::getFileList("text", ".json", false);
    int indexItem = 0;
    MenuOption *languageOption = this->addSubOption("options", "", "misc-language", sf::Vector2f(screenEdge.x + 640.f, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "language-value");
    for (auto& item : languageList)
    {
        optionValue.description = item;
        optionValue.value = indexItem;
        optionValue.realValue = indexItem;
        optionValue.fieldType = "language-value";
        this->addOptionValue("options", 0, optionValue);
        indexItem++;
    }

    this->findLabel("language-value").center = true;

    languageOption->value = this->findOptionValue(languageOption->label->getString(), "language-value");

    this->optionCount = 0;
    indexItem = 0;
    MenuOption* languageOptionStart = this->addSubOption("options-start", "", "misc-language", sf::Vector2f(screenEdge.x + 640.f, -450.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "language-value-start");
    for (auto& item : languageList)
    {
        optionValue.description = item;
        optionValue.value = indexItem;
        optionValue.realValue = indexItem;
        optionValue.fieldType = "language-value";
        this->addOptionValue("options-start", 0, optionValue);
        indexItem++;
    }

    this->findLabel("language-value-start").center = true;

    languageOptionStart->value = this->findOptionValue(languageOptionStart->label->getString(), "language-value");

    this->optionCount = 0;
    this->addSubOption("controls-mouse", "Mouse-Left", "control-weapon-primary", sf::Vector2f(screenEdge.x, 300.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "weapon-value");
    this->addSubOption("controls-mouse", "Q", "control-alpha", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "alpha-value");
    this->addSubOption("controls-mouse", "W", "control-beta", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "beta-value");
    this->addSubOption("controls-mouse", "E", "control-gamma", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "gamma-value");
    this->addSubOption("controls-mouse", "R", "control-delta", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "delta-value");
    this->addSubOption("controls-mouse", "T", "control-omega", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "omega-value");
    this->addSubOption("controls-mouse", "Z", "control-rest", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "rest-value");
    this->addSubOption("controls-mouse", "V", "control-interact", sf::Vector2f(screenEdge.x, 450.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "interact-value");
    this->addSubOption("controls-mouse", "G", "control-storage", sf::Vector2f(screenEdge.x, 450.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "storage-value");

    this->optionCount = 0;
    this->addSubOption("controls-item", "1", "control-item-0", sf::Vector2f(screenEdge.x, 300.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-0-value");
    this->addSubOption("controls-item", "2", "control-item-1", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-1-value");
    this->addSubOption("controls-item", "3", "control-item-2", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-2-value");
    this->addSubOption("controls-item", "4", "control-item-3", sf::Vector2f(screenEdge.x, 450.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-3-value");
    this->addSubOption("controls-item", "5", "control-item-4", sf::Vector2f(screenEdge.x, 500.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-4-value");
    this->addSubOption("controls-item", "6", "control-item-5", sf::Vector2f(screenEdge.x, 300.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-5-value");
    this->addSubOption("controls-item", "7", "control-item-6", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-6-value");
    this->addSubOption("controls-item", "8", "control-item-7", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-7-value");
    this->addSubOption("controls-item", "9", "control-item-8", sf::Vector2f(screenEdge.x, 450.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-8-value");
    this->addSubOption("controls-item", "0", "control-item-9", sf::Vector2f(screenEdge.x, 500.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "item-9-value");
    this->addSubOption("controls-item", "[]", "control-auto-sort-activable-items", sf::Vector2f(screenEdge.x, 600.f), file, this->manager->fontSizeMenuTiny, OptionType::otBoolean, "auto-sort-item-value");

    optionValue.description = "[ ]";
    optionValue.value = 0;
    optionValue.realValue = 0;
    this->addOptionValue("controls-item", 10, optionValue);
    optionValue.description = "[X]";
    optionValue.value = 1;
    optionValue.realValue = 1;
    this->addOptionValue("controls-item", 10, optionValue);

    this->optionCount = 0;
    this->addSubOption("controls-keyboard", "W", "control-move-up-joystick", sf::Vector2f(screenEdge.x, 300.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "up-value-joystick");
    this->addSubOption("controls-keyboard", "A", "control-move-left-joystick", sf::Vector2f(screenEdge.x, 325.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "left-value-joystick");
    this->addSubOption("controls-keyboard", "D", "control-move-right-joystick", sf::Vector2f(screenEdge.x, 325.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "right-value-joystick");
    this->addSubOption("controls-keyboard", "S", "control-move-down-joystick", sf::Vector2f(screenEdge.x, 350.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "down-value-joystick");
    this->addSubOption("controls-keyboard", "Mouse-Left", "control-weapon-primary-joystick", sf::Vector2f(screenEdge.x, 425.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "weapon-value-joystick");
    this->addSubOption("controls-keyboard", "Mouse-Right", "control-alpha-joystick", sf::Vector2f(screenEdge.x, 475.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "alpha-value-joystick");
    this->addSubOption("controls-keyboard", "E", "control-beta-joystick", sf::Vector2f(screenEdge.x, 475.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "beta-value-joystick");
    this->addSubOption("controls-keyboard", "R", "control-gamma-joystick", sf::Vector2f(screenEdge.x, 475.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "gamma-value-joystick");
    this->addSubOption("controls-keyboard", "D", "control-delta-joystick", sf::Vector2f(screenEdge.x, 525.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "delta-value-joystick");
    this->addSubOption("controls-keyboard", "C", "control-omega-joystick", sf::Vector2f(screenEdge.x, 525.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otString, "omega-value-joystick");
    this->addSubOption("controls-keyboard", "Q", "control-rest-joystick", sf::Vector2f(screenEdge.x, 525.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "rest-value-joystick");
    this->addSubOption("controls-keyboard", "V", "control-interact-joystick", sf::Vector2f(screenEdge.x, 575.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "interact-value-joystick");
    this->addSubOption("controls-keyboard", "G", "control-storage-joystick", sf::Vector2f(screenEdge.x, 575.f), file, this->manager->fontSizeMenuTiny, OptionType::otString, "storage-value-joystick");

    this->optionCount = 0;
    this->addSubOption("controls-movement", "", "control-mode", sf::Vector2f(-2.f, 300.f), file, this->manager->fontSizeMenuVerySmall, OptionType::otInteger, "control-mode-value");
    this->findLabel("control-mode-value").center = true;
    optionValue.description = this->manager->language->getField("MAIN-MENU", "OPTIONS-CONTROLS-TYPE-MOUSE");
    optionValue.value = 0;
    optionValue.realValue = 0;
    optionValue.descriptionLanguageGroup = "MAIN-MENU";
    optionValue.descriptionLanguageField = "OPTIONS-CONTROLS-TYPE-MOUSE";
    this->addOptionValue("controls-movement", 0, optionValue);
    optionValue.description = this->manager->language->getField("MAIN-MENU", "OPTIONS-CONTROLS-TYPE-ARROW");
    optionValue.value = 1;
    optionValue.realValue = 1;
    optionValue.descriptionLanguageGroup = "MAIN-MENU";
    optionValue.descriptionLanguageField = "OPTIONS-CONTROLS-TYPE-ARROW";
    this->addOptionValue("controls-movement", 0, optionValue);
    this->updateLastOptionDescription();

    this->optionCount = 0;
    this->addSubOption("start-settings", "", "game-settings", sf::Vector2f(-2.f, 400.f), file, this->manager->fontSizeMenuNormal, OptionType::otInteger, "game-settings-value");
    this->findLabel("game-settings-value").center = true;

    json fileGameMode = Json::loadFromFile("data/options/constants.json");

    for (int index = 0; index < fileGameMode["GAME-MODE"].size(); index++)
    {
        optionValue.description = this->manager->language->getField("GAME-MODE", fileGameMode["GAME-MODE"][index].value("mode-name", "?"));
        optionValue.value = index;
        optionValue.realValue = index;
        optionValue.stringValue = fileGameMode["GAME-MODE"][index].value("keyword", "");
        optionValue.fieldType = "game-mode-value";
        optionValue.descriptionLanguageGroup = "GAME-MODE";
        optionValue.descriptionLanguageField = fileGameMode["GAME-MODE"][index].value("mode-name", "?");
        this->addOptionValue("start-settings", 0, optionValue);
    }
    this->updateLastOptionDescription();

    this->optionCount = 50;
    optionValue.descriptionLanguageGroup = "";
    optionValue.descriptionLanguageField = "";
    optionValue.fieldType = "";
    optionValue.stringValue = "";

    this->addSubOption("start-settings", "[]", "hardcore", sf::Vector2f(screenEdge.x, 500.f), file, this->manager->fontSizeMenuNormal, OptionType::otBoolean, "hardcore-value");

    optionValue.description = "[ ]";
    optionValue.value = 0;
    optionValue.realValue = 0;
    this->addOptionValue("start-settings", 50, optionValue);
    optionValue.description = "[X]";
    optionValue.value = 1;
    optionValue.realValue = 1;
    this->addOptionValue("start-settings", 50, optionValue);

    fileGameMode.clear();

    this->optionCount = 0;
    optionValue.descriptionLanguageGroup = "";
    optionValue.descriptionLanguageField = "";
    optionValue.fieldType = "";
    optionValue.stringValue = "";

    this->addSubOption("controls-video", "[]", "video-fullscreen", sf::Vector2f(screenEdge.x, 400.f), file, this->manager->fontSizeMenuNormal, OptionType::otBoolean, "fullscreen-value");

    optionValue.description = "[ ]";
    optionValue.value = 0;
    optionValue.realValue = 0;
    this->addOptionValue("controls-video",0, optionValue);
    optionValue.description = "[X]";
    optionValue.value = 1;
    optionValue.realValue = 1;
    this->addOptionValue("controls-video",0, optionValue);

    FrameModel editModel;

    this->optionCount = 0;

    this->addLabelComplete(this->manager->language->getField("MAIN-MENU",
                                                             "LOAD-GAME-TITLE"),
                                                             this->manager->fontSizeMenuNormal,
                                                             sf::Vector2f(screenEdge.x + 300.f, 300.f),
                                                             "load-game",
                                                             "load-game-title-caption", 
                                                             0, 
                                                             "MAIN-MENU",
                                                             "LOAD-GAME-TITLE");
    this->changeLabelColor("load-game-title-caption", sf::Color(255, 255, 0, 255));

    this->saveOptionsList.clear();
    this->saveOptionsDeleteList.clear();
    this->saveOptionsLabelList.clear();
    
    this->saveOptionsList.emplace_back(this->addOption("load-game",
                                                       "", sf::Vector2f(screenEdge.x + 300.f, 350.f),
                                                       this->manager->fontSizeMenuTiny, "save-label-1", true));
    this->saveOptionsList.emplace_back(this->addOption("load-game",
                                                       "", sf::Vector2f(screenEdge.x + 300.f, 425.f),
                                                       this->manager->fontSizeMenuTiny, "save-label-2", true));
    this->saveOptionsList.emplace_back(this->addOption("load-game",
                                                       "", sf::Vector2f(screenEdge.x + 300.f, 500.f),
                                                       this->manager->fontSizeMenuTiny, "save-label-3", true));
    this->saveOptionsList.emplace_back(this->addOption("load-game",
                                                       "", sf::Vector2f(screenEdge.x + 300.f, 575.f),
                                                       this->manager->fontSizeMenuTiny, "save-label-4", true));
    this->saveOptionsList.emplace_back(this->addOption("load-game",
                                                       "", sf::Vector2f(screenEdge.x + 300.f, 650.f),
                                                       this->manager->fontSizeMenuTiny, "save-label-5", true));
    
    for (auto& option : this->saveOptionsList)
        this->changeOptionColor(option, sf::Color(255, 255, 255, 255));

    this->addOption("load-game", "[<<]", sf::Vector2f(screenEdge.x + 200.f, 725.f), this->manager->fontSizeMenuTiny, "previous-page-caption-load");
    this->addOption("load-game", "[>>]", sf::Vector2f(screenEdge.x + 350.f, 725.f), this->manager->fontSizeMenuTiny, "next-page-caption-load");
    this->addOption("load-game", this->manager->language->getField("MAIN-MENU", "BACK"), sf::Vector2f(screenEdge.x + 640.f, 760.f), this->manager->fontSizeMenuTiny, "", false, 0, "MAIN-MENU", "BACK", true, true);
    
    this->saveOptionsDeleteList.emplace_back(this->addOption("load-game",
                                                            "X", sf::Vector2f(screenEdge.x + 300.f, 350.f),
                                                            this->manager->fontSizeMenuTiny, "save-delete-1", true));
    this->saveOptionsDeleteList.emplace_back(this->addOption("load-game",
                                                            "X", sf::Vector2f(screenEdge.x + 300.f, 425.f),
                                                            this->manager->fontSizeMenuTiny, "save-delete-2", true));
    this->saveOptionsDeleteList.emplace_back(this->addOption("load-game",
                                                            "X", sf::Vector2f(screenEdge.x + 300.f, 500.f),
                                                            this->manager->fontSizeMenuTiny, "save-delete-3", true));
    this->saveOptionsDeleteList.emplace_back(this->addOption("load-game",
                                                            "X", sf::Vector2f(screenEdge.x + 300.f, 575.f),
                                                            this->manager->fontSizeMenuTiny, "save-delete-4", true));
    this->saveOptionsDeleteList.emplace_back(this->addOption("load-game",
                                                            "X", sf::Vector2f(screenEdge.x + 300.f, 650.f),
                                                            this->manager->fontSizeMenuTiny, "save-delete-5", true));
    int index = 0;
    float saveLabelsInterval = 75.f;
    for (auto& option : this->saveOptionsDeleteList)
    {
        this->changeOptionColor(option, sf::Color(255, 0, 0, 255));
        this->saveOptionsLabelList.emplace_back(this->addLabelComplete("", 
                                                                       this->manager->fontSizeMenuVerySmall, 
                                                                       sf::Vector2f(screenEdge.x + 300.f, 400.f + (saveLabelsInterval * index)), "load-game"));
        index++;
    }  

    this->optionCount = 0;
    this->addLabelComplete(this->manager->language->getField("MAIN-MENU", "PLAYER-NAME-CAPTION"), 
                           this->manager->fontSizeMenuNormal, 
                           sf::Vector2f(screenEdge.x + 300.f, 300.f), 
                           "start-name", 
                           "player-name", 
                           0, 
                           "MAIN-MENU", 
                           "PLAYER-NAME-CAPTION");

    this->changeLabelColor("player-name", sf::Color(255, 255, 0, 255));
    this->nameLabel = this->addLabelComplete("----------------", this->manager->fontSizeMenuTiny, sf::Vector2f(screenEdge.x + 300.f, 400.f), "start-name");
    this->nameLabel.label->setColor(sf::Color(255, 255, 255, 255));
    
    this->addOption("start-name", this->manager->language->getField("MAIN-MENU", "OK"), sf::Vector2f(screenEdge.x + 300.f, 600.f), this->manager->fontSizeMenuTiny, "start-caption-name", false, 0, "MAIN-MENU", "OK");
    this->addOption("start-name", this->manager->language->getField("MAIN-MENU", "BACK"), sf::Vector2f(screenEdge.x + 300.f, 600.f), this->manager->fontSizeMenuTiny, "back-caption-name", false, 0, "MAIN-MENU", "BACK");

    this->optionCount = 0;
    this->addLabelComplete(this->manager->language->getField("MAIN-MENU", "GAME-MODE-CAPTION"), this->manager->fontSizeMenuNormal, sf::Vector2f(screenEdge.x + 300.f, 300.f), "start-game-mode", "game-mode", 0, "MAIN-MENU", "GAME-MODE-CAPTION");
    this->changeLabelColor("game-mode", sf::Color(255, 255, 0, 255));

    this->optionCount = 0;
    this->addLabelComplete(this->manager->language->getField("MAIN-MENU", 
                                                             "CUSTOM-MAP-TITLE"), 
                                                             this->manager->fontSizeMenuNormal, 
                                                             sf::Vector2f(screenEdge.x + 640.f, 300.f),
                                                             "start-custom-map", 
                                                             "custom-map-title-caption",
                                                             0,
                                                             "MAIN-MENU",
                                                             "CUSTOM-MAP-TITLE", ScreenType::stMenu, true);
    this->changeLabelColor("custom-map-title-caption", sf::Color(255, 255, 0, 255));
    this->customMapOptionsList.clear();
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 350.f),
                                             this->manager->fontSizeMenuTiny, "map-label-1", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 400.f),
                                             this->manager->fontSizeMenuTiny, "map-label-2", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 450.f),
                                             this->manager->fontSizeMenuTiny, "map-label-3", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 500.f),
                                             this->manager->fontSizeMenuTiny, "map-label-4", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 550.f),
                                             this->manager->fontSizeMenuTiny, "map-label-5", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 600.f),
                                             this->manager->fontSizeMenuTiny, "map-label-6", true, 0, "", "", true, true));
    this->customMapOptionsList.emplace_back(this->addOption("start-custom-map",
                                             "", sf::Vector2f(screenEdge.x + 640.f, 650.f),
                                             this->manager->fontSizeMenuTiny, "map-label-7", true, 0, "", "", true, true));
    this->addOption("start-custom-map", "[<<]", sf::Vector2f(screenEdge.x + 300.f, 700.f), this->manager->fontSizeMenuTiny, "previous-page-caption-custom", false, 0, "", "");
    this->addOption("start-custom-map", "[>>]", sf::Vector2f(screenEdge.x, 700.f), this->manager->fontSizeMenuTiny, "next-page-caption-custom", false, 0, "", "");
    this->addOption("start-custom-map", this->manager->language->getField("MAIN-MENU", "BACK"), sf::Vector2f(screenEdge.x + 640.f, 750.f), this->manager->fontSizeMenuTiny, "", false, 0, "MAIN-MENU", "BACK", true, true);

    for (auto& option : this->customMapOptionsList)
        this->changeOptionColor(option, sf::Color(255, 255, 255, 255));

    this->optionCount = 0;
    this->addLabelComplete(this->manager->language->getField("MAIN-MENU", "OPTIONS-SOUND-MUSIC-VOLUME"), this->manager->fontSizeMenuTiny, sf::Vector2f(screenEdge.x + 640.f, 350.f), "controls-sound", 
        "music-volume-caption", 0, "MAIN-MENU", "OPTIONS-SOUND-MUSIC-VOLUME", ScreenType::stMenu, true);
    this->changeLabelColor("music-volume-caption", sf::Color(255, 255, 0, 255));
    this->addLabelComplete(this->manager->language->getField("MAIN-MENU", "OPTIONS-SOUND-GENERAL-VOLUME"), this->manager->fontSizeMenuTiny, sf::Vector2f(screenEdge.x + 640.f, 500.f), "controls-sound",
        "general-volume-caption", 0, "MAIN-MENU", "OPTIONS-SOUND-GENERAL-VOLUME", ScreenType::stMenu, true);
    this->changeLabelColor("general-volume-caption", sf::Color(255, 255, 0, 255));

    editModel = this->addModel("interface/volume",
                               sf::Vector2f(screenEdge.x, 150.f),
                               2.f,
                               "controls-sound",
                               "music-volume-model");
    editModel.model->animationName = "stand" + boost::lexical_cast<std::string>(manager->volumeMusic);

    editModel = this->addModel("interface/volume",
                               sf::Vector2f(screenEdge.x, 300.f),
                               2.f,
                               "controls-sound",
                               "general-volume-model");
    editModel.model->animationName = "stand" + boost::lexical_cast<std::string>(manager->volumeGeneral);

    this->loadCredits(screenEdge);

    this->resetMenu();

    file.clear();
    jsonFile.clear();

    this->loaded = true;

    this->loadMenuMaps();
    this->selectMenuMap();
    this->updateMenuLanguage();
    this->updateLabelMapping();
    this->optionSelectUpdate(true);

    return true;
}

bool Menu::updateMenuLanguage()
{
    for (auto& label : this->labels)
        if (label.group != "" && label.tag != "")
            label.label->setString(TextLib::fixedSizeW(this->manager->language->getField(label.group, label.tag), label.size));

    for (auto& option : this->subOptions)
        for (auto& value : option->listValues)
        {
            if (value.descriptionLanguageField == "" || value.descriptionLanguageGroup == "")
                continue;

            value.description = this->manager->language->getField(value.descriptionLanguageGroup, value.descriptionLanguageField);

            if (option->value == value.value)
                option->label->setString(TextLib::stringToWideString(value.description));
        }

    this->loadHeroesDescription();

    return true;
}

FrameText& Menu::addLabelClass(sf::Text &label, std::string frame, std::string name, std::string group, std::string tag, ScreenType type, bool visible, int size, bool center)
{
    FrameModelTransition *transition = new FrameModelTransition(nullptr, &label);

    FrameText frameText;
    frameText.id = frame;
    frameText.label = &label;
    frameText.name = name;
    frameText.transition = transition;
    frameText.group = group;
    frameText.tag = tag;
    frameText.screenType = type;
    frameText.visible = visible;
    frameText.size = size;
    frameText.transition->position = label.getPosition();
    frameText.position = label.getPosition();
    frameText.center = center;

    this->labels.push_back(frameText);

    return this->labels.back();
}

FrameText& Menu::addLabelComplete(std::string caption, int textSize, sf::Vector2f position, std::string frame, std::string name, int size, std::string group, std::string tag, ScreenType type, bool center)
{
    sf::Text *text = new sf::Text;
    this->createLabel(text, TextLib::fixedSize(caption, size), textSize, position);

    return this->addLabelClass(*text, frame, name, group, tag, type, true, size, center);
}

bool Menu::createLabel(sf::Text *text, std::string caption, int textSize, sf::Vector2f position)
{
    text->setString(caption);
    text->setCharacterSize(textSize);
    text->setFillColor(sf::Color::White);
    text->setFont(*this->font);

    if (position.x == -1)
        text->setPosition(sf::Vector2f(this->manager->window->getDefaultView().getCenter().x * 2 -
                                       text->getGlobalBounds().width / 2,

                                       position.y));
    else
        text->setPosition(position);

    return true;
}

bool Menu::changeLabelColor(std::string name, sf::Color color)
{
    if (name == "")
        return false;

    FrameText label;
    label.name = "";

    for (auto &labelIndex : this->labels)
        if (labelIndex.name == name && label.name == "")
            label = labelIndex;            

    label.label->setColor(color);

    return true;
}

bool Menu::changeOptionColor(MenuOption* option, sf::Color color)
{
    option->label->setColor(color);
    option->originalColor = color;

    return true;
}

sf::Vector2f Menu::moveObjectPosition(sf::FloatRect rect, sf::FloatRect rectTarget, sf::Vector2i mapping, sf::Vector2f padding)
{
    sf::Vector2f newPosition;

    switch (mapping.x)
    {
        case -1:
        {
            newPosition.x = rectTarget.left - rect.width - padding.x;
            break;
        }
        case 0:
        {
            newPosition.x = rectTarget.left + padding.x;
            break;
        }
        case 1:
        {
            newPosition.x = rectTarget.left + rectTarget.width + padding.x;
            break;
        }
        case 2:
        {
            newPosition.x = rect.left;
            break;
        }
        case 3:
        {
            newPosition.x = rectTarget.left;
            break;
        }
    }

    switch (mapping.y)
    {
        case -1:
        {
            newPosition.y = rectTarget.top - rect.height - padding.y;
            break;
        }
        case 0:
        {
            newPosition.y = rectTarget.top + padding.y;
            break;
        }
        case 1:
        {
            newPosition.y = rectTarget.top + rectTarget.height + padding.y;
            break;
        }
        case 2:
        {

            newPosition.y = rect.top;
            break;
        }
        case 3:
        {

            newPosition.y = rectTarget.top;
            break;
        }
    }

    return newPosition;
}

bool Menu::moveObject(std::string name, sf::Vector2f position)
{
    if (name == "")
        return false;

    FrameText label;
    FrameModel model;

    for (auto& labelIndex : this->labels)
        if (labelIndex.name == name && label.name == "" && !labelIndex.transition->triggered)
        {
            label = labelIndex;
            break;
        }

    if (label.name == "")
        for (auto& modelIndex : this->models)
            if (modelIndex.name == name && model.name == "")
            {
                bool found = false;
                if (modelIndex.transition)
                {
                    if (!modelIndex.transition->triggered)
                        found = true;
                }
                else
                    found = true;

                if (found)
                {
                    model = modelIndex;
                    break;
                }             
            }  

    if (label.name != "")
    {
        label.label->setPosition(position);
        for (auto& labelIndex : this->labels)
            if (labelIndex.name == name)
            {
                labelIndex.position = position;
                break;
            }
    }
    else if (model.name != "")
    {
        if (model.model)
            model.model->sprite->setPosition(position);
        else if (model.shape)
            model.shape->setPosition(position);

        for (auto& modelIndex : this->models)
            if (modelIndex.name == name)
            {
                modelIndex.position = position;
                break;
            }
    }

    return true;
}

bool Menu::moveObject(std::string name, std::string target, sf::Vector2i position, sf::Vector2f padding)
{
    if (name == target || name == "" || target == "")
        return false;

    FrameText label;
    FrameText labelTarget;
    FrameModel model;
    FrameModel modelTarget;

    label.name = "";
    labelTarget.name = "";
    model.name = "";
    modelTarget.name = "";

    for (auto &labelIndex : this->labels)
    {
        if (labelIndex.name == name && label.name == "" && !labelIndex.transition->triggered)
            label = labelIndex;

        if (labelIndex.name == target && labelTarget.name == "")
            labelTarget = labelIndex;
    }

    if (label.name == "" || labelTarget.name == "")
        for (auto &modelIndex : this->models)
        {
            if (modelIndex.name == name && model.name == "")
            {
                bool found = false;
                if (modelIndex.transition)
                {
                    if (!modelIndex.transition->triggered)
                        found = true;
                }
                else
                    found = true;
                    
                if (found)
                    model = modelIndex;          
            }       

            if (modelIndex.name == target && modelTarget.name == "")
                modelTarget = modelIndex;
        }

    sf::FloatRect rect;
    sf::FloatRect rectTarget;

    if (label.name != "")
        rect = sf::FloatRect(label.label->getPosition().x,
                             label.label->getPosition().y,
                             label.label->getGlobalBounds().width,
                             label.label->getGlobalBounds().height);
    else if (model.name != "")
    {
        if (model.model)
            rect = sf::FloatRect(model.model->sprite->getPosition().x,
                                 model.model->sprite->getPosition().y,
                                 model.model->sprite->getGlobalBounds().width,
                                 model.model->sprite->getGlobalBounds().height);
        else if (model.shape)
            rect = sf::FloatRect(model.shape->getPosition().x,
                                 model.shape->getPosition().y,
                                 model.shape->getGlobalBounds().width,
                                 model.shape->getGlobalBounds().height);
    }

    if (labelTarget.name != "")
        rectTarget = sf::FloatRect(labelTarget.label->getPosition().x,
                                   labelTarget.label->getPosition().y,
                                   labelTarget.label->getGlobalBounds().width,
                                   labelTarget.label->getGlobalBounds().height);
    else if (modelTarget.name != "")
    {
        if (modelTarget.model)
            rectTarget = sf::FloatRect(modelTarget.model->sprite->getPosition().x,
                                       modelTarget.model->sprite->getPosition().y,
                                       modelTarget.model->sprite->getGlobalBounds().width,
                                       modelTarget.model->sprite->getGlobalBounds().height);
        else if (modelTarget.shape)
            rectTarget = sf::FloatRect(modelTarget.shape->getPosition().x,
                                       modelTarget.shape->getPosition().y,
                                       modelTarget.shape->getGlobalBounds().width,
                                       modelTarget.shape->getGlobalBounds().height);
    }
        
    if ((label.name == "" && model.name == "") || (labelTarget.name == "" && modelTarget.name == ""))
        return false;

    sf::Vector2f newPosition = this->moveObjectPosition(rect, rectTarget, position, padding);

    if (label.name != "")
    {
        label.label->setPosition(newPosition);
        for (auto& labelIndex : this->labels)
            if (labelIndex.name == name)
            {
                labelIndex.position = newPosition;
                break;
            }
    }      
    else
    {
        if (model.model)
            model.model->sprite->setPosition(newPosition);
        else if (model.shape)
            model.shape->setPosition(newPosition);

        for (auto& modelIndex : this->models)
            if (modelIndex.name == name)
            {
                modelIndex.position = newPosition;
                break;
            }
    }

    return true;
}

FrameModel& Menu::findModel(std::string name)
{
    for (auto &model : this->models)
        if (model.name == name)
            return model;

    FrameModel modelNone;
    return modelNone;
}

FrameText& Menu::findLabel(std::string name)
{
    for (auto& label : this->labels)
        if (label.name == name)
            return label;

    FrameText labelNone;
    return labelNone;
}

FrameModel Menu::addModel(sf::FloatRect dimensions,
                          sf::Color color,  
                          std::string frame,
                          std::string name,
                          std::string hoverTarget,
                          bool visible,
                          ScreenType type,
                          bool center)
{
    FrameModel frameModel;
    frameModel.id = frame;
    frameModel.model = nullptr;
    frameModel.name = name;
    frameModel.transition = nullptr;
    frameModel.visible = visible;
    frameModel.hoverTarget = hoverTarget;
    frameModel.screenType = type;
    frameModel.position = sf::Vector2f(dimensions.left, dimensions.top);
    frameModel.center = center;
    frameModel.shape = new sf::RectangleShape(sf::Vector2f(dimensions.width, dimensions.height));
    frameModel.shape->setFillColor(color);

    this->models.push_back(frameModel);

    return frameModel;
}

FrameModel Menu::addModel(std::string textureName, 
                          sf::Vector2f position, 
                          float scale, 
                          std::string frame, 
                          std::string name, 
                          std::string hoverTarget, 
                          bool visible, 
                          ScreenType type, 
                          bool center)
{
    Model *localModel = new Model(this->manager);
    localModel->load(textureName, position);
    localModel->sprite->setScale(scale, scale);
    localModel->scaleValue = scale;

    if (position.x == -1)
        localModel->sprite->setPosition(this->manager->window->getDefaultView().getCenter().x * 2 -
                                        localModel->sprite->getGlobalBounds().width / 2,
                                        position.y);

    FrameModelTransition *transition = new FrameModelTransition(localModel, nullptr);

    FrameModel frameModel;
    frameModel.id = frame;
    frameModel.model = localModel;
    frameModel.name = name;
    frameModel.transition = transition;
    frameModel.visible = visible;
    frameModel.hoverTarget = hoverTarget;
    frameModel.screenType = type;
    frameModel.transition->position = frameModel.model->getPosition(PositionRegion::prDefault);
    frameModel.position = position;
    frameModel.center = center;
    frameModel.shape = nullptr;

    this->models.push_back(frameModel);

    return frameModel;
}

bool Menu::setFocusRectangle(sf::FloatRect rect)
{
    this->focusOption->setPosition(rect.left - rect.width * 0.05, rect.top - rect.height * 0.05);
    this->focusOption->setSize(sf::Vector2f(rect.width * 1.10, rect.height * 1.10));

    return true;
}

bool Menu::openCredits()
{
    this->screenType = ScreenType::stCredits;
    this->changeFrame("credits-initialization");
    this->focusOption->setSize(sf::Vector2f(0.f, 0.f));

    if (this->manager->currentMusic != "")
        this->manager->music->pause();

    std::string music = "ruins";
    music = "resources/sounds/music/" + music + ".ogg";
    this->manager->music->openFromFile(music);
    this->manager->music->play();
    this->manager->currentMusic = music;

    return true;
}

bool Menu::updateCredits(float timer)
{
    if (this->screenType != ScreenType::stCredits)
        return false;

    this->creditsInterval += timer;
    if (this->creditsInterval >= this->creditsIntervalMax)
    {
        this->creditsInterval = 0.f;
        if (this->frameId != this->creditsFrameList.at(this->creditsFrameList.size() - 1))
            this->changeFrame(this->creditsFrameList.at(MathLib::getQueueStringOrder(this->creditsFrameList, this->frameId)+1));
    }
    else if (this->frameId == "translation")
    {
        this->screenType = ScreenType::stMenu;
        this->frameId = "main-menu";
        this->selectedOption = 0;
        this->name = "main";
        this->resetMenu();
    }

    return true;
}

bool Menu::update(float timer, sf::Vector2f mousePosition)
{
    if (timer >= 0.f)
    {
        if (this->reset)
            this->resetMenu();

        for (auto& frameModel : this->models)
            if (frameModel.id == this->frameId && frameModel.model)
            {
                frameModel.model->playAnimation("stand", 0, timer);
                frameModel.transition->update(timer);
            }

        for (auto& frameLabel : this->labels)
            if (frameLabel.id == this->frameId)
                frameLabel.transition->update(timer);

        bool optionFound = false;
        bool hoverFound = false;
        std::string hoverTarget = "";

        if (this->updateCredits(timer))
            return true;

        for (auto &option : this->options)
        {
            bool optionFoundLoop = false;
            bool hoverFoundLoop = false;

            if (!optionFound && option->id == this->selectedOption && option->frameId == this->frameId)
            {
                optionFound = true;
                optionFoundLoop = true;

                if (option->hoverEvent)
                    hoverTarget = option->name;

                this->changeOptionLabelColor(option->label, sf::Color::Cyan);
                this->selectedHoverOption = option->id;
            }

            if (option->label->getGlobalBounds().contains(mousePosition) && option->frameId == this->frameId)
            {
                hoverFound = true;
                hoverFoundLoop = true;

                if (option->hoverEvent)
                    hoverTarget = option->name;

                this->changeOptionLabelColor(option->label, sf::Color::Green);
                this->setFocusRectangle(option->label->getGlobalBounds());
                this->selectedHoverOption = option->id;
            }

            if (!hoverFoundLoop && !optionFoundLoop)
                this->changeOptionLabelColor(option->label, option->originalColor);
        }

        if (!optionFound)
            this->selectedOption = 0;

        if (!hoverFound)
            this->focusOption->setSize(sf::Vector2f(0.f, 0.f));

        this->checkHoverTargets(hoverTarget);

        if (!this->initialization)
        {
            this->initialization = true;
            this->name = "main";
            this->resetMenu();
            this->introFade = true;
            this->timeMaxEvent = 0.f;
            this->changeFrame(this->manager->globalSettings.tutorialStarted ? "intro" : "options-start");
            this->manager->music->pause();
        }

        /*if (this->frameId == 9)
        {
            this->timeMaxEvent -= timer;

            if (this->timeMaxEvent <= 5.25f && !this->introFade)
            {
                this->introFade = true;
                FrameModelTransition *frameModelTransition = this->findModel("logo-model").transition;
                if (frameModelTransition != nullptr)
                {
                    frameModelTransition->inverted = true;
                    frameModelTransition->trigger();
                }
            }

            if (this->timeMaxEvent <= 0.f)
            {
                this->name = "main";
                this->resetMenu();
                this->manager->crashLogCheck();
            }
        }*/ 

        if (this->keyPressWaiting)
        {
            this->backgroundPressKeyWait->setSize(sf::Vector2f(this->labelPressKeyWait->getGlobalBounds().width + 24.f, this->labelPressKeyWait->getGlobalBounds().height + 48.f));

            this->backgroundPressKeyWait->setPosition(sf::Vector2f((this->menuScreenPosition.x + this->manager->resolution.x / 2.f),
                                                                   (this->menuScreenPosition.y + this->manager->resolution.y / 2.f) + this->backgroundPressKeyWait->getGlobalBounds().height));

            this->labelPressKeyWait->setPosition(sf::Vector2f(this->backgroundPressKeyWait->getPosition().x + 12.f, this->backgroundPressKeyWait->getPosition().y + 12.f));
        }

        this->optionSelectUpdate();
    }

    return true;
}

bool Menu::checkHoverTargets(std::string hoverTarget)
{
    this->findLabel("hero-description").visible = false;

    for (auto &frameModel : this->models)
        if (frameModel.id == this->frameId && frameModel.hoverTarget != "")
        {
            bool canTrigger = (!frameModel.visible);

            frameModel.visible = (frameModel.hoverTarget == hoverTarget);

            if (frameModel.visible)
            {
                this->findLabel("hero-description").visible = true;
                if (canTrigger && frameModel.transition)
                    frameModel.transition->trigger();
            }
                
        }

    return true;
}

bool Menu::changeOptionLabelColor(sf::Text *label, sf::Color color)
{
    int transparency = label->getColor().a;

    label->setFillColor(color);
    label->setFillColor(sf::Color(label->getColor().r,
                                  label->getColor().g,
                                  label->getColor().b,
                                  transparency));
    return true;
}

bool Menu::mouseClick(sf::Vector2f position)
{
    if (this->screenType == ScreenType::stCredits || this->keyPressWaiting)
        return false;

    bool optionFound = false;

    for (auto& option : this->options)
        option->label->setFillColor(sf::Color::White);

    for (auto &option : this->options)
        if (!optionFound && option->frameId == this->frameId && option->label->getGlobalBounds().contains(position))
        {
            optionFound = true;
            option->label->setFillColor(sf::Color::Cyan);
            this->selectedOption = option->id;
            this->keyPress(sf::Keyboard::Enter, *this->manager);

            break;
        }

    return optionFound;
}

bool Menu::updateLabelMapping()
{
    this->moveObject("control-mode-value", "control-mode-caption", sf::Vector2i(0, 1), sf::Vector2f(0.f, 10.f));
    this->moveObject("game-settings-value", "game-settings-caption", sf::Vector2i(0, 1), sf::Vector2f(0.f, 50.f));

    this->moveObject("weapon-value", "weapon-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("alpha-value", "alpha-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("beta-value", "beta-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("gamma-value", "gamma-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("delta-value", "delta-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("omega-value", "omega-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    this->moveObject("rest-value", "rest-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("interact-value", "interact-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("storage-value", "storage-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    this->moveObject("up-value-joystick", "up-caption-joystick", sf::Vector2i(0, -1), sf::Vector2f(18.f, 10.f));
    this->moveObject("down-value-joystick", "down-caption-joystick", sf::Vector2i(0, 1), sf::Vector2f(18.f, 10.f));
    this->moveObject("left-value-joystick", "left-caption-joystick", sf::Vector2i(-1, 0), sf::Vector2f(10.f, 0.f));
    this->moveObject("right-caption-joystick", "left-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(85.f, 0.f));
    this->moveObject("right-value-joystick", "right-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(10.f, 0.f));

    this->moveObject("weapon-value-joystick", "weapon-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("alpha-value-joystick", "alpha-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("beta-value-joystick", "beta-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("gamma-value-joystick", "gamma-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("delta-value-joystick", "delta-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("omega-value-joystick", "omega-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    this->moveObject("rest-value-joystick", "rest-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("interact-value-joystick", "interact-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("storage-value-joystick", "storage-caption-joystick", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    this->moveObject("item-0-value", "item-0-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-1-value", "item-1-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-2-value", "item-2-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-3-value", "item-3-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-4-value", "item-4-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));

    this->moveObject("item-5-value", "item-5-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-6-value", "item-6-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-7-value", "item-7-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-8-value", "item-8-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));
    this->moveObject("item-9-value", "item-9-caption", sf::Vector2i(0, 1), sf::Vector2f(20.f, 10.f));   

    this->moveObject("music-volume-model", "music-volume-minus", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("music-volume-plus", "music-volume-model", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("general-volume-model", "general-volume-minus", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));
    this->moveObject("general-volume-plus", "general-volume-model", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    this->moveObject("auto-sort-item-value", "auto-sort-item-caption", sf::Vector2i(1, 0), sf::Vector2f(20.f, 0.f));

    /*for (auto& heroName : this->heroList)
        for (auto& modelName : this->heroModelList)
            if (modelName == heroName + "-model")
            {
                this->moveObject(modelName, "hero-selection", sf::Vector2i(-1, 1), sf::Vector2f(-150.f, 50.f));
                break;
            }*/

    this->moveObject("fullscreen-value", "fullscreen-caption", sf::Vector2i(1, 0), sf::Vector2f(50.f, 0.f));
    this->moveObject("hardcore-value", "hardcore-caption", sf::Vector2i(1, 0), sf::Vector2f(50.f, 0.f));

    this->moveObject("save-caption-video", "back-caption-video", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("start-caption-name", "back-caption-name", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-caption-sound", "back-caption-sound", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-caption-controls-menu", "back-caption-controls-menu", sf::Vector2i(1, 2), sf::Vector2f(240.f, 0.f));
    this->moveObject("save-caption-game-settings", "back-caption-game-settings", sf::Vector2i(1, 2), sf::Vector2f(240.f, 0.f));
    this->moveObject("next-page-caption-load", "previous-page-caption-load", sf::Vector2i(1, 2), sf::Vector2f(750.f, 0.f));
    this->moveObject("save-label-1", "save-delete-1", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-label-2", "save-delete-2", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-label-3", "save-delete-3", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-label-4", "save-delete-4", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("save-label-5", "save-delete-5", sf::Vector2i(1, 2), sf::Vector2f(50.f, 0.f));
    this->moveObject("next-page-caption-custom", "previous-page-caption-custom", sf::Vector2i(1, 2), sf::Vector2f(600.f, 0.f));

    return true;
}

bool Menu::changeFrame(std::string id)
{
    for (auto& frameModel : this->models)
        if (frameModel.id == this->frameId && frameModel.model)
            frameModel.model->sprite->setPosition(frameModel.transition->position);

    for (auto& frameLabel : this->labels)
        if (frameLabel.id == this->frameId)
            frameLabel.label->setPosition(frameLabel.transition->position);

    this->frameId = id;
    this->keyPressWaiting = false;

    for (auto& frameModel : this->models)
        if (frameModel.id == this->frameId && frameModel.transition)
            frameModel.transition->trigger();

    for (auto& frameLabel : this->labels)
        if (frameLabel.id == this->frameId)
            frameLabel.transition->trigger();

    return true;
}

bool Menu::resetMenu()
{
    this->reset = false;

    if (this->name == "main")
    {
        this->selectedOption = 0;
        this->changeFrame("main-menu");

        std::string music = "menu-1";
        if (this->musicList.size() > 0)
            music = this->musicList.at(MathLib::getRandomNumber(0, this->musicList.size() - 1));
        if (this->manager->currentMusic != "")
            this->manager->music->stop();

        music = "resources/sounds/music/"+music+".ogg";
        this->manager->music->openFromFile(music);
        this->manager->music->play();
        this->manager->currentMusic = music;
    } else if (this->name == "pause")
    {
        this->selectedOption = 0;
        this->changeFrame("pause");

        if (this->manager->currentMusic != "")
            this->manager->music->pause();
    } else if (this->name == "game-over")
    {
        this->selectedOption = 0;
        this->changeFrame("game-over");

        if (this->manager->currentMusic != "")
            this->manager->music->pause();

        this->manager->playSound("hud/game-over");
    } else if (this->name == "game-over-hardcore")
    {
        this->selectedOption = 0;
        this->changeFrame("game-over-hardcore");

        if (this->manager->currentMusic != "")
            this->manager->music->pause();

        this->manager->playSound("hud/game-over");
    } else if (this->name == "credits")
    {
        this->openCredits();

    } else if (this->name == "loading")
    {
        this->selectedOption = 0;
        this->changeFrame("loading");
    }
    else if (this->name == "intro")
    {
        this->selectedOption = 0;
        this->changeFrame("opening");
        this->timeMaxEvent = 4.f;    
    }

    return true;
}

bool Menu::loadGameSelect()
{
    std::string id = boost::lexical_cast<std::string>(this->saveOptionsList.at(this->selectedOption)->value);

    for (auto& save : this->saveList)
        if (save.id == id)
        {
            this->loadGame(save.filename);
            break;
        }

    return true;
}

bool Menu::loadGameDelete()
{
    std::string id = boost::lexical_cast<std::string>(this->saveOptionsList.at(this->selectedOption-8)->value);

    for (auto& save : this->saveList)
        if (save.id == id)
        {
            save::deleteSave(save.filename);
            break;
        }
    
    this->loadGameMenu();

    return true;
}

bool Menu::loadGameMenu()
{
    this->totalItemsPage = 5;
    this->selectedOption = 0;
    if (this->frameId != "load-game")
        this->changeFrame("load-game");
    
    for (auto& frameText : this->saveOptionsLabelList)
    {
        frameText.label->setPosition(this->saveOptionsList.at(0)->label->getPosition().x, frameText.label->getPosition().y);
        frameText.label->setColor(sf::Color(255, 255, 0, 255));
    }     

    this->saveList.clear();
    this->saveList = save::getSaveList(this->manager);
    this->indexCurrentPage = 0;
    this->getPageTotalIndex(this->saveList.size());
    this->updateSaveIndex(0);

    return true;
}

bool Menu::newGamePlayerNameInput(char key)
{
    std::string keyValue = "";
    keyValue += key;
    if ((keyValue == "\b" || keyValue == " ") && this->playerName.length() > 0)
        this->playerName.pop_back();
    else if (this->playerName.length() < 15 && keyValue != "\b" && keyValue != " ")
    {
        keyValue = TextLib::checkCharStandard(keyValue);
        if (keyValue != "")
        {
            if (this->playerName == "")
                this->playerName += boost::algorithm::to_upper_copy(keyValue);
            else
                this->playerName += keyValue;
        }  
    }
        
    this->nameLabel.label->setString(TextLib::fixedSize(this->playerName, 15, "-"));
    return true;
}

bool Menu::textInput(char key)
{
    if (this->screenType == ScreenType::stCredits)
        return false;

    if (this->frameId == "start-name")
        return this->newGamePlayerNameInput(key);

    return false;
}

bool Menu::changeLabelText(std::string labelName, std::string labelValue)
{
    for (auto& labelIndex : this->labels)
        if (labelIndex.name == labelName)
            labelIndex.label->setString(labelValue);

    return true;
}

bool Menu::getPageTotalIndex(int size)
{
    this->indexTotalPage = ceil(size / this->totalItemsPage);
    return true;
}

bool Menu::updateSaveIndex(int value)
{
    this->indexCurrentPage += value;

    if (this->indexCurrentPage > this->indexTotalPage)
    {
        this->indexCurrentPage = this->indexTotalPage;
        return false;
    }
    else if (this->indexCurrentPage < 0)
    {
        this->indexCurrentPage = 0;
        return false;
    }   

    int initialIndex = this->indexCurrentPage * this->totalItemsPage;
    int index = 0;
    int subIndex = 0;

    for (auto& option : this->saveOptionsList)
    {
        option->label->setString("[" + this->manager->language->getField("MAIN-MENU", "EMPTY-SLOT") + "]");
        option->value = -1;
    }

    for (auto& label : this->saveOptionsLabelList)
        label.label->setString("");
        
    for (auto& save : this->saveList)
    {
        if (index >= initialIndex && index < initialIndex + this->totalItemsPage)
        {
            std::wstring textOption = TextLib::fixedSizeW(save.playerName, 16) +
                                      TextLib::fixedSizeW(TextLib::updateTextPrefix(" [LEVEL] ", "MAIN-MENU", this->manager->language) + save.level, 10) +
                                      TextLib::fixedSizeW(TextLib::getHeroName(save.heroName, this->manager->language), 16);

            this->saveOptionsList.at(subIndex)->label->setString(textOption);
            this->saveOptionsList.at(subIndex)->value = boost::lexical_cast<int>(save.id);

            std::string gameMode = "";

            if (save.hardcore)
            {
                this->changeOptionColor(this->saveOptionsList.at(subIndex), sf::Color(200, 0, 255, 255));
                gameMode = this->manager->language->getField("MAIN-MENU", "HARDCORE-CAPTION") + " - ";
            }                   
            else
                this->changeOptionColor(this->saveOptionsList.at(subIndex), sf::Color(255, 255, 255, 255));

            textOption = TextLib::fixedSizeW(TextLib::splitDateTime(save.dateTime), 20) + L" - " + TextLib::stringToWideString(gameMode) + TextLib::stringToWideString(TextLib::getStageName(save.stageName, this->manager->language));
            this->saveOptionsLabelList.at(subIndex).label->setString(textOption);

            subIndex++;
        }

        if (subIndex > this->totalItemsPage)
            break;

        index++;
    }

    return true;
}

bool Menu::customMapMenu()
{
    this->totalItemsPage = 7;
    this->selectedOption = 0;
    if (this->frameId != "start-custom-map")
        this->changeFrame("start-custom-map");

    this->customMapList.clear();
    this->customMapList = mapLib::getCustomMapList(this->manager);
    this->indexCurrentPage = 0;
    this->getPageTotalIndex(this->customMapList.size());
    this->updateCustomMapIndex(0);

    return true;
}
bool Menu::updateCustomMapIndex(int value)
{
    this->indexCurrentPage += value;

    if (this->indexCurrentPage > this->indexTotalPage)
    {
        this->indexCurrentPage = this->indexTotalPage;
        return false;
    }
    else if (this->indexCurrentPage < 0)
    {
        this->indexCurrentPage = 0;
        return false;
    }

    int initialIndex = this->indexCurrentPage * this->totalItemsPage;
    int index = 0;
    int subIndex = 0;

    for (auto& option : this->customMapOptionsList)
    {
        option->label->setString("[" + this->manager->language->getField("MAIN-MENU", "EMPTY-SLOT") + "]");
        option->value = -1;
    }

    for (auto& map : this->customMapList)
    {
        if (index >= initialIndex && index < initialIndex + this->totalItemsPage)
        {
            this->customMapOptionsList.at(subIndex)->label->setString(map.caption);
            this->customMapOptionsList.at(subIndex)->value = boost::lexical_cast<int>(map.id);
            subIndex++;
        }

        if (subIndex > this->totalItemsPage)
            break;

        index++;
    }

    return true;
}

bool Menu::customMapSelect()
{
    this->manager->globalSettings.gameMode = this->getOptionValueString("start-settings", 0);
    this->manager->globalSettings.hardcore = this->getOptionValue("start-settings", 50);

    std::string id = boost::lexical_cast<std::string>(this->customMapOptionsList.at(this->selectedOption)->value);
    
    for (auto& map : this->customMapList)
        if (map.id == id)
        {
            this->stageName = "custom/" + map.filename;
            break;
        }

    return true;
}


bool Menu::openTutorial()
{
    this->manager->globalSettings.tutorialStarted = true;
    this->manager->worldMap->seed = 0;
    this->manager->worldMap->generateSeed();
    this->stageName = constant::getField(this->manager->constantList, "TUTORIAL-MAP");
    this->manager->globalSettings.gameMode = "NORMAL";
    this->manager->globalSettings.hardcore = 0;
    save::newGame(this->manager, this->playerName, constant::getField(this->manager->constantList, "TUTORIAL-HERO"), this->stageName);
    this->loadPlayers(*this->manager);
    this->saveOptions("", this->manager);
    save::loadGameWorld(this->manager);

    return true;
}

bool Menu::languageOptionChange()
{
    this->changeOptionValue("options", 0, this->getOptionValue("options", 0) + 1);
    this->manager->globalSettings.languageChanged = true;
    this->saveOptions(this->frameId);
    this->manager->loadOptions();
    this->resetMenuOptionPosition();
    this->updateLabelMapping();

    if (this->name == "pause" && !this->languagePauseWarning)
    {
        this->languagePauseWarning = true;
        this->manager->addMessageBox(MessageBoxType::mbtWarning, this->manager->language->getField("MAIN-MENU", "WARNING-CAPTION"), this->manager->language->getField("MAIN-MENU", "WARNING-LANGUAGE-PAUSE"));
    }

    return true;
}

bool Menu::languageOptionChangeStart()
{
    this->changeOptionValue("options-start", 0, this->getOptionValue("options-start", 0) + 1);
    this->manager->globalSettings.languageChanged = true;
    this->saveOptions(this->frameId);
    this->manager->loadOptions();
    this->resetMenuOptionPosition();
    this->updateLabelMapping();

    return true;
}

FrameModelTransition::FrameModelTransition(Model *model, sf::Text *text)
{
    this->model = nullptr;
    this->text = nullptr;

    this->model = model;
    this->text = text;
    this->type = TransitionType::ttDownToUp;
    this->enabled = true;
    this->triggered = false;
    this->fade = true;
    this->inverted = false;
    this->moveValue = 0.f;
    this->moveMax = 100.f;
    this->transitionTime = 0.5f;
    this->fadeValue = 0;
}

FrameModelTransition::~FrameModelTransition()
{
    this->model = nullptr;
    this->text = nullptr;
}

bool FrameModelTransition::trigger()
{
    if (!this->checkType() || !this->enabled)
        return false;

    this->triggered = true;
    this->moveValue = 0.f;
    if (inverted)
        this->fadeValue = 255;
    else
        this->fadeValue = 0;

    this->triggerModel();
    this->triggerText();

    return true;
}

bool FrameModelTransition::triggerModel()
{
    if (this->model == nullptr)
        return false;

    if (this->fade && !this->inverted)
        this->model->colorChangeTrigger(sf::Color(this->model->sprite->getColor().r,
                                                this->model->sprite->getColor().g,
                                                this->model->sprite->getColor().b,
                                                0));
    else if (this->fade && this->inverted)
        this->model->colorChangeTrigger(sf::Color(this->model->sprite->getColor().r,
                                                this->model->sprite->getColor().g,
                                                this->model->sprite->getColor().b,
                                                255));

    if (this->inverted)
        return true;

    switch (this->type)
    {
        case TransitionType::ttRightToLeft:
        {
            this->model->sprite->move(this->moveMax, 0.f);
            break;
        }
        case TransitionType::ttLeftToRight:
        {
            this->model->sprite->move(-this->moveMax, 0.f);
            break;
        }
        case TransitionType::ttUpToDown:
        {
            this->model->sprite->move(0.f, -this->moveMax);
            break;
        }
        case TransitionType::ttDownToUp:
        {
            this->model->sprite->move(0.f, this->moveMax);
            break;
        }
    }

    return true;
}

bool FrameModelTransition::triggerText()
{
    if (this->text == nullptr)
        return false;

    if (this->fade && !this->inverted)
        this->text->setColor(sf::Color(this->text->getColor().r,
                                       this->text->getColor().g,
                                       this->text->getColor().b,
                                       0));
    else if (this->fade && this->inverted)
        this->text->setColor(sf::Color(this->text->getColor().r,
                                       this->text->getColor().g,
                                       this->text->getColor().b,
                                       255));

    if (this->inverted)
        return true;

    switch (this->type)
    {
        case TransitionType::ttRightToLeft:
        {
            this->text->move(this->moveMax, 0.f);
            break;
        }
        case TransitionType::ttLeftToRight:
        {
            this->text->move(-this->moveMax, 0.f);
            break;
        }
        case TransitionType::ttUpToDown:
        {
            this->text->move(0.f, -this->moveMax);
            break;
        }
        case TransitionType::ttDownToUp:
        {
            this->text->move(0.f, this->moveMax);
            break;
        }
    }

    return true;
}

bool FrameModelTransition::update(float timer)
{
    if (!this->checkType() || !this->triggered)
        return false;

    this->updateModel(timer);
    this->updateText(timer);

    return true;
}

bool FrameModelTransition::updateModel(float timer)
{
    if (this->model == nullptr)
        return false;

    if (this->fade && ((this->fadeValue < 255 && !this->inverted) || (this->fadeValue > 0 && this->inverted)))
    {
        if (this->inverted)
            this->fadeValue -= (int)(255 / (this->transitionTime / timer));
        else
            this->fadeValue += (int)(255 / (this->transitionTime / timer));

        if (this->fadeValue > 255)
            this->fadeValue = 255;
        else if (this->fadeValue < 0)
            this->fadeValue = 0;

        this->model->colorChangeTrigger(sf::Color(this->model->sprite->getColor().r,
                                                this->model->sprite->getColor().g,
                                                this->model->sprite->getColor().b,
                                                this->fadeValue));
    }
    else
        this->triggered = false;

    if (this->inverted)
        return true;

    switch (this->type)
    {
        case TransitionType::ttRightToLeft:
        {
            this->model->sprite->move(-(this->moveMax / (this->transitionTime / timer)), 0.f);
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->model->sprite->move(this->moveValue - this->moveMax, 0.f);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttLeftToRight:
        {
            this->model->sprite->move((this->moveMax / (this->transitionTime / timer)), 0.f);
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->model->sprite->move(-this->moveValue - this->moveMax, 0.f);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttUpToDown:
        {
            this->model->sprite->move(0.f, (this->moveMax / (this->transitionTime / timer)));
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->model->sprite->move(0.f, -this->moveValue - this->moveMax);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttDownToUp:
        {
            this->model->sprite->move(0.f, -(this->moveMax / (this->transitionTime / timer)));
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->model->sprite->move(0.f, this->moveValue - this->moveMax);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
    }

    return true;
}

bool FrameModelTransition::updateText(float timer)
{
    if (this->text == nullptr)
        return false;

    if (this->fade && this->fadeValue < 255)
    {
        this->fadeValue += (int)(255 / (this->transitionTime / timer));

        if (this->fadeValue > 255)
            this->fadeValue = 255;

        this->text->setColor(sf::Color(this->text->getColor().r,
                                       this->text->getColor().g,
                                       this->text->getColor().b,
                                       this->fadeValue));
    }
    else
        this->triggered = false;

    if (this->inverted)
        return true;

    switch (this->type)
    {
        case TransitionType::ttRightToLeft:
        {
            this->text->move(-(this->moveMax / (this->transitionTime / timer)), 0.f);
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->text->move(this->moveValue - this->moveMax, 0.f);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttLeftToRight:
        {
            this->text->move((this->moveMax / (this->transitionTime / timer)), 0.f);
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->text->move(-this->moveValue - this->moveMax, 0.f);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttUpToDown:
        {
            this->text->move(0.f, (this->moveMax / (this->transitionTime / timer)));
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->text->move(0.f, -this->moveValue - this->moveMax);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
        case TransitionType::ttDownToUp:
        {
            this->text->move(0.f, -(this->moveMax / (this->transitionTime / timer)));
            this->moveValue += this->moveMax / (this->transitionTime / timer);

            if (this->moveValue > this->moveMax)
                this->text->move(0.f, this->moveValue - this->moveMax);

            this->triggered = this->moveValue <= this->moveMax;
            break;
        }
    }

    return true;
}

bool FrameModelTransition::checkType()
{
    return (this->type != TransitionType::ttNone || (this->model == nullptr && this->text == nullptr));
}
