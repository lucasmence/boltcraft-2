#include "manager.hpp"
#include "external/SimpleCollisionDetection/Collision.h"
#include "external/steam/isteamutils.h"
#include "library/mathLib.hpp"

Manager::Manager(GlobalSettings globalSettings)
{
    srand(time(NULL));

    this->texturesList.clear();

    this->language = nullptr;
    this->log = nullptr;
    this->menu = nullptr;
    this->messageBox = nullptr;
    this->dialogBox = nullptr;
    this->globalSettings = globalSettings;
    this->globalSettings.languageChanged = false;
    this->globalSettings.gameMode = "";
    this->globalSettings.hardcore = false;
    this->globalSettings.itemsGravity = true;
    this->globalSettings.itemsBounce = true;
    this->globalSettings.passivesLimitEnabled = false;
    this->m_pSteamUserStats = nullptr;
    this->goldCoinsValue.clear();
    this->goldCoinsItem.clear();

    sf::Music* music = new sf::Music;
    this->music = music;
    this->music->setLoop(true);
    this->currentMusic = "";
    this->currentMusicName = "";
    this->savefile = "";
    this->gameContext = "none";
    this->temporaryContext = "";

    this->loadOptions();

    Map *worldMap = new Map(this);
    this->worldMap = worldMap;

    sf::View *view = new sf::View;
    this->view = view;
    this->viewPosition.x = 0.f;
    this->viewPosition.y = 0.f;
    this->cameraSpeed = sf::Vector2f(0.f, 0.f);
    this->pathNodeMinimapSize = 64.f;
    this->screenBackground = sf::Color::Black;

    sf::Font *localFont = new sf::Font;
    this->font = localFont;
    this->font->loadFromFile(constant::getField(this->constantList, "FONT-TYPE"));

    this->mainIcon.loadFromFile("icon.png");

    this->cursor = new Model(this);
    this->cursor->load(constant::getField(this->constantList, "HUD-CURSOR-MODEL"), sf::Vector2f(0.f, 0.f));

    this->objects.clear();
    this->units.clear();
    this->props.clear();
    this->environments.clear();
    this->environmentsFront.clear();
    this->terrain.clear();
    this->abilities.clear();
    this->passives.clear();
    this->missiles.clear();
    this->specialEffects.clear();
    this->specialEffectsBehind.clear();
    this->floatingTexts.clear();
    this->sounds.clear();
    this->portals.clear();
    this->mapsSave.clear();
    this->items.clear();
    this->triggers.clear();
    this->pathNodes.clear();
    this->transitionStats.clear();
    this->datafileModelHud.clear();
    this->datafileModelGeneral.clear();
    this->saveDataGeneralList.clear();
    this->listenerList.clear();
    this->merchants.clear();
    this->itemDropList.clear();
    this->itemDropListEnvironment.clear();
    this->itemDropListEnvironmentHit.clear();
    this->shadows.clear();
    this->particles.clear();
    this->globalVariables.clear();

    this->menu = nullptr;

    Hud *hud = new Hud(this);
    this->hud = hud;

    this->message = Message();
    this->clientFreezeClick = false;
    this->stageLoading = false;
    this->deletingTerrain = false;
    this->stageLoadingFinal = false;
    this->resetUnitChase = false;
    this->cameraUnlock = false;
    this->useFog = false;
    this->triggerCallEvent = false;
    this->blockMapTeleport = false;
    this->travelBlock = false;
    this->storageClick = false;
    this->candleFog = nullptr;
    this->candleGlobalFog = nullptr;
    this->fpsTimer = 0.f;
    this->clickInterval = 0.f;
    this->loadingInterval = 0.f;
    this->screenScale = 1.f;
    this->pathNodeUpdateInterval = 0.f;
    this->cameraShakeTime = 0.f;
    this->cameraShakeChange = 0.f;
    this->cameraShakePosition = 1;
    this->cameraMoveTimer = 0.f;
    this->cooldownQuestWarning = 0.f;
    this->pathNodeDimension = sf::Vector2f(this->pathNodeSize, this->pathNodeSize);
    this->cameraSpeed = sf::Vector2f(0.f, 0.f);

    this->mapsListAllowed.clear();  
}

Manager::~Manager()
{
    this->log->append("Destroying manager...");

    delete this->log;
}

void Manager::closeGame()
{
    this->log->append("Closing: Unloading map assets...");
    this->stageLoadingFinal = true;
    this->stageLoading = true;

    this->worldMap->unloadMap(*this);

    this->currentGameEvent = CurrentGameEvent::cgeStage;

    this->log->append("Closing: Unloading menu...");

    this->unloadMenu();

    this->log->append("Closing: Unloading remaining lists...");

    this->unloadAllLists();

    this->log->append("Closing: Finished.");

    this->window->close();
}

bool Manager::loadOptions()
{
    this->constantList = constant::loadList();

    this->fontSizeNano = std::stoi(constant::getField(this->constantList, "FONT-NANO"));
    this->fontSizeMicro = std::stoi(constant::getField(this->constantList, "FONT-MICRO"));
    this->fontSizeVeryTiny = std::stoi(constant::getField(this->constantList, "FONT-VERY-TINY"));
    this->fontSizeSmall = std::stoi(constant::getField(this->constantList, "FONT-SMALL"));
    this->fontSizeTiny = std::stoi(constant::getField(this->constantList, "FONT-TINY"));
    this->fontSizeLittle = std::stoi(constant::getField(this->constantList, "FONT-LITTLE"));
    this->fontSizeNormal = std::stoi(constant::getField(this->constantList, "FONT-NORMAL"));
    this->fontSizeLarge = std::stoi(constant::getField(this->constantList, "FONT-LARGE"));
    this->fontSizeVeryLarge = std::stoi(constant::getField(this->constantList, "FONT-VERY-LARGE"));
    this->fontSizeMenuVerySmall = std::stoi(constant::getField(this->constantList, "FONT-MENU-VERY-SMALL"));
    this->fontSizeMenuTiny = std::stoi(constant::getField(this->constantList, "FONT-MENU-TINY"));
    this->fontSizeMenuNormal = std::stoi(constant::getField(this->constantList, "FONT-MENU-NORMAL"));
    this->fontSizeMenuLarge = std::stoi(constant::getField(this->constantList, "FONT-MENU-LARGE"));
    this->fontSizeTextNormal = std::stoi(constant::getField(this->constantList, "FONT-TEXT-NORMAL"));
    this->fontSizeTextLarge = std::stoi(constant::getField(this->constantList, "FONT-TEXT-LARGE"));

    json file = Json::loadFromFile("data/options/constants.json");
    
    this->resetUnitChase = file["CONFIGURATION"].value("reset-unit-chase", false);
    this->cameraUnlock = file["CONFIGURATION"].value("camera-unlock", false);
    this->goldPerLevel = file["CONFIGURATION"].value("gold-per-level", 3.f);
    this->foodConsumptionPerSecond = file["CONFIGURATION"].value("food-consumption-per-second", 0.3f);
    this->starvationDamagePerSecond = file["CONFIGURATION"].value("starvation-damage-per-second", 5.f);
    this->starvationHealthMaxLimit = file["CONFIGURATION"].value("starvation-health-max-limit", 0.5f);
    this->elitePercentageDamageReduction = file["CONFIGURATION"].value("elite-percentage-damage-reduction", 0.f);
    this->tenacityPercentageDamageReduction = file["CONFIGURATION"].value("tenacity-percentage-damage-reduction", 0.f);
    this->healthRestorePerLevel = file["CONFIGURATION"].value("health-restore-per-level", 0.f);
    this->slideCooldown = file["CONFIGURATION"].value("slide-cooldown", 5.f);
    this->globalSettings.railSpeed = file["CONFIGURATION"].value("rail-speed", 4.f);
    this->globalSettings.food = file["CONFIGURATION"].value("food", true);
    this->globalSettings.storageAbilityPassive = file["CONFIGURATION"].value("storage-ability-passive", true);
    this->globalSettings.itemsGravity = file["CONFIGURATION"].value("items-gravity", true);
    this->globalSettings.itemsBounce = file["CONFIGURATION"].value("items-bounce", true);
    this->globalSettings.saveStages = file["CONFIGURATION"].value("save-stages", true);
    this->globalSettings.passivesLimitEnabled = file["CONFIGURATION"].value("passives-limit-enabled", false);
    this->globalSettings.npcDamageOvertimeLethal = file["CONFIGURATION"].value("npc-damage-overtime-lethal", true);
    this->globalSettings.levelCap = file["CONFIGURATION"].value("level-cap", 25);
    this->globalSettings.pathShow = file["CONFIGURATION"].value("path-show", false);
    this->globalSettings.goldDrop = file["CONFIGURATION"].value("gold-drop", true);
    this->globalSettings.hudStatus = file["CONFIGURATION"].value("hud-status", true);
    this->globalSettings.minimapCheckInterval = file["CONFIGURATION"].value("minimap-check-interval", 0.15f);
    this->globalSettings.volumeMusic = file["CONFIGURATION"].value("volume-music", 10.f);
    this->globalSettings.volumeGeneral = file["CONFIGURATION"].value("volume-general", 20.f);
    this->pathNodeSize = file["CONFIGURATION"].value("path-node-size", 64.f);
    this->pathNodeMinimapSize = file["CONFIGURATION"].value("path-node-minimap-size", 64.f);

    for (int index = 0; index < file["GOLD-COINS"].size(); index++)
    {
        this->goldCoinsValue.emplace_back(file["GOLD-COINS"][index].value("value", 0));
        this->goldCoinsItem.emplace_back(file["GOLD-COINS"][index].value("item", ""));
    }

    std::string languageFile = "";
    
    if (this->globalSettings.steam)
        languageFile = SteamUtils()->GetSteamUILanguage();

    bool languageSteamFound = false;
    if (languageFile != "")
        for (int fieldIndex = 0; fieldIndex < file["STEAM-LANGUAGE-DEFAULT"].size(); fieldIndex++)
           if (file["STEAM-LANGUAGE-DEFAULT"][fieldIndex].value("value", "") == languageFile)
            {
                languageFile = file["STEAM-LANGUAGE-DEFAULT"][fieldIndex].value("file", "");
                languageSteamFound = true;
                break;
            }
    
    if (!languageSteamFound)
        languageFile = "";
    
    file.clear();

    file = Json::loadFromFile("data/options/options.json");

    this->resolution = sf::Vector2i(file.value("video-resolution-width", 1280), file.value("video-resolution-height", 720));
    this->fullscreenMode = file.value("video-fullscreen", false);
    this->autoSortActivableItems = file.value("control-auto-sort-activable-items", true); 
    this->globalSettings.debugMode = file.value("debug-mode", false);
    this->globalSettings.extraModes = file.value("extra-modes", false);
    this->globalSettings.tutorialStarted = file.value("tutorial-started", false);

    if (!this->globalSettings.languageChanged)
        this->globalSettings.languageChanged = file.value("misc-language-changed", false);

    std::string originalLanguage = Json::getString(file.value("misc-language", "English"));
    if (languageFile == "" || this->globalSettings.languageChanged)
        languageFile = originalLanguage;
    
    if (this->language == nullptr)
        this->language = new Language(languageFile);
    else
    {
        constant::clearList(this->constantList);
        this->language->reload(languageFile);
    }

    for (auto& player : this->players)
        player->control->loadControls(this);
        
    constant::addNewList(this->constantList, this->language->file, "HUD");
    
    if (this->log == nullptr)
        this->log = new Log(file.value("misc-save-to-file", false));

    this->log->printConsole = file.value("misc-print-console", false);

    this->volumeMusic = file.value("sound-volume-music", 2);
    this->volumeGeneral = file.value("sound-volume-general", 5);

    if (this->music->Playing)
        this->music->setVolume(this->volumeMusic * this->globalSettings.volumeMusic);

    file.clear();

    if (languageFile != originalLanguage)
    {
        json fileUpdate = Json::loadFromFile("data/options/options.json");
        fileUpdate["misc-language"] = languageFile;
        std::ofstream fileStream("data/options/options.json");
        fileStream << fileUpdate;
    }

    if (this->menu)
    {
        if (this->menu->loaded)
            this->menu->updateMenuLanguage();
        if (this->menu->updateVideo)
            this->screenInitialization = false;
        this->menu->updateVideo = false;
    }
        

    return true;
}

void Manager::event(sf::Event &event)
{
    try
    {
        if (this->getLoading())
            return;

        if (event.type == sf::Event::Closed)
            this->closeGame();
        else if(event.type == sf::Event::LostFocus && this->currentGameEvent == CurrentGameEvent::cgeStage && this->getCanControl())
            this->pauseGame();

        bool ignoreMessageBox = !this->checkMessageBox();

        if (event.type == sf::Event::KeyPressed && this->getCanControl())
        {
            /*if (event.key.code == sf::Keyboard::F11 && !this->message.isTyping)
                this->toggleVideoMode();*/

            if (event.key.code == sf::Keyboard::Return && this->globalSettings.debugMode && this->currentGameEvent == CurrentGameEvent::cgeStage && !this->stageLoading && !this->checkMessageBox() && !this->checkDialogBox())
            {
                this->hud->owner->player->control->hotkeyPressed = -1;
                this->hud->owner->player->control->hotkeyPressedMouse = -1;
                this->hud->owner->player->control->mouseButtonPressed = false;
                this->hud->owner->player->control->freezeClick = false;
                this->message.toggleinput(this);
            }

            if (this->currentGameEvent == CurrentGameEvent::cgeStage)
            {
                if (event.key.code == sf::Keyboard::L && !this->message.isTyping && this->cameraUnlock)
                    this->lookedCamera = !this->lookedCamera;
                else if (!this->lookedCamera)
                {
                    if (event.key.code == sf::Keyboard::Right)
                        this->moveView(sf::Vector2f(this->viewPosition.x + 64.f, this->viewPosition.y));
                    else if (event.key.code == sf::Keyboard::Left)
                        this->moveView(sf::Vector2f(this->viewPosition.x - 64.f, this->viewPosition.y));
                    else if (event.key.code == sf::Keyboard::Down)
                        this->moveView(sf::Vector2f(this->viewPosition.x, this->viewPosition.y + 64.f));
                    else if (event.key.code == sf::Keyboard::Up)
                        this->moveView(sf::Vector2f(this->viewPosition.x, this->viewPosition.y - 64.f));
                    else if (event.key.code == sf::Keyboard::Space)
                        this->centerView();
                }

                this->storageClick = false;
                if (this->hud->owner->player->control->recognizeKey(event.key) == 80 && this->hud->gLabelInteract->active && !this->message.isTyping && this->getCanControl())
                {
                    if (this->hud->checkActiveMerchant())
                        this->hud->merchant->close();
                    else
                    {
                        if (!this->hud->updateMerchantsClick(this->hud->positionInteract, { sf::Mouse::Left, 0, 0 }))
                            this->hud->owner->getNearestDialog(this->hud->positionInteract);
                        else
                            this->storageClick = true;
                    }     
                }

                if (this->hud->owner->player->control->recognizeKey(event.key) == 81 && !this->message.isTyping && this->getCanControl())
                {
                    if (!this->hud->storageEnabled)
                        this->hud->openStorage();
                    else
                        this->hud->closeStorage();
                }

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 86 && !this->message.isTyping)
                    this->hud->weaponSpecialCast();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 85 && !this->message.isTyping)
                    this->hud->weaponSwap();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 88 && !this->message.isTyping)
                    this->hud->eat();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 87 && !this->message.isTyping)
                    this->hud->toggleShowSkillTreeChoose();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 82 && !this->message.isTyping)
                    this->hud->toggleSkillTreeBranch();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 83 && !this->message.isTyping)
                    this->hud->togglePassiveTreeBranch();

                else if (this->hud->owner->player->control->recognizeKey(event.key) == 84 && !this->message.isTyping)
                    this->hud->showHelpTooltip();

                for (auto &player : this->players)
                {
                    if (player->type == playerType::ptHuman && !this->message.isTyping)
                    {
                        int key = player->control->recognizeKey(event.key);
                        if (key >= 0)
                        {
                            if (key >= 90 && key <= 93 && player->control->controlMode == ControlMode::cmJoystick)
                            {
                                switch (key)
                                {
                                    case 90:
                                    {
                                        player->control->movementJoystick.up = true;
                                        break;
                                    }
                                    case 91:
                                    {
                                        player->control->movementJoystick.down = true;
                                        break;
                                    }
                                    case 92:
                                    {
                                        player->control->movementJoystick.left = true;
                                        break;
                                    }
                                    case 93:
                                    {
                                        player->control->movementJoystick.right = true;
                                        break;
                                    }
                                }
                            }
                            else 
                                for (auto& unit : this->units)
                                    if (unit->owner == player->id && unit->hero && !this->clientFreezeClick)
                                        unit->onKeyPress(this->getMousePosition(), key);       
                        }
                            
                    }
                }
            }
            else if (this->currentGameEvent == CurrentGameEvent::cgeMenu && !this->checkMessageBox())
                this->menu->keyPress(event.key.code, *this);

            if (this->currentGameEvent == CurrentGameEvent::cgeStage && event.key.code == sf::Keyboard::Escape && this->hud->owner->alive && this->getCanControl())
            {
                if (this->hud->storageEnabled)
                    this->hud->closeStorage();
                else if (this->hud->checkActiveMerchant())
                    this->hud->merchant->close();
                else
                    this->pauseGame();
            }
                
            else if (this->currentGameEvent == CurrentGameEvent::cgeMenu && this->menu->name == "pause" && event.key.code == sf::Keyboard::Escape)
                this->resumeGame();
        }
        else if (event.type == sf::Event::KeyReleased && this->getCanControl())
        {
            for (auto& player : this->players)
            {
                if (player->type == playerType::ptHuman && !this->message.isTyping)
                {
                    int key = player->control->recognizeKey(event.key);
                    if (key >= 0)
                    {
                        if (key >= 90 && key <= 93 && player->control->controlMode == ControlMode::cmJoystick)
                        {
                            switch (key)
                            {
                                case 90:
                                {
                                    player->control->movementJoystick.up = false;
                                    break;
                                }
                                case 91:
                                {
                                    player->control->movementJoystick.down = false;
                                    break;
                                }
                                case 92:
                                {
                                    player->control->movementJoystick.left = false;
                                    break;
                                }
                                case 93:
                                {
                                    player->control->movementJoystick.right = false;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (event.type == sf::Event::TextEntered && this->currentGameEvent == CurrentGameEvent::cgeMenu && !this->checkMessageBox() && event.text.unicode != 13)
            this->menu->textInput(static_cast<char>(event.text.unicode));
        else if (event.type == sf::Event::TextEntered && this->currentGameEvent == CurrentGameEvent::cgeStage && !this->stageLoading)
            this->message.textInput(static_cast<char>(event.text.unicode));
        else if (event.type == sf::Event::MouseButtonPressed && !this->clientFreezeClick && !this->storageClick)
        {

            if (!this->messageBoxClick(this->getMousePosition()) && !this->dialogBoxClick(this->getMousePosition()))
            {
                if (this->currentGameEvent == CurrentGameEvent::cgeMenu && !this->stageLoading && !this->checkMessageBox())
                {
                    this->clientFreezeClick = true;
                    if (!this->menu->mouseClick(this->getMousePosition()))
                        this->menu->mousePress(event.mouseButton, *this);
                }

                if (this->currentGameEvent == CurrentGameEvent::cgeStage && !this->clientFreezeClick && this->hud->owner->alive)
                {
                    bool internalPressMouseButton = true;
                    if (!this->storageClick)
                        internalPressMouseButton = (!this->hud->updateOnClick(this->getMousePosition(), event.mouseButton));

                    if (internalPressMouseButton)
                    {
                        for (auto& player : this->players)
                            if (player->type == playerType::ptHuman)
                                this->pressMouseButton(*player, event.mouseButton);
                    }
                    else if (!this->storageClick)
                        this->clientFreezeClick = true;    
                }
            }
                 
        }
        else if (event.type == sf::Event::MouseButtonReleased)
        {   
            if (this->hud)
                if (this->hud->owner)
                    if (this->hud->owner->player && this->currentGameEvent != CurrentGameEvent::cgeMenu)
                    {
                        if (!this->hud->updateSkillTreeClick(this->getMousePosition(), event.mouseButton))
                        {
                            this->hud->owner->player->control->hotkeyPressedMouse = -1;
                            if (this->hud->owner->player->control->buttonToHotkey(event.mouseButton) == this->hud->owner->player->control->hotkeyPressed)
                                this->hud->owner->player->control->hotkeyPressed = -1;
                        }     
                    }        

            this->clientFreezeClick = false;

            if (this->hud->owner)
                if (this->currentGameEvent == CurrentGameEvent::cgeStage && this->hud->owner->alive)
                    for (auto &player : this->players)
                        if (player->type == playerType::ptHuman && player->control->mouseButtonPressed)
                        {
                            player->control->freezeClick = false;
                            player->control->mouseButtonPressed = false;                        
                        }
        }

        if (event.type == sf::Event::KeyPressed && ((this->checkMessageBox() && !ignoreMessageBox) || this->checkDialogBox()))
        {
            if (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Return)
            {
                this->dialogBoxClick(sf::Vector2f(0.f, 0.f), true);
                this->messageBoxClick(sf::Vector2f(0.f, 0.f), true);
            }
            else
                for (auto& player : this->players)
                    if (player->type == playerType::ptHuman)
                    {
                        if (event.key.code == sf::Keyboard::Up)
                            this->dialogBox->optionArrowMove(false);
                        else if (event.key.code == sf::Keyboard::Down)
                            this->dialogBox->optionArrowMove(true);

                        if (this->dialogBox)
                            this->dialogBox->optionCheckClick(player->control->recognizeKey(event.key));

                        break;
                    }
        }
        else if (event.type == sf::Event::KeyReleased && this->hud->owner)
            if (this->hud->owner->player)
                if (this->hud->owner->player->control->recognizeKey(event.key) == this->hud->owner->player->control->hotkeyPressed)
                    this->hud->owner->player->control->hotkeyPressed = -1;

        this->storageClick = false;
    }
    catch (int exceptionValue)
    {
        this->log->append("Ocorreu uma excecao (event).", exceptionValue);
    }

}

bool Manager::deletePropChunk(Prop* prop)
{
    if (this->stageLoading)
        return false;

    for (auto& chunk : this->worldMap->chunks)
    {
        chunk.props.remove(prop);
    }

    return true;
}

bool Manager::generateRandom(int seed)
{
    if (seed == 0)
        seed = time(NULL);

    srand(seed);
    return true;
}

bool Manager::pauseGame()
{
    this->currentGameEvent = CurrentGameEvent::cgeMenu;
    this->menu->name = "pause";
    this->menu->reset = true;
    return true;
}

bool Manager::resumeGame()
{
    this->startStage();
    this->currentGameEvent = CurrentGameEvent::cgeStage;

    if (this->currentMusic != "")
        this->music->play();

    return true;
}

void Manager::pressMouseButton(Player &player, sf::Event::MouseButtonEvent button)
{
    if (player.control->freezeClick)
        return;

    int buttonId = player.control->recognizeButton(button);
    if (buttonId >= 0)
        for (auto &unit : this->units)
        {
            bool itemDropped = false;
            if (this->hud->owner == unit && buttonId == 0)
            {
                itemDropped = this->hud->dropItemInventory(this->getMousePosition());
                player.control->freezeClick = itemDropped;
            }
            
            if (!itemDropped && unit->owner == player.id && unit->hero)
                unit->onMousePress(this->getMousePosition(), buttonId);
        }
}

void Manager::update()
{
    try
    {
        if (this->menu == nullptr)
        {
            this->menu = new Menu(this->font, this);
            this->menu->load("intro");
        }

        if (!this->screenInitialization)
        {
            this->screenInitialization = true;
            setVideoMode();
            setView();
        }

        this->window->clear(this->screenBackground);

        this->updateFog();

        this->getFps();

        float timer = 0.00f;
        timer = clock.getElapsedTime().asSeconds();
        clock.restart();

        if (this->loadingInterval != 0.f)
        {
            if (this->loadingInterval > 0.f)
                this->loadingInterval -= timer;
            else if (this->loadingInterval < 0.f)
                this->loadingInterval = 0.f;
        }

        if (!this->stageLoading)
            if (this->currentGameEvent == CurrentGameEvent::cgeStage)
            {
                this->screenScale = 1.f;

                if (this->clickInterval > 0.f)
                    this->clickInterval -= timer;
                else if (this->clickInterval < 0.f)
                    this->clickInterval = 0.f;

                if (!this->clientFreezeClick)
                    for (auto &player : this->players)
                        if (player->type == playerType::ptHuman)
                        {
                            player->statistics.timePlayed += timer;
                            if (player->control->mouseButtonPressed)
                                this->pressMouseButton(*player, player->control->pressedMouseButton);
                        }       

                if (this->moveStage)
                {
                    this->stageLoading = true;
                    this->useMapSave = false;
                    std::string mapname = "maps/" + this->stageName;

                    for (auto &mapSave : this->mapsSave)
                        if (!this->useMapSave && mapSave->name == mapname && mapSave->enabled)
                            this->useMapSave = true;

                    this->moveStage = false;
                    this->prepareTransition();
                    this->travelBlock = false;
                    this->worldMap->loadMap(*this, mapname);
                    this->spawnerIndex = 0;    
                    this->applyTransition();
                    this->useMapSave = false;
                    this->stageLoading = false;
                    this->playersOptionsClear();
                    this->hud->minimap->reset();
                }
                else
                {
                    if (this->adaptViewport)
                    this->adaptViewport = false;

                    if (this->lookedCamera)
                        this->centerView();

                    this->shakeCamera(timer);

                    this->updateTerrain(timer);
                    this->updateShadows(timer);
                    this->updateProp(timer);
                    this->updateEnvironment(timer);
                    this->updateSpecialEffectBehind(timer);
                    this->updateMerchant(timer);
                    this->updateFogDrawGlobal();
                    this->updateUnitBefore(timer);
                    this->updateMissile(timer);
                    this->updateAbilities(timer);
                    this->updatePassives(timer);
                    this->updateItem(timer); 
                    this->updateParticles(timer);
                    this->updateEnvironmentFront(timer);
                    this->updateSpecialEffect(timer);
                    this->updateFloatingText(timer);
                    this->updateMap(timer);
                    this->updateFogDraw();
                    this->updateHud(timer, this->getMousePosition());
                    this->updateMessageBox(timer, sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y));
                    this->updatePortal(timer);
                    this->updateTrigger(timer);
                    this->updateMapSave(timer); 
                    this->updateCameraMove(timer);
                    this->updateMusic();

                    this->updateCursor(timer);
                    this->display();
                    this->updateUnitAfter(timer);
                    this->verifyPathNodes(timer);
                }

            }
            else if (this->currentGameEvent == CurrentGameEvent::cgeCinematic)
            {
                this->playersOptionsClear();
                this->screenScale = 1.f;

                if (this->adaptViewport)
                    this->adaptViewport = false;

                if (this->lookedCamera)
                    this->centerView();

                this->shakeCamera(timer);

                this->updateTerrain(timer);
                this->updateShadows(timer);
                this->updateProp(timer);
                this->updateEnvironment(timer);
                this->updateFogDrawGlobal();
                this->updateSpecialEffectBehind(timer); 
                this->updateUnitBefore(timer);
                this->updateMissile(timer);
                this->updateEnvironmentFront(timer);   
                this->updateSpecialEffect(timer);
                this->updateFloatingText(timer);
                this->updateMap(timer);
                this->updateFogDraw();
                this->updateHudCinematic(timer, this->getMousePosition());
                this->updateDialogBox(timer, sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y));
                this->updateMessageBox(timer, sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y));  
                this->updateTrigger(timer);           
                this->updateCameraMove(timer);

                this->updateCursor(timer);
                this->display();
                this->updateUnitAfter(timer); 
            }

        this->updateMenu(timer);
        
    }
    catch (...)
    {
        this->log->append("Ocorreu uma excecao no update.");
        this->closeGame();
    }
}

void Manager::updatePauseView()
{
    if (this->menu->extraViewPosition.x > 0.f || this->menu->extraViewPosition.y > 0.f)    
    {
        this->viewPosition = this->menu->extraViewPosition;
        this->setView();
    }
    else
        this->centerView();
    this->updateTerrain(0.f);
    this->updateShadows(0.f);
    this->updateProp(0.f);
    this->updateEnvironment(0.f);
    this->updateUnitBefore(0.f);
    this->updateParticles(0.f);
    this->updateSpecialEffect(0.f);
    this->updateEnvironmentFront(0.f);

    this->menu->background->setSize(sf::Vector2f(this->resolution.x * this->screenScale, this->resolution.y * this->screenScale));
    this->menu->background->setPosition(this->viewPosition);
    this->menu->background->setFillColor(sf::Color(this->menu->background->getFillColor().r, 
                                                        this->menu->background->getFillColor().g, 
                                                        this->menu->background->getFillColor().b, 150));
    this->draw(*this->menu->background);

    if (this->candleFog && this->useFog)
        this->candleFog->setPosition(this->viewPosition);

    if (this->candleGlobalFog && this->globalSettings.fog)
        this->candleGlobalFog->setPosition(this->viewPosition);

    this->updateFogDraw();
}

void Manager::updateMenuView(float timer)
{
    this->updateTerrain(timer);
    this->updateShadows(timer);
    this->updateProp(timer);
    this->updateEnvironment(timer);
    this->updateSpecialEffect(timer);
    this->updateParticles(timer);
    this->updateEnvironmentFront(timer);
    this->updateMap(timer);

    this->menu->background->setSize(sf::Vector2f(this->resolution.x * this->screenScale + 100.f, this->resolution.y * this->screenScale + 200.f));
    this->menu->background->setPosition(this->viewPosition);
    this->menu->background->move(sf::Vector2f(-100.f + this->menu->extraViewPosition.x, -100.f + this->menu->extraViewPosition.y));
    this->menu->background->setFillColor(sf::Color(this->menu->background->getFillColor().r,
                                                   this->menu->background->getFillColor().g,
                                                   this->menu->background->getFillColor().b, 75));
   
    this->draw(*this->menu->background);
}

void Manager::updateMenu(float timer)
{
    if (this->currentGameEvent != CurrentGameEvent::cgeMenu)
        return;

    if (this->menu->name != "pause" && this->menu->name != "game-over")
    {
        bool triggerRunning = (this->triggers.size() <= 0);
        for (auto& trigger : this->triggers)
            if (trigger->isRunning)
            {
                triggerRunning = true;
                break;
            }

        if (!triggerRunning)
            this->unloadTriggers();
    }
    
    if (this->menu->name == "pause" || this->menu->name == "game-over")
        this->updatePauseView();
    else if (this->menu->frameId != "opening" && this->menu->screenType == ScreenType::stMenu && this->menu->name != "loading")
        this->updateMenuView(timer);

    if ((!this->stageLoading) ||
        (this->stageLoading && !this->stageLoadingFinal && (this->menu->name == "loading" || this->menu->name == "game-over")))
        if (!this->adaptViewport)
            this->adaptMenuView(timer);

    this->menu->update(timer, this->getMousePosition()); 
            
    for (auto& frameModel : this->menu->models)
        if (((frameModel.id == this->menu->frameId || 
            (((frameModel.id == "") || (frameModel.id == "-" && this->menu->frameId != "main-menu" && this->menu->frameId != "intro" && this->menu->frameId != "pause" && this->menu->frameId != "game-over")) &&
            this->menu->frameId != "opening" && this->menu->frameId != "loading")) && frameModel.visible) && frameModel.screenType == this->menu->screenType)
        {
            if (frameModel.model)
            {
                frameModel.model->playAnimation("stand", 0.f, timer);
                if (frameModel.center)
                    frameModel.model->sprite->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameModel.position.x - (frameModel.model->sprite->getGlobalBounds().width / 2.f),
                        this->menu->menuScreenPosition.y + frameModel.position.y));
                else
                    frameModel.model->sprite->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameModel.position.x, this->menu->menuScreenPosition.y + frameModel.position.y));
                this->draw(*frameModel.model->sprite);
                this->updateLight(frameModel.model);
            }
            else if (frameModel.shape)
            {
                if (frameModel.center)
                    frameModel.shape->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameModel.position.x - (frameModel.shape->getGlobalBounds().width / 2.f),
                                                               this->menu->menuScreenPosition.y + frameModel.position.y));
                else
                    frameModel.shape->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameModel.position.x, this->menu->menuScreenPosition.y + frameModel.position.y));
                this->draw(*frameModel.shape);
            }
            
        } 

    this->draw(*this->menu->focusOption);

    for (auto& frameText : this->menu->labels)
        if ((frameText.id == this->menu->frameId || (((frameText.id == "") || (frameText.id == "-" && 
            this->menu->frameId != "main-menu" && this->menu->frameId != "intro" && this->menu->frameId != "pause" && this->menu->frameId != "game-over")) &&
            this->menu->frameId != "opening" && this->menu->frameId != "loading")) && frameText.screenType == this->menu->screenType && frameText.visible)
        {
            if (frameText.center)
                frameText.label->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameText.position.x - (frameText.label->getGlobalBounds().width / 2.f),
                    this->menu->menuScreenPosition.y + frameText.position.y));
            else
                frameText.label->setPosition(sf::Vector2f(this->menu->menuScreenPosition.x + frameText.position.x, this->menu->menuScreenPosition.y + frameText.position.y));
            this->draw(*frameText.label);
        }

    this->updateMessageBox(timer, sf::Vector2f(this->menu->menuScreenPosition.x, this->view->getSize().y + this->menu->menuScreenPosition.y));

    if (this->menu->keyPressWaiting)
    {
        this->draw(*this->menu->backgroundPressKeyWait);
        this->draw(*this->menu->labelPressKeyWait);
    }

    this->updateCursor(timer);
    this->display();
    
}

void Manager::updateMap(float timer)
{
    if (this->worldMap->weather != nullptr)
        if (this->worldMap->weather->active)
        {
            this->worldMap->weather->sound = (this->currentGameEvent != CurrentGameEvent::cgeMenu && this->currentGameEvent != CurrentGameEvent::cgeLoading);
            this->worldMap->weather->update(timer);
            for (auto& shape : this->worldMap->weather->shapeList)
                this->draw(*shape.shape);
            for (auto& effect : this->worldMap->weather->effectList)
                if (effect.durationTime < effect.durationMax)
                    this->draw(*effect.shape);
        } 

    this->worldMap->updateParticles(timer);
}

sf::Vector2f Manager::getMousePosition()
{
    sf::Vector2i pixelPosition = sf::Mouse::getPosition(*this->window);
    return window->mapPixelToCoords(pixelPosition);
}

/***************************************************/
/******************* T E X T U R E *****************/
/***************************************************/

sf::Texture *Manager::findTexture(std::string name, std::string textureName)
{
    for (auto &texture : this->texturesList)
        if (texture->name == name)
            return texture->texture;

    TextureLoader *texture = new TextureLoader(name, textureName);
    this->texturesList.push_back(texture);
    return texture->texture;
}

/***************************************************/
/******************* M E N U ***********************/
/***************************************************/

void Manager::unloadMenu()
{
    this->log->append( "Menu: Destroying frameTexts...");
    this->menu->labels.erase(this->menu->labels.begin(), this->menu->labels.end());
    /*for (std::vector<FrameText>::iterator iterator = this->menu->labels.begin(); iterator != this->menu->labels.end(); ++iterator)
        this->menu->labels.erase(iterator);*/
    //this->menu->labels.clear();

    this->log->append("Menu: Destroying models...");
    this->menu->models.erase(this->menu->models.begin(), this->menu->models.end());
    /*for (std::vector<FrameModel>::iterator iterator = this->menu->models.begin(); iterator != this->menu->models.end(); ++iterator)
        this->menu->models.erase(iterator);*/
    //this->menu->models.clear();

    this->log->append( "Menu: Destroying menu...");
    delete this->menu;
}

void Manager::unloadAllStages()
{
    this->currentGameEvent = CurrentGameEvent::cgeStage;
    this->worldMap->unloadMap(*this);

    while (this->mapsSave.size() > 0)
        this->delMapSave(*this->mapsSave.back());
    this->mapsSave.clear();
}

void Manager::gameOver()
{
    for (auto& player : this->players)
    {
        player->control->hotkeyPressed = -1;
        player->control->hotkeyPressedMouse = -1;
        player->control->mouseButtonPressed = false;
        player->control->freezeClick = false;
    }

    if (this->globalSettings.hardcore)
    {
        this->screenBackground = sf::Color(0,0,0,255);
        save::deleteSave(this->savefile);
        this->menu->name = "game-over-hardcore";
    }
    else
        this->menu->name = "game-over";
       
    this->menu->extraViewPosition = this->viewPosition;
    this->currentGameEvent = CurrentGameEvent::cgeMenu;
    this->menu->reset = true;
}

void Manager::startStage()
{
    this->lookedCamera = true;
    this->centerView();
}

void Manager::loadingScreen()
{
    this->currentGameEvent = CurrentGameEvent::cgeMenu;
    this->menu->name = "loading";
    this->menu->reset = true;
    this->update();
}

/***************************************************/
/******************* V I D E O *********************/
/***************************************************/

sf::FloatRect Manager::getWindowDimension()
{
    return sf::FloatRect(this->viewPosition.x, this->viewPosition.y, this->resolution.x, this->resolution.y);
}

bool Manager::draw(Model& model)
{
    return this->draw(*model.sprite);
}

bool Manager::draw(sf::Sprite& sprite)
{
    if (!sprite.getGlobalBounds().intersects(this->getWindowDimension()) && this->currentGameEvent != CurrentGameEvent::cgeMenu)
        return false;

    this->windowDraw(sprite);

    return true;
}

bool Manager::draw(sf::Text& text)
{
    this->windowDraw(text);

    return true;
}

bool Manager::draw(sfe::RichText& text)
{
    this->windowDraw(text);

    return true;
}

bool Manager::draw(sf::Shape& shape)
{
    if (!shape.getGlobalBounds().intersects(this->getWindowDimension()) && this->currentGameEvent != CurrentGameEvent::cgeMenu)
        return false;

    this->windowDraw(shape);

    return true;
}

bool Manager::windowDraw(const sf::Drawable& drawable, const sf::RenderStates& states)
{
    this->window->draw(drawable, states);
    return true;
}

bool Manager::display()
{ 
    this->window->display();
    return true;
}

void Manager::updateFogDrawGlobal()
{
    if (!this->globalSettings.fog || this->currentGameEvent != CurrentGameEvent::cgeStage)
        return;
    
    if (!this->candleGlobalFog)
    {
        this->candleGlobalFog = new candle::LightingArea(candle::LightingArea::FOG,
            sf::Vector2f(this->menu->extraViewPosition.x, this->menu->extraViewPosition.y),
            sf::Vector2f(this->resolution.x * this->screenScale + 100.f, this->resolution.y * this->screenScale + 200.f));
        this->candleGlobalFog->setAreaColor(sf::Color(0,0,0,60));
    }

    if (this->hud->owner)
    {
        this->candleGlobalFog->clear();
        this->candleGlobalFog->setPosition(sf::Vector2f(this->viewPosition.x - 100.f, this->viewPosition.y - 100.f));
        this->candleGlobalFog->display();
        this->window->draw(*this->candleGlobalFog);
    }
    
}

void Manager::updateFogDraw()
{
    if (!this->candleFog || !this->useFog)
        return;

    this->candleFog->clear();
    this->candleFog->setPosition(sf::Vector2f(this->viewPosition.x - 100.f, this->viewPosition.y - 100.f));
    this->candleFog->draw(this->candleLight);
    this->candleFog->display();

    this->window->draw(*this->candleFog);
}

bool Manager::updateFog()
{
    if (!this->useFog || !this->hud->owner)
    {
        this->removeFog();
        return false;
    }

    if (!this->hud->owner->model)
        return false;

    this->candleLight.setPosition(this->hud->owner->model->getPosition(PositionRegion::prCenter));

    if (!this->candleFog)
        return false;

    return true;
}

bool Manager::shakeCameraSet(float value)
{
    this->cameraShakeTime = value > 0.f && value > this->cameraShakeTime ? value : this->cameraShakeTime;
    return true;
}

bool Manager::shakeCamera(float timer)
{
    if (this->cameraShakeTime <= 0.f)
        return false;

    this->cameraShakeTime -= timer;
    this->cameraShakeChange += timer;

    if (this->cameraShakeChange >= 0.05f)
    {
        this->cameraShakePosition *= -1;
        this->cameraShakeChange = 0.f;
    }
        
    this->moveView(sf::Vector2f(this->viewPosition.x, this->viewPosition.y + 5.f * this->cameraShakePosition));
    this->window->setView(*this->view);
    return true;
}

bool Manager::generateFog(float range, sf::Color color)
{
    if (this->useFog)
        return false;

    this->useFog = true;

    if (range <= 0.f)
        range = this->resolution.x * 0.9f;

    this->candleLight.setRange(range);

    if (!this->candleFog)
        this->candleFog = new candle::LightingArea(candle::LightingArea::FOG,
                                                   sf::Vector2f(this->menu->extraViewPosition.x, this->menu->extraViewPosition.y),
                                                   sf::Vector2f(this->resolution.x * this->screenScale + 100.f, this->resolution.y * this->screenScale + 200.f));
    this->candleFog->setAreaColor(color);
    return true;
}

bool Manager::removeFog()
{
    this->useFog = false;
    if (this->candleFog)
        delete this->candleFog;
    this->candleFog = nullptr;
    return true;
}

bool Manager::getLoading()
{
    return (this->deletingTerrain ||
            this->stageLoading ||
            this->stageLoadingFinal ||
            this->useMapSave ||
            this->moveStage ||
            this->currentGameEvent == CurrentGameEvent::cgeLoading ||
            this->loadingInterval > 0.f ||
            !this->screenInitialization);
}

void Manager::getFps()
{
    this->window->setFramerateLimit(60);
    this->window->setVerticalSyncEnabled(false);

    sf::Time time = this->clock.getElapsedTime();
    this->fpsTimer += time.asSeconds();
    if (this->fpsTimer >= 1.f)
    {
        this->fpsValue = 1.0f / time.asSeconds();
        this->fpsTimer = 0.f;
    }
}

void Manager::centerView()
{
    int playerId = 0;
    bool playerFound = false;

    for (auto &player : this->players)
    {
        if (!playerFound && player->type == playerType::ptHuman)
        {
            playerFound = true;
            playerId = player->id;
        }
    }

    bool unitFound = false;
    for (auto &unit : this->units)
    {
        if (!unitFound && unit->owner == playerId && unit->hero)
        {
            unitFound = true;
            this->viewPosition.x = unit->model->sprite->getPosition().x - (this->resolution.x / 2);
            this->viewPosition.y = unit->model->sprite->getPosition().y - (this->resolution.y / 2);
            setView();
        }
    }
}

void Manager::moveView(sf::Vector2f position)
{
    checkMoveViewMapBounds(position);
    this->view->move(position.x-this->viewPosition.x, position.y-this->viewPosition.y);
    this->viewPosition.x = position.x;
    this->viewPosition.y = position.y;
    this->window->setView(*this->view);
}

void Manager::checkViewMapBounds()
{
    checkMoveViewMapBounds(viewPosition);
}

void Manager::checkMoveViewMapBounds(sf::Vector2f &position)
{
    const float MINIMUM_MAP_RANGE = -32.f;
    const float MAXIMUM_MAP_RANGE = 64.f;

    if (position.x < MINIMUM_MAP_RANGE)
        position.x = MINIMUM_MAP_RANGE;
    if (position.y < MINIMUM_MAP_RANGE)
        position.y = MINIMUM_MAP_RANGE;

    sf::Vector2f canvasSize(this->worldMap->globalSize.x + MAXIMUM_MAP_RANGE - this->resolution.x,
                            this->worldMap->globalSize.y + MAXIMUM_MAP_RANGE - this->resolution.y);

    if (canvasSize.x < MINIMUM_MAP_RANGE)
        canvasSize.x = MINIMUM_MAP_RANGE;;
    if (canvasSize.y < MINIMUM_MAP_RANGE)
        canvasSize.y = MINIMUM_MAP_RANGE;;

    if (position.x > canvasSize.x)
        position.x = canvasSize.x;
    if (position.y > canvasSize.y)
        position.y = canvasSize.y;
}

void Manager::setView()
{
    this->checkViewMapBounds();
    this->view->reset(sf::FloatRect(this->viewPosition.x, this->viewPosition.y, this->resolution.x, this->resolution.y));
    this->window->setMouseCursorVisible(false);
    this->window->setMouseCursorGrabbed(this->currentGameEvent == CurrentGameEvent::cgeStage);
    this->window->setView(*this->view);
}

void Manager::toggleVideoMode()
{
    this->fullscreenMode = (!this->fullscreenMode);
    adaptMenuView(0.f);
    setVideoMode();
    setView();
    if (this->checkMessageBox())
        this->messageBox->resize();
    if (this->checkDialogBox())
        this->dialogBox->resize();
}

void Manager::adaptMenuView(float timer)
{
    if (this->currentGameEvent == CurrentGameEvent::cgeMenu)
    {
        if (!this->updateCameraMove(timer))
        {
            this->viewPosition.x = 0.f - (this->resolution.x / 2);
            this->viewPosition.y = 0.f - (this->resolution.y / 2);

            this->setView();
        }

        if (this->resolution.x < 1000 || this->resolution.y < 1000)
        {
            this->view->move(200.f, 200.f);
            this->view->zoom(1.4f);
            this->screenScale = 1.4f;
        }
        else
            this->screenScale = 1.f;

        this->window->setView(*this->view);  
    }
    else
        this->screenScale = 1.f;
}

void Manager::setVideoMode()
{
    if (this->fullscreenMode)
        this->window->create(sf::VideoMode(this->resolution.x, this->resolution.y), this->globalSettings.caption, sf::Style::Fullscreen);
    else
    {

        this->window->create(sf::VideoMode(this->resolution.x, this->resolution.y), this->globalSettings.caption, sf::Style::Default);
        this->window->setIcon(this->mainIcon.getSize().x, this->mainIcon.getSize().y, this->mainIcon.getPixelsPtr());
    }

}

bool Manager::checkObjectVisible(Model *model)
{
    if (model != nullptr)
    {
         sf::FloatRect dimensions = model->sprite->getGlobalBounds();
         sf::FloatRect screenSize = sf::FloatRect(this->viewPosition.x,
                                                  this->viewPosition.y,
                                                  this->resolution.x,
                                                  this->resolution.y);

         return (screenSize.intersects(dimensions));
    }
    else
        return false;
}

bool Manager::updateCameraMove(float timer)
{
    if (this->cameraMoveTimer > 0.f)
    {
        if (timer > 0) 
            if (this->currentGameEvent != CurrentGameEvent::cgeMenu)
            {
                this->cameraMoveTimer -= timer;

                this->viewPosition.x += this->cameraSpeed.x * timer;
                this->viewPosition.y += this->cameraSpeed.y * timer;

                if (this->cameraMoveTimer <= 0.f)
                {
                    this->cameraMoveTimer = 0.f;
                    this->viewPosition = this->cameraFinalPosition; 
                }
            }
            else if (this->menu->timeMaxEvent <= 0.f)
            {
                this->cameraMoveTimer -= timer;

                this->viewPosition.x += this->cameraSpeed.x * timer;
                this->viewPosition.y += this->cameraSpeed.y * timer;

                this->menu->menuScreenPosition.x += this->cameraSpeed.x * timer;
                this->menu->menuScreenPosition.y += this->cameraSpeed.y * timer;

                if (this->cameraMoveTimer <= 0.f)
                {    
                    this->cameraMoveTimer = this->menu->menuMapSelected.duration;
                    if (this->menu->menuMapSelected.positionMax.x != 0.f)
                        this->cameraSpeed.x *= -1.f;
                    if (this->menu->menuMapSelected.positionMax.y != 0.f)
                        this->cameraSpeed.y *= -1.f;       
                }
            }
                 
        this->setView();
        
        return true;
    }
    return false;
}

bool Manager::updateMusic()
{
    if (this->music->getLoop() || this->worldMap->musics.size() <= 0 || this->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    if (this->music->getStatus() == sf::SoundStream::Stopped)
        this->worldMap->playMusic(this->worldMap->musics.at(MathLib::getRandomNumberListException(this->worldMap->musics.size(), MathLib::getQueueStringOrder(this->worldMap->musics, this->currentMusicName, -1))), *this);

    return true;
}

/***************************************************/
/***************** M E R C H A N T *****************/
/***************************************************/

void Manager::addMerchant(Merchant& merchant)
{
    this->merchants.push_back(&merchant);
    this->addObject(merchant);
}

void Manager::delMerchant(Merchant& merchant)
{
    this->merchants.remove(&merchant);
    this->delObject(merchant);
}

void Manager::updateMerchant(float timer)
{
    for (auto& merchant : this->merchants)
    {  
        merchant->update(timer);
        if (this->hud->loaded)
            if (!this->globalSettings.fog || this->hud->owner->sight->modelSighted(merchant->model, this->hud->owner->model->getPosition(PositionRegion::prSight), true))
            {
                if (merchant->shadow)
                    this->draw(*merchant->shadow);
                this->draw(*merchant->model->sprite);
                this->draw(*merchant->label);
            } 
    }
}

/***************************************************/
/********************** H U D **********************/
/***************************************************/

void Manager::updateCursor(float timer)
{
    this->cursor->sprite->setScale(this->screenScale, this->screenScale);
    this->cursor->sprite->setPosition(this->getMousePosition());
    this->draw(*this->cursor->sprite);
}

void Manager::loadHud()
{
    if (this->hud != nullptr)
    {
        this->hud->loaded = false;
        this->hud->firstTime = false;
    }
}

void Manager::updateHudCinematic(float timer, sf::Vector2f position)
{
    if (this->hud->loaded)
        this->hud->updateCinematicCanvas();
    else
        for (auto& unit : this->units)
            if (unit->hero && unit->player->type == playerType::ptHuman)
            {
                this->hud->load(unit,
                    sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y),
                    font,
                    *this->language);
                this->hud->manager = this;
                break;
            }

    if (this->hud->loaded)
    {
        this->draw(*this->hud->cinematicHeader);
        this->draw(*this->hud->cinematicFooter);
    }
}

void Manager::updateHud(float timer, sf::Vector2f position)
{
    if (this->hud->loaded)
        this->hud->update(timer, sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y));
    else
        for (auto& unit : this->units)
            if (unit->hero && unit->player->type == playerType::ptHuman)
            {
                this->hud->load(unit,
                    sf::Vector2f(this->viewPosition.x, this->view->getSize().y + this->viewPosition.y),
                    font,
                    *this->language);
                this->hud->manager = this;
                break;
            }

    if (this->hud->loaded)
    {
        if (!this->getCanControl())
            return;

        if (this->globalSettings.fog && this->hud->owner && this->currentGameEvent != CurrentGameEvent::cgeMenu)
            if (this->hud->owner->alive)
            {
                this->hud->owner->light.setRange(this->hud->owner->getSightRadius());
                this->window->draw(this->hud->owner->light);
                this->hud->owner->sight->update(this, this->hud->owner->model->getPosition(PositionRegion::prSight), this->hud->owner->light.getRange() * 0.66f, timer);
                this->window->draw(*this->hud->owner->sight->polygon);
            }
       
        if (this->hud->layoutVisibility.minimap && this->worldMap->minimapEnabled)
        {
            this->hud->minimap->update(timer);
            sf::Texture textureMinimap;
            textureMinimap.loadFromImage(this->hud->minimap->mapImage);
            this->hud->minimap->sprite.setTexture(textureMinimap, true);
            this->hud->minimap->sprite.setScale(this->hud->layoutScale.minimap, this->hud->layoutScale.minimap);
            this->hud->minimap->sprite.setPosition(sf::Vector2f(this->viewPosition.x + this->view->getSize().x - this->hud->minimap->sprite.getGlobalBounds().width - this->hud->layoutPosition.minimap.x,
                                                                this->view->getSize().y + this->viewPosition.y - this->hud->layoutPosition.minimap.y));

            if (this->hud->minimap->sprite.getGlobalBounds().contains(this->getMousePosition()))
                this->hud->minimap->sprite.setColor(sf::Color(255, 255, 255, 90));
            else
                this->hud->minimap->sprite.setColor(sf::Color(255, 255, 255, 255));

            this->window->draw(this->hud->minimap->sprite);
        }

        this->draw(*this->hud->helpIcon);
        if (this->hud->gLabelHelp)
        {
            this->draw(*this->hud->gLabelHelp->shapeBackground);
            if (this->hud->gLabelHelp->icon)
                this->draw(*this->hud->gLabelHelp->icon);
            if (this->hud->gLabelHelp->label)
                this->draw(*this->hud->gLabelHelp->label);
        } 
        
        int alpha = 255;
        this->hud->showTooltip = true;
        if (!this->hud->showTooltip)
            alpha = 50;

        if (this->hud->layoutVisibility.timer)
            this->draw(*this->hud->labelTimer);

        this->hud->healthBar->barSource->setFillColor(sf::Color(this->hud->healthBar->barSource->getFillColor().r,
                                                                this->hud->healthBar->barSource->getFillColor().g,
                                                                this->hud->healthBar->barSource->getFillColor().b, alpha));
        this->hud->energyBar->barSource->setFillColor(sf::Color(this->hud->energyBar->barSource->getFillColor().r,
                                                                this->hud->energyBar->barSource->getFillColor().g,
                                                                this->hud->energyBar->barSource->getFillColor().b, alpha));
        this->hud->experienceBar->barSource->setFillColor(sf::Color(this->hud->experienceBar->barSource->getFillColor().r,
                                                                    this->hud->experienceBar->barSource->getFillColor().g,
                                                                    this->hud->experienceBar->barSource->getFillColor().b, 
                                                                    this->hud->experienceBar->barSource->getFillColor().a));
        this->hud->adrenalineBar->barSource->setFillColor(sf::Color(this->hud->adrenalineBar->barSource->getFillColor().r,
                                                                    this->hud->adrenalineBar->barSource->getFillColor().g,
                                                                    this->hud->adrenalineBar->barSource->getFillColor().b,
                                                                    this->hud->adrenalineBar->barSource->getFillColor().a));
        this->hud->foodBar->barSource->setFillColor(sf::Color(this->hud->foodBar->barSource->getFillColor().r,
                                                              this->hud->foodBar->barSource->getFillColor().g,
                                                              this->hud->foodBar->barSource->getFillColor().b, alpha));
        this->hud->unitIcon->sprite->setColor(sf::Color(this->hud->unitIcon->sprite->getColor().r,
                                                        this->hud->unitIcon->sprite->getColor().g,
                                                        this->hud->unitIcon->sprite->getColor().b, alpha));
        this->hud->storageButton->sprite->setColor(sf::Color(this->hud->storageButton->sprite->getColor().r,
                                                             this->hud->storageButton->sprite->getColor().g,
                                                             this->hud->storageButton->sprite->getColor().b, alpha));
   
        if (this->hud->layoutVisibility.healthBar)
        {
            this->hud->healthBar->draw();
            this->draw(*this->hud->labelHealth);
        }
        if (this->hud->layoutVisibility.energyBar && Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->hud->owner->stats) > 10.f)
        {
            this->hud->energyBar->draw();
            this->draw(*this->hud->labelEnergy);
        }
        if (this->hud->layoutVisibility.experienceBar)
        {
            if (this->hud->experienceBar->draw())
                this->draw(*this->hud->labelLevel);
        }
        if (this->hud->adrenalineBar->draw())
            this->draw(*this->hud->labelAdrenalineValue);
        if (this->hud->layoutVisibility.info) this->draw(*this->hud->infoFramePermanent);
        if (this->hud->layoutVisibility.portrait) this->draw(*this->hud->unitIcon->sprite);
        if (this->hud->layoutVisibility.bag) this->draw(*this->hud->storageButton->sprite);
        if (this->hud->layoutVisibility.gold)
        {
            this->draw(*this->hud->goldIcon->sprite);
            if (this->hud->layoutVisibility.gold) this->draw(*this->hud->labelGold);
        }
        if (this->hud->layoutVisibility.info)
        {
            this->draw(*this->hud->armorMagicalIcon->sprite);
            this->draw(*this->hud->armorPhysicalIcon->sprite);
            this->draw(*this->hud->movementSpeedIcon->sprite);
            this->draw(*this->hud->healthRegenerationIcon->sprite);
            this->draw(*this->hud->energyRegenerationIcon->sprite);
            this->draw(*this->hud->infoFrame);
            this->draw(*this->hud->labelInfo);
            this->draw(*this->hud->labelArmor);
            this->draw(*this->hud->labelArmorMagical);
            this->draw(*this->hud->labelMovementSpeed);
            this->draw(*this->hud->labelEnergyRegeneration);
            this->draw(*this->hud->labelHealthRegeneration);
        }
        
        if (this->globalSettings.food && this->hud->layoutVisibility.foodBar)
        {
            this->hud->foodBar->draw();
            this->draw(*this->hud->labelFood);
            this->draw(*this->hud->foodIcon->sprite);
        }
           
        if (this->hud->gLabelInteract->active)
            if (this->hud->gLabelInteract->label)
                this->draw(*this->hud->gLabelInteract->label);
        
        if (this->hud->layoutVisibility.skill)
        {
            for (auto& skillFrame : hud->skillsFrame)
                this->draw(*skillFrame);

            std::vector<SkillIcon*> skillIconList = {};
            if (this->hud->skillIconMovementAbility)
                skillIconList.emplace_back(this->hud->skillIconMovementAbility);
            if (this->hud->skillIconQuickCooldown)
                skillIconList.emplace_back(this->hud->skillIconQuickCooldown);
            skillIconList.insert(skillIconList.end(), this->hud->skillIcons.begin(), this->hud->skillIcons.end());

            for (auto& skillIcon : skillIconList)
            {
                skillIcon->icon->sprite->setColor(sf::Color(skillIcon->icon->sprite->getColor().r,
                                                            skillIcon->icon->sprite->getColor().g,
                                                            skillIcon->icon->sprite->getColor().b, 
                                                            skillIcon == this->hud->skillIconQuickCooldown ? skillIcon->icon->sprite->getColor().a : alpha));
                this->draw(*skillIcon->icon->sprite);

                if (skillIcon->labelCharges != nullptr)
                    if (skillIcon->labelCharges->getString() != "")
                    {
                        if (skillIcon->shapeChargesBackground != nullptr)
                            this->draw(*skillIcon->shapeChargesBackground);
                        this->draw(*skillIcon->labelCharges);
                    }

                if (skillIcon->labelEnergyCost != nullptr && skillIcon->ability->energyCost >= 1.f)
                    if (skillIcon->labelEnergyCost->getString() != "")
                    {
                        if (skillIcon->shapeEnergyCost != nullptr)
                            this->draw(*skillIcon->shapeEnergyCost);
                        this->draw(*skillIcon->labelEnergyCost);
                    }

                if (skillIcon->shapeHotkey)
                    this->draw(*skillIcon->shapeHotkey);

                if (skillIcon->iconHotkey)
                    this->draw(*skillIcon->iconHotkey);
                else if (skillIcon->labelHotkey)
                    this->draw(*skillIcon->labelHotkey);

                this->draw(*skillIcon->iconCooldown->sprite);

                if (skillIcon->labelCooldown->getString() != "" && skillIcon->labelCooldown->getString() != "0.0")
                    this->draw(*skillIcon->labelCooldown);
            }
        }
            
        if (this->hud->layoutVisibility.passive)
        {
            for (auto& passiveFrame : hud->passivesFrame)
                this->draw(*passiveFrame);

            for (auto& passiveIcon : hud->passiveIcons)
            {
                passiveIcon->icon->sprite->setColor(sf::Color(passiveIcon->icon->sprite->getColor().r,
                    passiveIcon->icon->sprite->getColor().g,
                    passiveIcon->icon->sprite->getColor().b, alpha));
                this->draw(*passiveIcon->icon->sprite);
                this->draw(*passiveIcon->iconCooldown->sprite);

                if (passiveIcon->labelCooldown->getString() != "" && passiveIcon->labelCooldown->getString() != "0.0")
                    this->draw(*passiveIcon->labelCooldown);
            }
        }

        if (this->hud->layoutVisibility.item)
        {
            if (this->hud->keyIcon)
                this->draw(*this->hud->keyIcon->sprite);

            if (!this->hud->storageEnabled && !this->hud->merchant && this->hud->itemIconsWeaponSwapHint.size() >= 2)
            {
                for (auto& itemIcon : this->hud->itemIconsWeaponSwapHint)
                    this->draw(*itemIcon->icon->sprite);

                this->draw(*this->hud->weaponSwapArrow);
                this->draw(*this->hud->tooltipWeaponSwapHotkey);
                this->draw(*this->hud->labelWeaponSwapHotkey);
            }

            if (!this->hud->storageEnabled && !this->hud->merchant && this->hud->itemIconCurrentFood)
            {
                this->draw(*this->hud->itemIconCurrentFood->icon);
                this->draw(*this->hud->tooltipFoodHotkey);
                this->draw(*this->hud->labelFoodHotkey);
            }

            for (auto& itemFrame : hud->itemsFrame)
                this->draw(*itemFrame);

            for (auto& itemIcon : hud->itemIcons)
            {
                if (itemIcon->icon != nullptr)
                {
                    itemIcon->icon->sprite->setColor(sf::Color(itemIcon->icon->sprite->getColor().r,
                                                               itemIcon->icon->sprite->getColor().g,
                                                               itemIcon->icon->sprite->getColor().b, alpha));
                    this->draw(*itemIcon->icon->sprite);
                    if (itemIcon->item->useAbility && itemIcon->item->ability != nullptr && itemIcon->iconCooldown != nullptr)
                    {
                        if (itemIcon->labelCharges != nullptr)
                            if (itemIcon->labelCharges->getString() != "")
                            {
                                if (itemIcon->shapeChargesBackground != nullptr)
                                    this->draw(*itemIcon->shapeChargesBackground);
                                this->draw(*itemIcon->labelCharges);
                            }

                        this->draw(*itemIcon->iconCooldown->sprite);
                        if (itemIcon->labelCooldown->getString() != "" && itemIcon->labelCooldown->getString() != "0.0")
                            this->draw(*itemIcon->labelCooldown);

                    }
                }

                if (itemIcon->shapeHotkey)
                    this->draw(*itemIcon->shapeHotkey);

                if (itemIcon->labelHotkey)
                    this->draw(*itemIcon->labelHotkey);
            }

            if (this->hud->showAdrenalineIcon)
            {
                this->draw(*this->hud->adrenalineIcon->sprite);
                this->draw(*this->hud->tooltipAdrenalineHotkey);
                this->draw(*this->hud->labelAdrenalineHotkey);
            }                                     
        }
        

        if (this->hud->layoutVisibility.bag && this->hud->gLabelStorageHotkey->active)
        {
            if (this->hud->gLabelStorageHotkey->shapeBackground)
                this->draw(*this->hud->gLabelStorageHotkey->shapeBackground);
            if (this->hud->gLabelStorageHotkey->label)
                this->draw(*this->hud->gLabelStorageHotkey->label);
        }

        if (this->hud->owner->chargingAbility)
            if (this->hud->owner->chargingAbility->loadTimeMax > 0.f)
            {
                this->draw(*this->hud->abilityChargeBarBackground);
                this->draw(*this->hud->abilityChargeBarPower);
            }

        if (this->hud->checkActiveMerchant())
        {
            this->draw(*this->hud->merchantFrame);
            this->draw(*this->hud->merchantButtonArrowLeft->sprite);
            this->draw(*this->hud->merchantButtonArrowRight->sprite);
            this->draw(*this->hud->merchantButtonClose->sprite);
            this->draw(*this->hud->merchantLabelGold);
            this->draw(*this->hud->merchantLabelPage);
            for (auto& merchantItem : this->hud->merchantItems)
            {
                
                if (merchantItem->icon != nullptr && merchantItem->active)
                {
                    this->draw(*merchantItem->frame);
                    this->draw(*merchantItem->icon->sprite);
                }
                    
                this->draw(*merchantItem->label);
            }
        }

        if (this->hud->storageEnabled)
        {
            this->draw(*this->hud->storageFrame);
            this->draw(*this->hud->storageLabelItems);   
            this->draw(*this->hud->storageLabelClose);
            
            if (this->globalSettings.storageAbilityPassive)
            {
                this->draw(*this->hud->storageLabelSkills);
                this->draw(*this->hud->storageLabelPassives);
            }

            this->draw(*this->hud->storageHoverFrame);

            for (auto& frame : this->hud->storageFrames)
                this->draw(*frame);

            for (auto& item : this->hud->storageItems)
            {
                this->draw(*item->model->sprite);

                if (item->modelStackShape != nullptr && item->modelStackLabel != nullptr)
                {
                    this->draw(*item->modelStackShape);
                    this->draw(*item->modelStackLabel);
                } 
            }      
        }

        if (this->hud->layoutVisibility.status)
            for (auto& statusIcon : hud->statusIcons)
            {
                this->draw(*statusIcon->icon->sprite);
                if (statusIcon->stack > 1 && statusIcon->labelStacks != nullptr && statusIcon->shapeStacksBackground != nullptr)
                {
                    this->draw(*statusIcon->shapeStacksBackground);
                    this->draw(*statusIcon->labelStacks);
                }
            } 

        this->hud->updateSelectSubclass(timer, this->viewPosition);

        if (this->hud->selectSubclass)
        {
            
            this->menu->background->setSize(sf::Vector2f(this->resolution.x* this->screenScale, this->resolution.y* this->screenScale));
            this->menu->background->setPosition(this->viewPosition);
            this->menu->background->setFillColor(sf::Color(this->menu->background->getFillColor().r,
                                                           this->menu->background->getFillColor().g,
                                                           this->menu->background->getFillColor().b, 150));
            this->draw(*this->menu->background);

            if (this->hud->selectionLabel)
                this->draw(*this->hud->selectionLabel->label);

            for (auto& subclass : this->hud->listSubclasses)
                if (subclass->button->active)
                {
                    this->draw(*subclass->button->icon->sprite);
                    this->draw(*subclass->button->label);
                }
        }     

        this->hud->updateSkillTree(position);
        this->hud->updateSkillTreeBranch(position);
        this->hud->updatePassiveTreeBranch(position);

        if (this->hud->layoutVisibility.tooltip)
        {
            if (this->hud->updateTooltip(position) && (this->hud->showTooltip) && (!this->hud->tooltip->getGlobalBounds().intersects(this->hud->sellConfirmationIcon->sprite->getGlobalBounds())))
            {
                this->draw(*this->hud->tooltip);
                this->draw(*this->hud->labelTooltip);
            }

            if (!this->hud->checkActiveMerchant())
            {
                if (this->hud->layoutVisibility.tooltipUnit && this->hud->updateUnitStatus(position) && !this->useFog && !this->hud->unitTip->getGlobalBounds().intersects(this->hud->tooltip->getGlobalBounds()))
                {
                    this->draw(*this->hud->unitTip);
                    this->draw(*this->hud->labelUnitTip);
                }
                else if (this->hud->gLabelInteract->active)
                    this->draw(*this->hud->labelUnitTip);
            }
            
            if (this->hud->updateItemStatus(position) && !this->useFog)
            {
                this->draw(*this->hud->itemTip);
                this->draw(*this->hud->labelItemTip);
            }
        }

        this->hud->sellConfirmationIcon->sprite->setPosition(this->hud->sellConfirmationPoint ? this->hud->sellConfirmationPoint->sprite->getPosition() : sf::Vector2f(-1.f, 1.f));
        if (this->hud->sellConfirmationPoint && this->hud->checkActiveMerchant())
            this->draw(*this->hud->sellConfirmationIcon);

        if (this->hud->unitTooltip)
            if (this->hud->unitTooltip->elite)
            {
                this->hud->updateUnitStatus(position);
                this->hud->bossBar->draw();
                this->draw(*this->hud->labelBoss);
            }

        if (this->hud->showFps)
            this->draw(*this->hud->labelFps);

        for (auto& sfx : this->specialEffects)
            if (sfx->hudCanvas)
            {
                if (sfx->model != nullptr)
                    this->draw(*sfx->model->sprite);
                if (sfx->shape != nullptr)
                    this->draw(*sfx->shape);
            }

        if (this->hud->labelMapCaption->getFillColor().a > 10)
        {
            this->draw(*this->hud->tooltipMapCaption);
            this->draw(*this->hud->labelMapCaption); 
        }

        if (this->worldMap->quest.active && !this->hud->storageEnabled)
        {
            this->draw(*this->hud->tooltipMapQuest);
            this->draw(*this->hud->labelMapQuest);
        }

        if (!this->hud->showSkillTreeInfo && this->hud->showSkillTree)
        {
            this->draw(*this->hud->tooltipSkillChooseInfo);
            this->draw(*this->hud->labelSkillChooseInfo);
            this->draw(*this->hud->skillTreeChooseIcon);
            this->hud->skillTreeChooseIcon->playAnimation("stand", 0.f, timer);
            this->updateLight(this->hud->skillTreeChooseIcon);
        }

        if (this->message.isTyping)
        {
            this->draw(*this->hud->messageTooltip);
            this->draw(*this->hud->labelMessage);
        }       
    }

}

bool Manager::getCanControl()
{
    return this->hud->owner && this->hud->owner->player ? this->hud->owner->player->canControl : true;
}

bool Manager::addDialogBox(std::string title, std::string description, std::string portrait, std::string animation)
{
    if (this->dialogBox == nullptr)
        this->dialogBox = new DialogMessageBox(title, description, this, portrait, animation);
    else
    {
        this->dialogBox->title = title;
        this->dialogBox->description = TextLib::stringToWideString(description);
        this->dialogBox->reload(portrait, animation);
        this->dialogBox->show();
    }

    return true;
}
bool Manager::updateDialogBox(float timer, sf::Vector2f position)
{
    if (!this->checkDialogBox())
        return false;

    this->dialogBox->update(timer, position, this->getMousePosition());

    this->draw(*this->dialogBox->frameDescription);
    this->draw(*this->dialogBox->frameTitle);
    this->draw(*this->dialogBox->labelDescription);
    this->draw(*this->dialogBox->labelTitle);
    
    if (this->dialogBox->options.size() <= 0)
        this->draw(*this->dialogBox->labelHotkey);

    for (auto& option : this->dialogBox->options)
    {
        this->draw(*option.frameOption);
        this->draw(*option.labelOption);
    }    

    if (this->dialogBox->icon)
        this->draw(*this->dialogBox->icon->sprite);

    this->draw(*this->dialogBox->button->sprite);

    return true;
}

bool Manager::dialogBoxKeyPress(int key)
{
    if (!this->checkDialogBox())
        return false;

    return this->dialogBox->optionCheckClick(key);
}

bool Manager::dialogBoxClick(sf::Vector2f position, bool forced)
{
    if (!this->checkDialogBox())
        return false;

    if (position == sf::Vector2f(0.f, 0.f) && forced)
    {
        int index = -1;
        for (auto& option : this->dialogBox->options)
        {
            index++;
            if (option.focused)
            {
                this->dialogBox->optionSelected = index;
                break;
            }
        }   

        return this->dialogBox->close(position, forced);
    }

    if (this->dialogBox->optionCheckClick(position))
        return true;

    return this->dialogBox->close(position, forced);
}

bool Manager::checkDialogBox()
{
    if (this->checkMessageBox())
        return false;
    if (this->dialogBox == nullptr)
        return false;
    if (!this->dialogBox->active)
        return false;

    return true;
}

bool Manager::deleteSave()
{
    save::deleteSave(this->savefile);
    this->savefile = "";

    return true;
}

bool Manager::crashLogCheck()
{
    if (SearchLib::fileExists("crashlog.json"))
    {
        json file = Json::loadFromFile("crashlog.json");

        int type = file.value("type", -1);
        std::string error = file.value("error", "?");
        this->addMessageBox(MessageBoxType::mbtWarning, this->language->getField("HUD", "CRASH-LOG-CAPTION"),
                                                        this->language->getField("HUD", "CRASH-LOG-TYPE") + " (" + boost::lexical_cast<std::string>(type) + ")\n" + error);

        file.clear();

        SearchLib::deleteFile("crashlog.json");
    }
    return true;
}

bool Manager::checkMessageBox()
{
    if (this->messageBox == nullptr)
        return false;
    if (!this->messageBox->active)
        return false;

    return true;
}

bool Manager::messageBoxClick(sf::Vector2f position, bool forced)
{
    if (!this->checkMessageBox())
        return false;

    return this->messageBox->close(position, forced);
}

bool Manager::updateMessageBox(float timer, sf::Vector2f position)
{
    if (!this->checkMessageBox())
        return false;
        
    this->messageBox->update(timer, position);
    this->draw(*this->messageBox->frameDescription);
    this->draw(*this->messageBox->frameTitle);
    this->draw(*this->messageBox->labelDescription);
    this->draw(*this->messageBox->labelTitle);
    this->draw(*this->messageBox->labelHotkey);
    this->draw(*this->messageBox->icon->sprite);
    this->draw(*this->messageBox->button->sprite);
    if (this->messageBox->slide)
        this->draw(*this->messageBox->slide->sprite);
        
    return true;
}

bool Manager::addMessageBox(MessageBoxType type, std::string title, std::string description, std::string icon, std::string slide)
{
    if (this->messageBox == nullptr)
        this->addMessageBox(new MessageBoxObject(type, title, description, this, slide));
    else
    {
        this->messageBox->type = type;
        this->messageBox->title = title;
        this->messageBox->description = description;
        this->messageBox->slideTexture = slide;
        this->messageBox->reload();   
        this->messageBox->show();
    }

    if (icon != "")
        this->messageBox->icon->load(icon, sf::Vector2f(0.f, 0.f), ModelDivision::mdHud);

    return true;
}

bool Manager::addMessageBox(MessageBoxObject* messageBox)
{
    if (this->messageBox != nullptr)
    {
        delete this->messageBox;
        this->messageBox = nullptr;
    }

    this->messageBox = messageBox;
    return true;
}

/***************************************************/
/******************* S O U N D *********************/
/***************************************************/

void Manager::playSound(std::string soundname, sf::Vector2f position)
{
    if (soundname != "")
    {
        bool enabled = true;
        if (position.x != -1.f && position.y != -1.f)
            enabled = sf::FloatRect(this->viewPosition.x, this->viewPosition.y, this->resolution.x, this->resolution.y).contains(position);
        
        if (enabled)
        {
            bool soundFound = false;

            sf::Sound* soundObject = nullptr;
            for (auto& sound : this->sounds)
                if (sound->getStatus() != sf::Sound::Playing)
                {
                    soundFound = true;
                    soundObject = sound;
                    const sf::SoundBuffer* buffer = sound->getBuffer();
                    if (buffer != nullptr)
                        delete buffer;
                }

            if (!soundFound)
            {
                soundObject = new sf::Sound;
                this->sounds.emplace_back(soundObject);
            }

            if (soundObject != nullptr)
            {
                sf::SoundBuffer* buffer = new sf::SoundBuffer;
                buffer->loadFromFile("resources/sounds/" + soundname + ".wav");
                soundObject->setBuffer(*buffer);
                soundObject->setVolume(this->volumeGeneral * this->globalSettings.volumeGeneral);
                soundObject->play();
            }
        }      
    }
}

/***************************************************/
/******************* O B J E C T *******************/
/***************************************************/

void Manager::addObject(Object &object)
{
    this->objects.push_back(&object);
    object.setId(this->entityCount);
    this->entityCount++;
}

void Manager::delObject(Object &object)
{
    this->objects.remove(&object);        
}

void Manager::delModel(Model *model)
{
    delete model;
}

bool Manager::playersOptionsClear()
{
    for (auto& player : this->players)
        player->control->joystickClear();
    return true;
}

bool Manager::checkMapVisited(std::string name)
{
    for (auto& mapIndex : this->mapsSave)
        if (mapIndex->name == name)
            return true;

    return false;
}

bool Manager::setCameraTimer(float time, sf::Vector2f position)
{
    if (time <= 0)
        return false;

    this->cameraMoveTimer = time;
    if (this->currentGameEvent == CurrentGameEvent::cgeMenu)
    {
        this->cameraSpeed = sf::Vector2f(position.x / this->cameraMoveTimer,
                                         position.y / this->cameraMoveTimer);

        this->cameraFinalPosition = position;
    }     
    else
    {
        this->cameraSpeed = sf::Vector2f(((position.x - (this->resolution.x / 2.f)) - this->viewPosition.x) / this->cameraMoveTimer,
                                         ((position.y - (this->resolution.y / 2.f)) - this->viewPosition.y) / this->cameraMoveTimer);

        this->cameraFinalPosition = sf::Vector2f((position.x - (this->resolution.x / 2.f)), (position.y - (this->resolution.y / 2.f)));
    }
        
    return true;
}

bool Manager::getGlobalVariable(std::string name, bool defaultValue)
{
    if (name != "")
        for (auto& globalVariable : this->globalVariables)
            if (globalVariable.name == name)
                return globalVariable.value;

    return defaultValue;
}

void Manager::unloadAllLists()
{
    this->log->append("Unloading ALL lists...");

    this->deletePathNodes();

    this->constantList.clear();

    if (this->messageBox != nullptr)
        delete this->messageBox;

    if (this->dialogBox != nullptr)
        delete this->dialogBox;

    for (auto &unit : this->units)
        this->delUnit(*unit);
    this->units.clear();

    for (auto& player : this->players)
        delete player->storage;
    
    for (auto &prop : this->props)
        this->delProp(*prop);
    this->props.clear();

    for (auto &environment :this->environments)
        this->delEnvironment(*environment);
    this->environments.clear();

    for (auto &environment : this->environmentsFront)
        this->delEnvironment(*environment);
    this->environmentsFront.clear();
    
    for (auto &terrainIndex : this->terrain)
        this->delTerrain(*terrainIndex);
    this->terrain.clear();
    
    for (auto& ability : this->abilities)
        this->delAbility(*ability);
        
    this->abilities.clear();

    for (auto& passive : this->passives)
        this->delPassive(*passive);
    this->passives.clear();
    
    for (auto &missile : this->missiles)
        this->delMissile(*missile);
    this->missiles.clear();
   
    for (auto &specialEffect : this->specialEffects)
        this->delSpecialEffect(*specialEffect);
    this->specialEffects.clear();
    
    this->specialEffectsBehind.clear();
    
    for (auto &floatingText : this->floatingTexts)
        this->delFloatingText(*floatingText);
    this->floatingTexts.clear();
    
    for (auto& sound : this->sounds)
    {
        const sf::SoundBuffer* buffer = sound->getBuffer();
        if (buffer != nullptr)
            delete buffer;
        delete sound;
    } 
    this->sounds.clear();
    
    for (auto &portal : this->portals)
        this->delPortal(*portal);
    this->portals.clear();
    
    while (this->mapsSave.size() > 0)
        this->delMapSave(*this->mapsSave.back());
    this->mapsSave.clear();
    
    for (auto &trigger : this->triggers)
        delete trigger;
    this->triggers.clear();
    
    for (auto &item : this->items)
        this->delItem(*item);
    this->items.clear();
    
    if (this->cursor != nullptr)
        delete this->cursor;

    for (auto &object : this->objects)
        delete object;
    this->objects.clear();

    this->datafileModelHud.clear();
    this->datafileModelGeneral.clear();
    this->saveDataGeneralList.clear();
    this->listenerList.clear();
    this->itemDropList.clear();
    this->itemDropListEnvironment.clear();
    this->itemDropListEnvironmentHit.clear();
    
    for (auto &texture : this->texturesList)
        delete texture;
    this->texturesList.clear();
    
    if (this->candleFog)
        delete this->candleFog;

    if (this->candleGlobalFog)
        delete this->candleGlobalFog;
}

/***************************************************/
/******************* T R I G G E R *****************/
/***************************************************/

void Manager::addTrigger(Trigger &trigger)
{
    this->triggers.push_back(&trigger);
    this->addObject(trigger);
}

void Manager::unloadTriggers()
{
    for (auto &trigger : this->triggers)
    {
        delObject(*trigger);
        delete trigger;
    }
    this->triggers.clear();
}

void Manager::updateTrigger(float timer, EventTriggered eventTriggered, int originId)
{
    bool disableCallEvent = this->triggerCallEvent;

    for (auto &trigger : this->triggers)
        if (eventTriggered == EventTriggered::etgNone || (eventTriggered != EventTriggered::etgNone && !trigger->isRunning))
            trigger->update(timer, eventTriggered, originId);

    if (disableCallEvent)
        this->triggerCallEvent = false;
}

/***************************************************/
/******************* U N I T ***********************/
/***************************************************/

int Manager::groupCount(int group)
{
    int total = 0;
    for (auto &unit : this->units)
        if (unit->group == group && unit->group > 0 && unit->alive)
            total++;
    return total;
}

void Manager::updateUnitBefore(float timer)
{
    for (auto &unit : this->units)
    {
        if ((unit->hiddenTimer == 0.f) &&
           ((unit->checkInvisibility() && unit->owner == 1) || (!unit->checkInvisibility())))
        {
            bool fogVisible = this->currentGameEvent == CurrentGameEvent::cgeCinematic || !this->getCanControl() || !this->globalSettings.fog || this->hud->owner == unit;
            if (this->currentGameEvent == CurrentGameEvent::cgeStage && this->hud->owner != unit && !fogVisible && this->hud->owner && this->hud->owner->alive && !this->hud->owner->deathTriggered)
                fogVisible = this->hud->owner->sight->targetSighted(unit, this->hud->owner->model->getPosition(PositionRegion::prSight), true);

            if (!fogVisible)
                continue;
            
            if (!(this->globalSettings.deathParticle && unit->deathTriggered))
            {
                if (unit->shadow)
                    this->draw(*unit->shadow);

                this->draw(*unit->model->sprite);

                if (unit->player->canControl)
                    for (auto& weaponIndex : unit->weapons)
                    {
                        if (weaponIndex.model && unit->abilities.size() > 0 && !unit->getAbilityByHotkey(0)->blocked)
                        {
                            this->draw(*weaponIndex.model);
                            weaponIndex.model->light.setRotation(weaponIndex.model->sprite->getRotation());
                            weaponIndex.model->light.setPosition(MathLib::getPoint(unit->model->getPosition(PositionRegion::prCenter), -weaponIndex.model->sprite->getRotation(), weaponIndex.model->data.lightDistance));
                            this->window->draw(weaponIndex.model->light);
                        }       
                    }

                this->updateLight(unit->model);
            }
            unit->model->drawParticles(timer);

            for (auto& weaponIndex : unit->weapons)
                if (weaponIndex.model)
                    weaponIndex.model->drawParticles(timer);

            if (!unit->hero)
            {
                if (this->globalSettings.showPolygonsSight)
                    this->window->draw(*unit->sight->polygon);
            }    
                
            if (unit->alive)
            {
                float overheadHeight = 30.f;
                bool barDraw = (!unit->hideHealthBar && !unit->npc && this->currentGameEvent == CurrentGameEvent::cgeStage &&
                               ((unit->elite && unit != this->hud->unitTooltip) || (!unit->elite)) &&
                               unit->etherealTimer <= 0.f &&
                               Stats::getAttribute(Stats::AttributeType::atHealth, unit->stats) < Stats::getAttribute(Stats::AttributeType::atHealthMax, unit->stats));
                if (barDraw && !unit->isSegment)
                    unit->healthBar->draw();

                if (unit->labelled && this->currentGameEvent == CurrentGameEvent::cgeStage && !barDraw && !unit->hero)
                {
                    if (!barDraw)
                        unit->label->setPosition(sf::Vector2f(unit->label->getPosition().x + unit->dialogPosition.x, unit->label->getPosition().y + unit->dialogPosition.y));

                    this->draw(*unit->label);
                    overheadHeight += unit->label->getGlobalBounds().height;
                }
                    
                if (this->currentGameEvent == CurrentGameEvent::cgeCinematic)
                    unit->model->playAnimation("", unit->movement->getAngle(), timer, false);

                if (unit->abilityChargeBarBackground && unit->abilityChargeBarPower && unit->chargingAbility)
                {
                    unit->abilityChargeBarBackground->setPosition(sf::Vector2f(unit->model->getPosition(PositionRegion::prDefault).x, 
                                                                               unit->model->getPosition(PositionRegion::prTop).y - overheadHeight));
                    unit->abilityChargeBarPower->setPosition(unit->abilityChargeBarBackground->getPosition());

                    this->draw(*unit->abilityChargeBarBackground);
                    this->draw(*unit->abilityChargeBarPower);
                }
            }
        } else if (unit->checkInvisibility())
            unit->model->drawParticles(timer);
        
        if (unit != this->hud->owner)
            unit->sight->update(this, unit->model->getPosition(PositionRegion::prSight), unit->getSightRadius(), timer);
            
    }  
}

bool Manager::verifyPathNodes(float timer)
{
    this->pathNodeUpdateInterval += timer;

    if (this->pathNodeUpdateInterval < 1.f)
        return false;
    
    this->pathNodeUpdateInterval = 0.f;
    this->updatePathNodes();
    
    return true;
}

bool Manager::updatePathNodes()
{
    for (auto& node : this->pathNodes)
        node->available = this->worldMap->checkAreaWalkable(node->area, false, true);

    return true;
}

bool Manager::deletePathNodes()
{
    this->pathNodes.clear();
    return true;
}

bool Manager::generatePathNodes()
{
    this->deletePathNodes();

    sf::Vector2i matrixLimit = sf::Vector2i(div(static_cast<int>(this->worldMap->regionPointHighest.x - this->worldMap->regionPointLowerest.x), static_cast<int>(this->pathNodeDimension.x)).quot,
                                            div(static_cast<int>(this->worldMap->regionPointHighest.y - this->worldMap->regionPointLowerest.y), static_cast<int>(this->pathNodeDimension.y)).quot);
    for (int i = 0; i < matrixLimit.x; i++)
        for (int j = 0; j < matrixLimit.y; j++)
        {
            std::shared_ptr<PathNode> node(new PathNode);
            node->distanceStart = INFINITY;
            node->distanceEnd = INFINITY;
            node->neighbours.clear();
            node->parent = nullptr;
            node->axis = sf::Vector2i(i, j);
            node->area = sf::FloatRect(this->worldMap->regionPointLowerest.x + i * this->pathNodeDimension.x, 
                                       this->worldMap->regionPointLowerest.y + j * this->pathNodeDimension.y, 
                                       this->pathNodeDimension.x, 
                                       this->pathNodeDimension.y);

            node->available = this->worldMap->checkAreaWalkable(node->area, false, true);

            if (node->available)
                this->pathNodes.emplace_back(node);
        }

    return true;
}

sf::Vector2f Manager::findNearestSafePosition(Unit *unit)
{
    sf::Vector2f nearestPosition(unit->model->getPosition(PositionRegion::prDefault));
    float nearestDistance = 0.f;

    for (auto& node : this->pathNodes)
    {
        sf::Vector2f position(sf::Vector2f(node->area.left + (node->area.width / 2.f), node->area.top + (node->area.height / 2.f)));

        if (!this->worldMap->checkAreaWalkable(sf::FloatRect(position.x, position.y, unit->model->sprite->getGlobalBounds().width, unit->model->sprite->getGlobalBounds().height)) ||
            unit->model->sprite->getGlobalBounds().intersects(node->area))
            continue;
               
        float terrainDistance = unit->movement->getDistance(position, unit->model->getPosition(PositionRegion::prDefault));

        if (nearestDistance > terrainDistance || nearestDistance == 0.f)
        {
            nearestDistance = terrainDistance;
            nearestPosition = position;
        }
    }

    unit->movement->stuckTime = 0.f;
    return nearestPosition;
}

void Manager::blockEmptyTerrain(Unit *unit)
{
    bool allowed = false;

    for (auto &terrainTileset : this->terrain)
        if (!allowed &&
            terrainTileset->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds()) &&
            terrainTileset->allowTeleport)
            allowed = true;

    if (!allowed)
        unit->model->sprite->setPosition(findNearestSafePosition(unit));
}

void Manager::updateUnitAfter(float timer)
{
    std::list<Unit*> unitList;
    unitList.clear();

    if (this->hud)
        this->hud->showTooltip = true;
        
    for (auto &unit : this->units)
    {
        if (unit->removable)
        {
            this->log->append( "Unloading unit... ", unit->getId());
            unitList.emplace_back(unit);    
        }
        else
        {
            if (!unit->ethereal)
            {
                unit->movement->checkCollision(timer);

                if (unit->model->dimensions.left >= this->worldMap->globalSize.x ||
                    unit->model->dimensions.top >= this->worldMap->globalSize.y)
                {
                    unit->movement->knockbackGlobal(unit->model->sprite, this->worldMap->globalSize);
                    unit->movement->setMoving(false);
                }

                this->blockEmptyTerrain(unit);
            }
            unit->update(timer);
            unit->model->updateParticles(timer);
            for (auto& weaponIndex : unit->weapons)
                if (weaponIndex.model)
                    weaponIndex.model->updateParticles(timer);

            for (auto &portal : this->portals)
                if (unit->alive && portal->enabled && portal->active &&
                    portal->regionFloat.intersects(unit->collisionBounds))
                {
                    switch (portal->type)
                    {
                        case PortalType::ptLevel:
                        {
                            if (unit->hero)
                            {
                                this->moveStage = true;
                                this->stageName = portal->mapName;
                                this->spawnerIndex = portal->targetIndex;
                            }

                            break;
                        }

                        case PortalType::ptSlider:
                        {
                            if (unit->hero)
                            {
                                if (unit->slideCooldown <= 0.f)
                                {
                                    if (unit->sliding <= 0.f)
                                        unit->clearAITargets();

                                    unit->sliding = 0.3f;
                                    unit->movement->setMoving(false);
                                    unit->stunned = true;
                                    unit->model->sprite->move(portal->speed);

                                    if (portal->speed.x != 0.f)
                                        unit->model->sprite->setPosition(sf::Vector2f(unit->model->sprite->getPosition().x, portal->regionFloat.top - portal->regionFloat.height * 0.5f));
                                    else if (portal->speed.y != 0.f)
                                        unit->model->sprite->setPosition(sf::Vector2f(portal->regionFloat.left, unit->model->sprite->getPosition().y));

                                    portal->cooldownParticles += timer;
                                    if (portal->cooldownParticlesMax <= portal->cooldownParticles)
                                    {
                                        portal->cooldownParticles = 0.f;
                                        unit->model->generateParticles(PositionRegion::prCenter, false, sf::Color(200, 200, 200, 100), 8, 2.0f, 20.f);
                                    }

                                    if (!unit->sfxSlider && unit->manager->worldMap->sliderSfx != "")
                                    {
                                        SpecialEffect* specialEffect = new SpecialEffect(unit->manager, true);
                                        specialEffect->load(unit->manager->worldMap->sliderSfx, unit->model->getPosition(PositionRegion::prCenter));
                                        specialEffect->setTarget(unit);
                                        specialEffect->propertyType = SpecialEffectProperty::sepSlider;
                                        specialEffect->timeLimitMax = 0.25f;
                                        specialEffect->model->sprite->setOrigin(sf::Vector2f(0.f, -specialEffect->model->sprite->getGlobalBounds().height * 0.5f));
                                        unit->sfxSlider = specialEffect;
                                        unit->manager->addSpecialEffect(*specialEffect);
                                    }
                                }
                                else
                                    unit->slideCooldown = this->slideCooldown;
                            }

                            break;
                        }
                        case PortalType::ptRail:
                        {
                            if (unit->movement->getMoving() && (unit->hero || this->hud->owner->sight->targetSighted(unit, this->hud->owner->model->getPosition(PositionRegion::prSight), true)))
                            {
                                portal->updateUnitData(unit);

                                portal->cooldownParticles += timer;
                                if (portal->cooldownParticlesMax <= portal->cooldownParticles)
                                {
                                    portal->cooldownParticles = 0.f;
                                    unit->model->generateParticles(PositionRegion::prCenter, false, sf::Color(200, 200, 200, 100), 8, 2.0f, 20.f);
                                }

                                if (!unit->sfxSlider && unit->manager->worldMap->sliderSfx != "")
                                {
                                    SpecialEffect* specialEffect = new SpecialEffect(unit->manager, true);
                                    specialEffect->load(unit->manager->worldMap->sliderSfx, unit->model->getPosition(PositionRegion::prCenter));
                                    specialEffect->setTarget(unit);
                                    specialEffect->propertyType = SpecialEffectProperty::sepSlider;
                                    specialEffect->timeLimitMax = 0.25f;
                                    specialEffect->model->sprite->setOrigin(sf::Vector2f(0.f, -specialEffect->model->sprite->getGlobalBounds().height * 0.5f));
                                    unit->sfxSlider = specialEffect;
                                    unit->manager->addSpecialEffect(*specialEffect);
                                }   
                            }

                            break;
                        }
                        case PortalType::ptCrusher:
                        {
                            if (!unit->terrainImmune)
                                {
                                    float damageValueNow = portal->damageValue;

                                    if (unit->player->type == playerType::ptCpu)
                                    {
                                        damageValueNow *= 0.2f;

                                        if (!unit->intelligence->triggered && portal->cooldownParticles == 0.f)
                                        {
                                            float kiteAngle = unit->movement->calculateAngle(sf::Vector2f(portal->regionFloat.left + portal->regionFloat.width / 2.f, portal->regionFloat.top + portal->regionFloat.height / 2.f),
                                                                                             unit->model->getPosition(PositionRegion::prDefault));
                                            unit->movePoint(MathLib::getPoint(unit->model->getPosition(PositionRegion::prDefault), kiteAngle, 64.f));
                                        }
                                        
                                    }

                                    Damage::dealDamage(this, *unit, *unit, Damage::DamageType::dtPure, 0.f, damageValueNow * timer, 1.f, unit->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter), unit->getId(), 0.f, true);
                                    
                                    portal->cooldownParticles += timer;
                                    
                                    if (portal->cooldownParticlesMax <= portal->cooldownParticles)
                                    {
                                        portal->cooldownParticles = 0.f;
                                        unit->model->generateParticles(PositionRegion::prCenter, false, sf::Color(255, 0, 0, 150), 6, 1.5f, 30.f);
                                    }  
                                }

                            break;
                        }

                        case PortalType::ptWaygate:
                        {
                            float distance = 0.f;
                            sf::FloatRect farestPortal(0.f, 0.f, 0.f, 0.f);

                            {
                                for (auto& subPortal : unit->manager->portals)
                                    if (subPortal->type == PortalType::ptSpawner || subPortal->type == PortalType::ptWaygatePoint)
                                    {
                                        float distanceSubPortal = MathLib::getDistance(sf::Vector2f(portal->regionFloat.left, portal->regionFloat.top), sf::Vector2f(subPortal->regionFloat.left, subPortal->regionFloat.top));
                                        farestPortal = distance < distanceSubPortal ? subPortal->regionFloat : farestPortal;
                                        distance = distance < distanceSubPortal ? distanceSubPortal : distance;
                                    }

                                if (distance > 0.f)
                                {
                                    unit->model->sprite->setPosition(sf::Vector2f(farestPortal.left + farestPortal.width / 2.f - unit->model->sprite->getGlobalBounds().width / 2.f,
                                        farestPortal.top + farestPortal.height / 2.f - unit->model->sprite->getGlobalBounds().height / 2.f));
                                    unit->movement->setMoving(false);

                                    unit->model->generateParticles(PositionRegion::prCenter, false, sf::Color(200, 200, 200, 100), 20, 2.0f, 20.f);
                                }
                            }

                            break;
                        }

                        case PortalType::ptExit:
                        {
                            if (unit->hero)
                            {
                                if (this->worldMap->quest.active && !this->worldMap->quest.completed)
                                {
                                    this->cooldownQuestWarning -= timer;
                                    if (this->cooldownQuestWarning <= 0.f)
                                    {
                                        this->cooldownQuestWarning = 5.f;
                                        FloatingText* floatingText = new FloatingText(constant::getField(this->constantList, "QUEST-REQUIRED", "HUD"),
                                            this->hud->owner->model->getPosition(PositionRegion::prCenter),
                                            FloatingTextType::fttDialog,
                                            this->hud->owner->owner,
                                            0.f,
                                            this);

                                        this->addFloatingText(*floatingText);
                                    }

                                }
                                else if (this->worldMap->specialExit != "")
                                {
                                    this->moveStage = true;
                                    this->stageName = this->worldMap->specialExit;
                                    this->worldMap->specialExit = "";
                                    this->spawnerIndex = 0;
                                }

                                else if (this->worldMap->exit != "")
                                {
                                    this->moveStage = true;
                                    this->stageName = this->worldMap->exit;
                                    this->worldMap->exit = "";
                                    this->spawnerIndex = 0;
                                }
                            }
                            break;
                        }

                        case PortalType::ptTeleporter:
                        {
                            for (auto& subPortal : this->portals)
                                if (subPortal->type == PortalType::ptRegion && subPortal->index == portal->targetIndex && subPortal->enabled && subPortal->active)
                                {
                                    unit->model->sprite->setPosition(sf::Vector2f(subPortal->region.left + subPortal->region.width / 2.f - unit->model->sprite->getGlobalBounds().width / 2.f,
                                        subPortal->region.top + subPortal->region.height / 2.f - unit->model->sprite->getGlobalBounds().height / 2.f));
                                    unit->movement->setMoving(false);
                                    break;
                                }

                            break;
                        }
                    }

                }
                  
            if (unit->hero)
            {
                for (auto& itemIndex : this->items)
                    if (!itemIndex->picked &&
                        itemIndex->model->sprite->getGlobalBounds().contains(unit->model->getPosition(PositionRegion::prCenter).x,
                                                                             unit->model->getPosition(PositionRegion::prCenter).y))
                                                                             itemIndex->pick(unit->inventory);

                if (this->hud->owner == unit && this->teleportMerchant && this->merchants.size() > 0 && !this->moveStage)
                {
                    this->hud->owner->model->sprite->setPosition(this->merchants.front()->model->getPosition(PositionRegion::prBottom));
                    this->teleportMerchant = false;
                }
            }

            if (unit->npc)
            {
                for (auto &ability : unit->abilities)
                    if (ability->getName() == "wanderer")
                        unit->onKeyPress(unit->model->getPosition(PositionRegion::prDefault), ability->hotkey);
            }

            if (this->hud && this->hud->showTooltip)
            {
                if (unit->model->sprite->getGlobalBounds().intersects(this->hud->hudDimension) && this->hud->showTooltip)
                    this->hud->showTooltip = false;
            }
        }
    }

    for (auto &unit : unitList)
        this->delUnit(*unit);

    unitList.clear();   
}

void Manager::addUnit(Unit &unit)
{
    if (unit.hero || unit.prioritySpawn)
        this->units.push_back(&unit);
    else
    {
        bool added = false;
        for (std::list<Unit*>::iterator iterator = this->units.begin(); iterator != this->units.end(); ++iterator)
            if ((*iterator)->hero || (*iterator)->prioritySpawn)
            {
                added = true;
                this->units.insert(iterator, &unit);
                break;
            }

        if (!added)
            this->units.push_back(&unit);
    }    
    
    addObject(unit);
}

void Manager::delUnit(Unit &unit)
{
    bool gameOver = (unit.hero && !this->stageLoading && this->currentGameEvent == CurrentGameEvent::cgeStage);

    unit.alive = false;
    unit.removable = true;
    unit.kill();

    this->units.remove(&unit);

    delObject(unit);

    delete& unit;

    if (gameOver)
        this->gameOver();
}

/***************************************************/
/***************** I T E M S ***********************/
/***************************************************/

void Manager::addItem(Item &item)
{
    this->items.push_back(&item);
    this->addObject(item);
}

void Manager::delItem(Item &item)
{
    this->items.remove(&item);
    delObject(item);
    delete& item;
}

void Manager::updateItem(float timer)
{
    std::list<Item*> itemMemory;
    itemMemory.clear();
    for (auto &itemIndex : this->items)
    {
        itemIndex->update(timer);

        bool sighted = true;
        if (this->globalSettings.fog)
            if (this->hud->owner)
                sighted = (this->hud->owner->sight->entitySighted(itemIndex->model->sprite->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight)));

            if (sighted && !itemIndex->picked)
            {
                if (itemIndex->modelBackground)
                    this->draw(*itemIndex->modelBackground->sprite);
                this->draw(*itemIndex->model->sprite);
                this->updateLight(itemIndex->model);
            }

        if (itemIndex->dropped && itemIndex->oldOwner)
            itemIndex->dropped = (itemIndex->oldOwner->model->sprite->getGlobalBounds().intersects(itemIndex->model->sprite->getGlobalBounds()));

        if (!itemIndex->enabled)
            itemMemory.emplace_back(itemIndex);
    }

    for (auto& itemIndex : itemMemory)
        this->delItem(*itemIndex);

    itemMemory.clear();
}

/***************************************************/
/***************** T E R R A I N *******************/
/***************************************************/

void Manager::updateTerrain(float timer)
{
    if (!this->deletingTerrain)
        for (auto &terrainTile : this->terrain)
        {
            terrainTile->update(timer);
            this->draw(*terrainTile->model->sprite);
        }
    else
        this->log->append( "Failed update terrain - Loading");
}

void Manager::addTerrain(Terrain &terrainTile, int priority, int autoPriority)
{
    terrainTile.model->priority = priority;
    terrainTile.autoPriority = autoPriority;
    terrainTile.id = this->entityCount;

    this->entityCount++;

    if (priority > 0)
    {
        for (auto& terrainIndex : this->terrain)
            if (terrainIndex->model->priority < priority)
            {
                std::list<Terrain*>::iterator iterator = std::find(this->terrain.begin(), this->terrain.end(), terrainIndex);
                this->terrain.emplace(iterator, &terrainTile);

                return;
            }
    }
    
    for (auto& terrainIndex : this->terrain)
        if (terrainIndex->autoPriority > autoPriority || autoPriority == 0)
        {
            std::list<Terrain*>::iterator iterator = std::find(this->terrain.begin(), this->terrain.end(), terrainIndex);
            this->terrain.emplace(iterator, &terrainTile);

            return;
        }

    this->terrain.push_back(&terrainTile); 
}

void Manager::delTerrain(Terrain &terrainIndex)
{
    this->deletingTerrain = true;

    for (auto &terrainSubIndex : this->terrain )
    {
        if (terrainSubIndex->id == terrainIndex.id)
        {
            this->terrain.remove(terrainSubIndex);
            delete &terrainIndex;
            break;
        }
    }

    this->deletingTerrain = false;
}

/***************************************************/
/************* E N V I R O N M E N T ***************/
/***************************************************/

void Manager::updateEnvironment(float timer)
{
    std::list<Environment*> environmentsDead;
    environmentsDead.clear();

    for (auto &environment : this->environments)
    {
        environment->update(timer);
        if (environment->shadow)
            this->draw(*environment->shadow);
        this->draw(*environment->model->sprite);
        environment->model->updateParticles(timer);
        environment->model->drawParticles(timer);

        this->updateLight(environment->model);

        if (environment->sign)
            this->draw(*environment->sign);

        if (!environment->alive && this->globalSettings.deathParticle)
            environmentsDead.emplace_back(environment);
    }

    for (auto& environment : environmentsDead)
        this->delEnvironment(*environment);

    environmentsDead.clear();
}

void Manager::updateEnvironmentFront(float timer)
{
    std::list<Environment*> environmentsDead;
    environmentsDead.clear();

    for (auto &environment : this->environmentsFront)
    {
        environment->model->colorChangeTrigger(sf::Color(environment->model->sprite->getColor().r, 
                                                       environment->model->sprite->getColor().g, 
                                                       environment->model->sprite->getColor().b, 
                                                       255));
        for (auto &unit : this->units)
            if (environment->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds()))
                if (Collision::PixelPerfectTestModel(*unit->model, *environment->model))
                {
                    environment->model->colorChangeTrigger(sf::Color(environment->model->sprite->getColor().r, 
                                                                     environment->model->sprite->getColor().g, 
                                                                     environment->model->sprite->getColor().b, 
                                                                     150));
                    break;
                }
            
        environment->update(timer);
        if (environment->shadow)
            this->draw(*environment->shadow);
        this->draw(*environment->model->sprite);
        environment->model->updateParticles(timer);
        environment->model->drawParticles(timer);

        this->updateLight(environment->model);   
        if (environment->sign)
            this->draw(*environment->sign);

        if (!environment->alive && this->globalSettings.deathParticle)
            environmentsDead.emplace_back(environment);
    }

    for (auto& environment : environmentsDead)
        this->delEnvironment(*environment);

    environmentsDead.clear();
}

void Manager::addEnvironment(Environment &environment, bool frontside, int priority, bool frontList)
{
    environment.model->priority = priority;

    if (frontside)
    {
        if (priority > 0 && !frontList)
            for (auto& environmentIndex : this->environmentsFront)
                if (environmentIndex->model->priority < priority)
                {
                    std::list<Environment*>::iterator iterator = std::find(this->environmentsFront.begin(), this->environmentsFront.end(), environmentIndex);
                    this->environmentsFront.emplace(iterator, &environment);
                    this->addObject(environment);

                    return;
                }

        if (frontList)
            this->environmentsFront.emplace_front(&environment);
        else
            this->environmentsFront.push_back(&environment);
    }
    else
    {
        if (priority > 0 && !frontList)
            for (auto& environmentIndex : this->environments)
                if (environmentIndex->model->priority < priority)
                {
                    std::list<Environment*>::iterator iterator = std::find(this->environments.begin(), this->environments.end(), environmentIndex);
                    this->environments.emplace(iterator, &environment);
                    this->addObject(environment);

                    return;
                }
        if (frontList)
            this->environments.emplace_front(&environment);
        else
            this->environments.push_back(&environment);
    }
    
    this->addObject(environment);
}

void Manager::delEnvironment(Environment &environment)
{
    int objectType = 0;
    for (auto& environmentIndex : this->environments)
        if (objectType == 0 && environmentIndex->getId() == environment.getId())
            objectType = 1;

    if (objectType == 0)
        for (auto& environmentIndex : this->environmentsFront)
            if (objectType == 0 && environmentIndex->getId() == environment.getId())
                objectType = 2;
    
    if (objectType == 0)
        return;

    switch (objectType)
    {
        case (1):
        {
            this->environments.remove(&environment);
            delObject(environment);
            break;
        }
        case (2):
        {
            this->environmentsFront.remove(&environment);
            delObject(environment);
            break;
        }
    }

    delete& environment;
}

bool Manager::environmentsDestroy(Model* model)
{
    std::vector<Environment*> environmentsList;
    environmentsList.clear();
    environmentsList.insert(environmentsList.end(), this->environments.begin(), this->environments.end());
    environmentsList.insert(environmentsList.end(), this->environmentsFront.begin(), this->environmentsFront.end());

    for (auto& environment : environmentsList)
        if (environment->alive && Collision::PixelPerfectTestModel(*environment->model, *model))
            if (environment->destroyable)
                environment->alive = false;
            else if (environment->model->data.hitCooldown > 0.f && environment->hitCooldown <= 0.f)
                {
                    environment->hitParticlesGenerated = false;
                    environment->hitCooldown = environment->model->data.hitCooldown;
                    environment->hitVibrationDuration = environment->model->data.hitVibrationDuration;
                }

    environmentsList.clear();
    return true;
}

bool Manager::environmentsDestroy(sf::FloatRect region)
{
    std::vector<Environment*> environmentsList;
    environmentsList.clear();
    environmentsList.insert(environmentsList.end(), this->environments.begin(), this->environments.end());
    environmentsList.insert(environmentsList.end(), this->environmentsFront.begin(), this->environmentsFront.end());

    for (auto& environment : environmentsList)
        if (environment->alive && environment->model->sprite->getGlobalBounds().intersects(region))
        {
            if (environment->destroyable)
                environment->alive = false;
            else if (environment->model->data.hitCooldown > 0.f && environment->hitCooldown <= 0.f)
            {
                environment->hitParticlesGenerated = false;
                environment->hitCooldown = environment->model->data.hitCooldown;
                environment->hitVibrationDuration = environment->model->data.hitVibrationDuration;
            }
        }

    environmentsList.clear();
    return true;
}

/***************************************************/
/******************* P R O P ***********************/
/***************************************************/

void Manager::updateProp(float timer)
{
    std::vector<Prop*> propList;
    propList.clear();

    for (auto& prop : this->props)
    {
        prop->update(timer);
        this->draw(*prop->model->sprite);
        if (!prop->active)
            propList.emplace_back(prop);
    }

    for (auto& prop : propList)
        this->delProp(*prop);
    propList.clear();

    if (this->globalSettings.showMapEdges)
    {
        int color = 0;
        for (auto& edge : this->worldMap->edges)
        {
            sf::Vertex line[] =
            {
                sf::Vertex(edge.positionBegin),
                sf::Vertex(edge.positionEnd)
            };

            switch (color)
            {
                case 0: 
                {
                    line->color = sf::Color::Red;
                    break;
                }
                case 1:
                {
                    line->color = sf::Color::Blue;
                    break;
                }
                case 2:
                {
                    line->color = sf::Color::Green;
                    break;
                }
                case 3:
                {
                    line->color = sf::Color::Yellow;
                    break;
                }
                case 4:
                {
                    line->color = sf::Color::Cyan;
                    break;
                }
                case 5:
                {
                    line->color = sf::Color::Magenta;
                    break;
                }
            }

            color++;

            if (color >= 5)
                color = 0;
            
            this->window->draw(line, 2, sf::Lines);
        }
    }
        
}

void Manager::addProp(Prop &prop, int priority)
{
    prop.model->priority = priority;
    prop.generateMapEdges();
    if (priority > 0)
        for (auto& propIndex : this->props)
            if (propIndex->model->priority < priority)
            {
                std::list<Prop*>::iterator iterator = std::find(this->props.begin(), this->props.end(), propIndex);
                this->props.emplace(iterator, &prop);

                return;
            }

    this->props.push_back(&prop);
    addObject(prop);
}

void Manager::delProp(Prop &prop)
{
    for (auto &propIndex : this->props )
    {
        if(propIndex->getId() == prop.getId())
        {
            this->props.remove(propIndex);
            this->deletePropChunk(propIndex);
            this->delObject(prop);

            delete &prop;
            break;
        }
    }
}

/***************************************************/
/******************** M A P ************************/
/***************************************************/

void Manager::updateMapSave(float timer)
{
    /*for (auto &mapSave : this->mapsSave)
    {
        mapSave->time += timer;
        if (mapSave->time >= 180.f)
            this->delMapSave(*mapSave);
    }*/
}

void Manager::addMapSave(MapSave &mapSave)
{
    this->mapsSave.push_back(&mapSave);
}

void Manager::delMapSave(MapSave &mapSave)
{
    mapSave.enabled = false;
    this->mapsSave.remove(&mapSave);

    delete &mapSave;
}

/***************************************************/
/***************** P O R T A L *********************/
/***************************************************/

void Manager::updatePortal(float timer)
{
    for (auto &portal : this->portals )
    {
        portal->enabled = (this->groupCount(portal->group) == 0);
        portal->update(this, timer);
    }
}

void Manager::addPortal(Portal &portal)
{ 
    this->portals.push_back(&portal);
    this->addObject(portal);
}

void Manager::delPortal(Portal &portal)
{
    for (auto &portalIndex : this->portals )
    {
        if (portalIndex->getId() == portal.getId())
        {
            this->log->append("Deleting Portal...", portal.getId());
            this->portals.remove(portalIndex);
            delObject(portal);

            delete &portal;
            break;
        }
    }
}
 
void Manager::prepareTransition()
{
    MapSave *mapSave = new MapSave;
    mapSave->name = this->worldMap->mapname;
    mapSave->time = 0.f;
    mapSave->timeMax = 0.f;

    for (auto &item : this->items)
        if (!item->picked)
        {
            MapItem *mapItem = new MapItem;
            mapItem->name = item->filename;
            mapItem->position = item->model->getPosition(PositionRegion::prDefault);
            mapItem->stack = item->stack;
            if (item->useAbility)
                mapItem->cooldown = item->ability->cooldownTime;
            mapSave->items.emplace_back(mapItem);
        }

    for (auto& merchant : this->merchants)
    {
        MapMerchant* mapMerchant = new MapMerchant;
        mapMerchant->name = merchant->filename;
        mapMerchant->position = merchant->model->getPosition(PositionRegion::prDefault);
        mapMerchant->gold = merchant->gold;
        mapMerchant->itemsBrought = merchant->itemsBrought;
        
        for (auto& item : merchant->stockList)
            if (typeid(*item) == typeid(Item))
            {
                Item* objectItem = (Item*)item;
                std::string itemFilename = objectItem->filename;
                mapMerchant->stock.emplace_back(itemFilename);
            }         

        mapSave->merchants.emplace_back(mapMerchant);
    }

    for (auto &unit : this->units)
        if (unit->index > 0 && unit->alive && !unit->general)
        {
            StatsTransition *stats = new StatsTransition;
            stats->stats->energy = unit->stats->energy;
            stats->stats->health = unit->stats->health;
            stats->stats->experience = unit->stats->experience;
            stats->stats->level = unit->stats->level;
            stats->index = unit->index;
            stats->cooldown.clear();
            stats->itemsData.clear();

            for (auto &ability : unit->abilities)
            {
                AbilityCooldown abilityCooldown;
                abilityCooldown.hotkey = ability->hotkey;

                if (ability->stageAbility && ability->stage > 0)
                    abilityCooldown.cooldownTime = 0.f;
                else
                    abilityCooldown.cooldownTime = ability->cooldownTime;

                stats->cooldown.emplace_back(abilityCooldown);
            }

            for (auto &item : unit->inventory->items)
            {
                stats->itemsData.push_back(item->filename);

                if (item->useAbility && item->ability != nullptr)
                {
                    AbilityCooldown abilityCooldown;
                    abilityCooldown.hotkey = item->ability->hotkey;

                    if (item->ability->stageAbility && item->ability->stage > 0)
                        abilityCooldown.cooldownTime = 0.f;
                    else
                        abilityCooldown.cooldownTime = item->ability->cooldownTime;

                    stats->cooldown.emplace_back(abilityCooldown);
                }
            }

            Stats::resetBonus(stats->stats);

            this->transitionStats.emplace_back(stats);
        }
        else if (unit->alive && unit->general)
        {
            MapUnit *mapUnit = new MapUnit;
            mapUnit->name = unit->originFile;
            mapUnit->position = unit->intelligence->originalPosition;
            mapUnit->owner = unit->owner;
            mapUnit->health = unit->stats->health;
            mapUnit->itemDrops = unit->itemDrops;
            mapSave->units.emplace_back(mapUnit);
        }

    for (auto& trigger : this->triggers)
        mapSave->activatedTriggers.push_back(trigger->enabled);

    mapSave->enabled = true;
    this->mapsSave.emplace_back(mapSave);

    save::saveGame(this);

    for (auto &unit : this->units)
        if (unit->index > 0 && unit->alive && !unit->general)
            for (auto &item : unit->inventory->items)
            {
                item->drop();
                this->delItem(*item);
            }
}

void Manager::applyTransition()
{
    for (auto &unit : this->units)
        if (unit->index > 0 && unit->alive)
        {
            if (unit->hero)
            {
                this->hud->owner = unit;
                this->hud->checkSkillTree();
            }   

            for (auto &stats : this->transitionStats)
                if (stats->index == unit->index && !unit->hero)
                {
                    unit->stats->energy = stats->stats->energy;
                    unit->stats->health = stats->stats->health;
                    unit->stats->experience = stats->stats->experience;
                    unit->stats->level = stats->stats->level;

                    for (auto itemData : stats->itemsData)
                    {
                        Item *item = new Item(itemData,
                                              unit->model->getPosition(PositionRegion::prDefault),
                                              this);

                        this->addItem(*item);

                        item->pick(unit->inventory);
                    }

                    for (auto cooldown : stats->cooldown)
                    {
                        for (auto &ability : unit->abilities)
                            if (cooldown.hotkey == ability->hotkey)
                                ability->cooldownTime = cooldown.cooldownTime;

                        for (auto &item : unit->inventory->items)
                            if (item->useAbility && item->ability != nullptr)
                                if (cooldown.hotkey == item->ability->hotkey)
                                    item->ability->cooldownTime = cooldown.cooldownTime;
                    }
                }
        }

    for (auto &stats : this->transitionStats)
    {
        delete stats;
    }

    this->log->append( "Clearing transitionStats...");
    this->transitionStats.clear();

    if (this->useMapSave)
    {
        bool mapSaveFound = false;

        MapSave *usedMapSave = nullptr;

        for (auto &mapSave : this->mapsSave)
            if (!mapSaveFound && mapSave->name == this->worldMap->mapname && mapSave->enabled)
            {
                mapSave->enabled = false;
                usedMapSave = mapSave;
                mapSaveFound = true;
                for (auto &mapUnit : mapSave->units)
                {
                    Unit *unit = new Unit(mapUnit->name,
                                          mapUnit->position,
                                          mapUnit->owner,
                                          this);
                    unit->stats->health = mapUnit->health;
                    unit->itemDrops = mapUnit->itemDrops;
                    unit->general = true;

                    this->addUnit(*unit);
                }

                for (auto &mapItem : mapSave->items)
                {
                    Item *item = new Item(mapItem->name,
                                          mapItem->position,
                                          this);
                    item->stack = mapItem->stack;
                    item->naturalSpawn = true;
                    this->addItem(*item);
                }

                for (auto& mapMerchant : mapSave->merchants)
                {
                    Merchant* merchant = new Merchant(mapMerchant->name, mapMerchant->position, this, mapMerchant->stock);
                    merchant->gold = mapMerchant->gold;
                    merchant->itemsBrought = mapMerchant->itemsBrought;
                    this->addMerchant(*merchant);
                }

                int triggerEnabledIndex = 0;
                for (auto& triggerEnabled : mapSave->activatedTriggers)
                {
                    int triggerIndex = 0;

                    for (auto& trigger : this->triggers)
                    {
                        if (triggerIndex == triggerEnabledIndex)
                        {
                            trigger->enabled = triggerEnabled;
                            break;
                        }

                        triggerIndex++;
                    }

                    triggerEnabledIndex++;       
                }
            }

        this->log->append( "Destroying mapsave...");
        if (mapSaveFound)
            this->delMapSave(*usedMapSave);
    }

    this->log->append( "Transition ended.");
}

/***************************************************/
/********** S P E C I A L  E F F E C T *************/
/***************************************************/

void Manager::updateLight(Model* model, PositionRegion positionRegion)
{
    if (model->light.getRange() <= 0.f || model->fadeInActive < 255.f || !model)
        return;

    model->light.setRotation(model->sprite->getRotation());
    model->light.setPosition(model->getPosition(positionRegion));
    this->window->draw(model->light);
}

void Manager::updateShadows(float timer)
{
    for (auto& model : this->shadows)
    {
        model->playAnimation("stand", 0.f, timer);
        this->window->draw(*model->sprite);
    }
}

void Manager::updateParticles(float timer)
{
    for (auto& model : this->particles)
    {
        model->playAnimation("stand", 0.f, timer);
        this->window->draw(*model->sprite);
    }
}

void Manager::updateSpecialEffectBehind(float timer)
{
    std::list<SpecialEffect*> listSpecialEffect;
    listSpecialEffect.clear();

    for (auto &specialEffect : this->specialEffectsBehind)
    {
        specialEffect->update(timer);
        if (specialEffect->active)
        {
            if ((!specialEffect->useTarget || (specialEffect->useTarget && specialEffect->target->hiddenTimer <= 0.f &&
                (specialEffect->target->invisibilityTimer <= 0.f ||
                    (specialEffect->target->invisibilityTimer > 0.f && specialEffect->target->player->type == playerType::ptHuman)))))
            {
                bool fogVisible = !this->globalSettings.fog;
                if (!fogVisible && specialEffect->model)
                    fogVisible = (specialEffect->model) ? this->hud->owner->sight->entityRadiusSighted(specialEffect->model->sprite->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight)) : false;
                else if (!fogVisible && specialEffect->shape)
                    fogVisible = this->hud->owner->sight->entityRadiusSighted(specialEffect->shape->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight));

                if (fogVisible)
                {  

                    if (specialEffect->light.getRange() > 0.f)
                    {
                        specialEffect->light.setPosition(specialEffect->getPosition(PositionRegion::prCenter));
                        this->window->draw(specialEffect->light);
                    }
                        
                    if (specialEffect->model != nullptr)
                        if (specialEffect->model->sprite)
                        {
                            this->draw(*specialEffect->model->sprite);
                            specialEffect->model->drawParticles(timer);
                            this->updateLight(specialEffect->model);
                        }     
                        
                    if (specialEffect->shape != nullptr)
                        this->draw(*specialEffect->shape);
                }
                
            }
        }
        else
            listSpecialEffect.emplace_back(specialEffect);
    }

    for (auto& specialEffect : listSpecialEffect)
        this->delSpecialEffect(*specialEffect);
    listSpecialEffect.clear();
}

void Manager::updateSpecialEffect(float timer)
{
    std::list<SpecialEffect*> listSpecialEffect;
    listSpecialEffect.clear();

    for (auto &specialEffect : this->specialEffects)
    {
        if (this->currentGameEvent != CurrentGameEvent::cgeStage && specialEffect->propertyType != SpecialEffectProperty::sepCombat)
            continue;

        if (!specialEffect->behind)
        {
            specialEffect->update(timer);
            if (specialEffect->active)
            {
                if ((!specialEffect->useTarget || (specialEffect->useTarget && specialEffect->target && specialEffect->target->hiddenTimer <= 0.f && 
                                                   (specialEffect->target->invisibilityTimer <= 0.f || 
                                                   (specialEffect->target->invisibilityTimer > 0.f && specialEffect->target->player->type == playerType::ptHuman)))) &&
                    !specialEffect->hudCanvas)
                {
                    bool fogVisible = (!this->globalSettings.fog || specialEffect->propertyType == SpecialEffectProperty::sepNone);
                    if (!fogVisible && specialEffect->model && this->hud->owner)
                        fogVisible = (specialEffect->model) ? this->hud->owner->sight->entityRadiusSighted(specialEffect->model->sprite->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight)) : false;
                    else if (!fogVisible && specialEffect->shape && this->hud->owner)
                        fogVisible = this->hud->owner->sight->entityRadiusSighted(specialEffect->shape->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight));

                    if (fogVisible)
                    {
                        if (specialEffect->light.getRange() > 0.f)
                        {
                            specialEffect->light.setPosition(specialEffect->getPosition(PositionRegion::prCenter));
                            this->window->draw(specialEffect->light);
                        }
                        if (specialEffect->model != nullptr)
                            if (specialEffect->model->sprite)
                            {
                                this->draw(*specialEffect->model->sprite);
                                specialEffect->model->drawParticles(timer);
                                this->updateLight(specialEffect->model);
                            }
                                
                        if (specialEffect->shape)
                            this->draw(*specialEffect->shape);
                    }
                    
                }     
            }
            else
                listSpecialEffect.emplace_back(specialEffect);                
        }
    }

    for (auto& specialEffect : listSpecialEffect)
        this->delSpecialEffect(*specialEffect);
    listSpecialEffect.clear();
}

void Manager::addSpecialEffect(SpecialEffect &specialEffect)
{
    this->specialEffects.push_back(&specialEffect);
    if (specialEffect.behind)
        this->specialEffectsBehind.push_back(&specialEffect);
    addObject(specialEffect);
}

void Manager::delSpecialEffect(SpecialEffect &specialEffect)
{
    if (!this->getLoading() && !specialEffect.deathTriggered && specialEffect.checkDeathAnimation() && !specialEffect.limitedTime)
    {
        specialEffect.limitedTime = true;
        specialEffect.deathTriggered = true;
        specialEffect.animation = "death";
        return;
    }

    if (specialEffect.busy)
    {
        this->addSpecialEffect(specialEffect);
        return;
    } 

    if (specialEffect.behind)
        this->specialEffectsBehind.remove(&specialEffect);

    if (specialEffect.hudBinded)
    {
        if (this->hud->sfxStorageButtonBinded == &specialEffect)
            this->hud->sfxStorageButtonBinded = nullptr;

        for (auto& skillIcon : this->hud->skillIcons)
        {
            if (skillIcon->sfxBinded == &specialEffect)
            {
                skillIcon->sfxBinded = nullptr;
                break;
            }
        }
    }  

    this->specialEffects.remove(&specialEffect);
    delObject(specialEffect);

    if (specialEffect.propertyType == SpecialEffectProperty::sepSlider)
        for (auto& unit : this->units)
            if (unit->sfxSlider == &specialEffect)
            {
                unit->sfxSlider = nullptr;
                break;
            }

    delete& specialEffect;
}

/***************************************************/
/***************** M I S S I L E *******************/
/***************************************************/

void Manager::updateMissile(float timer)
{
    std::list<Missile*> missilesTemp;
    missilesTemp.clear();

    for (auto &missile : this->missiles)
    {
        missile->update(timer);
        missile->model->updateParticles(timer);
        if (missile->alive)
        {
            bool fogVisible = !this->globalSettings.fog;

            if (!fogVisible)
                fogVisible = this->hud->owner->sight->entityRadiusSighted(missile->model->sprite->getGlobalBounds(), this->hud->owner->model->getPosition(PositionRegion::prSight));

            if (fogVisible)
            {
                for (auto& modelIndex : missile->modelExtra)
                    this->draw(*modelIndex->sprite);

                this->draw(*missile->model->sprite);
                missile->model->drawParticles(timer);
                this->updateLight(missile->model, PositionRegion::prDefault);
            }
            
        }
            
        else
        {
            missilesTemp.emplace_back(missile);
            this->objects.erase(std::find(this->objects.begin(), this->objects.end(), missile));
        }          
    }

    this->missiles.erase(std::remove_if(this->missiles.begin(), 
                                        this->missiles.end(), 
                                        [](Missile* missile) {return !missile->alive; }), 
                                        this->missiles.end());
    
    for (auto& missile : missilesTemp)
    {
        delObject(*missile);
        delete missile;
    }
        
    missilesTemp.clear();
}

void Manager::addMissile(Missile &missile)
{
    this->missiles.push_back(&missile);
    addObject(missile);
}

void Manager::delMissile(Missile &missile)
{
    missile.movement->setMoving(false);
    this->missiles.remove(&missile);
    delObject(missile);

    delete& missile;
}

/***************************************************/
/************ F L O A T I N G T E X T **************/
/***************************************************/

void Manager::updateFloatingText(float timer)
{
    std::list<FloatingText*> floatingTextTemp;
    floatingTextTemp.clear();

    for (auto &floatingText : this->floatingTexts)
    {
        floatingText->update(timer);
       
        if (!floatingText->removable)
        {
            if (floatingText->tooltip != nullptr)
                this->draw(*floatingText->tooltip);
            this->draw(*floatingText->text);   
        }    
        else
        {
            floatingTextTemp.emplace_back(floatingText);
            this->objects.erase(std::find(this->objects.begin(), this->objects.end(), floatingText));
        }
    }

    this->floatingTexts.erase(std::remove_if(this->floatingTexts.begin(),
                                             this->floatingTexts.end(),
                                             [](FloatingText* floatingText) { return floatingText->removable; }),
                                             this->floatingTexts.end());

    for (auto& floatingText : floatingTextTemp)
        delete floatingText;

    floatingTextTemp.clear();
}

void Manager::addFloatingText(FloatingText &floatingText)
{
    floatingText.text->setFont(*this->font);
    this->floatingTexts.push_back(&floatingText);
    addObject(floatingText);
}

void Manager::delFloatingText(FloatingText &floatingText)
{
    this->floatingTexts.remove(&floatingText);
    delObject(floatingText);

    delete& floatingText;
}

/***************************************************/
/***************** P L A Y E R *********************/
/***************************************************/

void Manager::generatePlayer(std::string name, playerType type)
{
    Player *player = new Player(this->players.size()+1, name, type, this);
    this->players.push_back(player);
}

void Manager::addPlayer(Player &player)
{
    this->players.push_back(&player);
}

void Manager::delPlayer(Player& player)
{
    this->players.remove(&player);
    delete& player;
}

/***************************************************/
/***************** P A S S I V E S *****************/
/***************************************************/

void Manager::updatePassives(float timer)
{
    for (auto& passive : this->passives)
        passive->update(timer);        
}

void Manager::addPassive(Passive& passive)
{
    this->passives.push_back(&passive);
    addObject(passive);
}

void Manager::delPassive(Passive& passive)
{
    for (auto& passiveIndex : this->passives)
    {
        if (passiveIndex->getId() == passive.getId())
        {
            passive.destroyAbilities();
            this->passives.remove(&passive);
            delObject(passive);
            delete& passive;
            break;
        }
    }
}

/***************************************************/
/******************* S K I L L S *******************/
/***************************************************/

void Manager::updateAbilities(float timer)
{
    for (auto& skill : this->abilities)
        if (skill->unit != nullptr)
            skill->update(timer);
}

void Manager::addAbility(Ability &ability)
{
    this->abilities.push_back(&ability);
    addObject(ability);
}

void Manager::delAbility(Ability &ability)
{
    if (!&ability)
        return;

    for (auto &abilityIndex : this->abilities)
        if (abilityIndex->getId() == ability.getId())
        {
            abilityIndex->parent = nullptr;
            this->abilities.remove(&ability);
            delObject(ability);
            delete &ability;
            break;
        } 
}
