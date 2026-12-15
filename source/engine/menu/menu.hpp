#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

#include "../model/model.hpp"
#include "../library/json.hpp"
#include "../memory/save.hpp"
#include "../library/mapLib.hpp"

#pragma once

#ifndef MENU_HPP
#define MENU_HPP

enum class TransitionType {ttNone, ttStandard, ttRightToLeft, ttLeftToRight, ttUpToDown, ttDownToUp};
enum class OptionType {otString, otInteger, otBoolean, otVolume};
enum class ScreenType {stMenu, stCredits};
enum class OptionKeyType {oktKey, oktMouse, oktNumber, oktNone};

class FrameModelTransition;

struct FrameText
{
    std::string id;
    int size;
    bool visible;
    std::string name;
    std::string group;
    std::string tag;
    sf::Text *label;
    FrameModelTransition *transition;
    ScreenType screenType;
    sf::Vector2f position;
    bool center;
};

struct FrameModel
{
    std::string id;
    std::string name;
    std::string hoverTarget;
    bool visible;
    Model *model;
    FrameModelTransition *transition;
    sf::RectangleShape* shape;
    ScreenType screenType;
    sf::Vector2f position;
    bool center;
};

struct MenuOptionValue
{
    int value;
    int realValue;
    std::string stringValue = "";
    sf::String description;
    std::string fieldType = "";
    std::string descriptionLanguageGroup = "";
    std::string descriptionLanguageField = "";
};

struct MenuOption
{
    int id;
    std::string frameId;
    int value;
    std::string stringValue = "";
    OptionType optionType;
    bool hoverEvent;
    sf::Text *label;
    std::string field;
    std::string name;   
    std::vector<MenuOptionValue> listValues;
    sf::Color originalColor;
    sf::Vector2f position;
    bool center;
    std::string description;
    std::string moveTo;
    OptionKeyType optionKeyType;
};

struct MenuMap
{
    std::string name;
    sf::Vector2f position;
    sf::Vector2f positionMax;
    float duration;
};

class Manager;

class Language;

class FrameModelTransition
{
    public:
        Model *model;
        sf::Text *text;
        TransitionType type;
        bool triggered;
        bool fade;
        bool inverted;
        bool enabled;
        int fadeValue;
        float moveValue;
        float moveMax;
        float transitionTime;
        sf::Vector2f position;

        FrameModelTransition(Model *model, sf::Text *text);
        ~FrameModelTransition();

        bool trigger();
        bool triggerModel();
        bool triggerText();

        bool update(float timer);
        bool updateModel(float timer);
        bool updateText(float timer);

        bool checkType();
};

class Menu
{

public:
    Manager *manager;
    bool reset;
    bool initialization;
    bool introFade;
    bool loaded;
    bool keyPressWaiting;
    bool languagePauseWarning;
    bool updateVideo;
    int selectedHoverOption;
    int selectedOption;
    int optionCount;
    int lastSelectedOption;
    std::string frameId;
    int heroPageLimit;
    float timeMaxEvent;
    MenuMap menuMapSelected;
    ScreenType screenType;
    sf::Vector2f menuScreenPosition;

    float creditsInterval;
    float creditsIntervalMax;
    int creditsFrameLimit;

    sf::Font *font;
    std::vector <FrameText> labels;
    std::vector <FrameModel> models;
    FrameModel modelNone{};
    FrameText labelNone{};
    std::vector <MenuOption*> options;
    std::vector <MenuOption*> subOptions;
    std::vector <std::string> heroLabelList, heroModelList, heroList, heroFilenameList, heroDescriptionList, musicList, creditsFrameList;
    std::string name;

    sf::RectangleShape* focusOption;
    sf::RectangleShape* background;
    sf::RectangleShape* backgroundPressKeyWait;
    sf::Text* labelPressKeyWait;

    std::vector<save::SaveData> saveList;
    std::vector<MenuOption*> saveOptionsList;
    std::vector<MenuOption*> saveOptionsDeleteList;
    std::vector<FrameText> saveOptionsLabelList;
    std::vector<MenuMap> menuMaps;
    FrameText nameLabel;
    int totalItemsPage;
    int indexCurrentPage;
    int indexTotalPage;
    int selectedHero;
    std::string playerName;
    std::vector<mapLib::MapData> customMapList;
    std::vector<MenuOption*> customMapOptionsList;
    std::string stageName;
    sf::Vector2f extraViewPosition;
    std::vector<std::string> listCredits;
    std::vector<std::string> listCreditsCaption;

    Menu(sf::Font *font, Manager *manager);
    ~Menu();

    bool update(float timer, sf::Vector2f mousePosition);
    bool updateCredits(float timer);
    bool load(std::string menu);
    bool loadCredits(sf::Vector2f screenEdge);
    bool loadMenuMaps();
    bool selectMenuMap();

    bool openCredits();

    bool mouseClick(sf::Vector2f position);
    bool setFocusRectangle(sf::FloatRect rect);

    FrameModel addModel(std::string textureName,
                        sf::Vector2f position,
                        float scale,
                        std::string frame,
                        std::string name = "",
                        std::string hoverTarget = "",
                        bool visible = true,
                        ScreenType type = ScreenType::stMenu, 
                        bool center = false);

    FrameModel addModel(sf::FloatRect dimensions,
                        sf::Color color,
                        std::string frame,
                        std::string name = "",
                        std::string hoverTarget = "",
                        bool visible = true,
                        ScreenType type = ScreenType::stMenu,
                        bool center = false);

    FrameText& addLabelClass(sf::Text &label, std::string frame, std::string name = "", std::string group = "", std::string tag = "", ScreenType type = ScreenType::stMenu, bool visible = true, int size = 0, bool center = false);
    FrameText& addLabelComplete(std::string caption, int textSize, sf::Vector2f position, std::string frame, std::string name = "", int size = 0, std::string group = "", std::string tag = "", ScreenType type = ScreenType::stMenu, bool center = false);
    bool createLabel(sf::Text *text, std::string caption, int textSize, sf::Vector2f position);
    bool moveObject(std::string name, sf::Vector2f position);
    bool moveObject(std::string name, std::string target, sf::Vector2i position, sf::Vector2f padding);
    sf::Vector2f moveObjectPosition(sf::FloatRect rect, sf::FloatRect rectTarget, sf::Vector2i mapping, sf::Vector2f padding);
    bool updateLabelMapping();
    bool changeLabelColor(std::string name, sf::Color color);
    bool changeOptionColor(MenuOption* option, sf::Color color);
    int findOptionValue(sf::String description, std::string fieldType);
    bool loadOptionValue(std::string description, std::string field, json& file, OptionType optionType, MenuOption* option);
    bool resetMenuOptionValue(std::string frameId);
    bool resetMenuOptionValueToDefault(std::string frameId);
    bool resetMenuOptionPosition();
    bool loadCampaign();
    bool languageOptionChange();
    bool languageOptionChangeStart();

    MenuOption* addOption(std::string frame,
                          std::string description,
                          sf::Vector2f position,
                          int fontSize,
                          std::string name = "",
                          bool hoverEvent = false,
                          int size = 0, 
                          std::string group = "", 
                          std::string tag = "",
                          bool visible = true,
                          bool center = false,
                          std::string moveTo = "");

    MenuOption* addSubOption(std::string frame,
                             std::string description,
                             std::string field,
                             sf::Vector2f position,
                             json &file,
                             int fontSize,
                             OptionType optionType = OptionType::otInteger,
                             std::string name = "", 
                             std::string group = "", 
                             std::string tag = "");


    bool addOptionValue(std::string frame, int id, MenuOptionValue optionValue);
    bool changeOptionValue(std::string frame, int id, int value);
    int getOptionValue(std::string frame, int id);
    std::string getOptionValueString(std::string frame, int id);
    std::string getOptionMoveTo(std::string frame, int index);

    bool changeOptionValueKey(std::string frame, int id, sf::Keyboard::Key key);
    bool changeOptionValueMouse(std::string frame, int id, sf::Event::MouseButtonEvent key);
    bool checkOptionValueSwap(std::string frame, int id, int value, int olderValue, sf::String olderDescription, OptionKeyType optionKeyType);
    bool keyPress(sf::Keyboard::Key key, Manager &manager);
    bool mousePress(sf::Event::MouseButtonEvent key, Manager& manager);

    bool saveOptions(std::string frame, Manager* manager = nullptr);
    bool saveHero();
    bool loadPlayers(Manager &manager);
    bool loadGame(std::string filename);

    bool resetMenu();
    bool changeFrame(std::string id);

    bool changeOptionLabelColor(sf::Text *label, sf::Color color);
    bool checkHoverTargets(std::string hoverTarget);

    bool changeLabelText(std::string labelName, std::string labelValue);

    bool getPageTotalIndex(int size);
    bool updateSaveIndex(int value);
    bool loadGameMenu();
    bool loadGameSelect();
    bool loadGameDelete();
    bool newGamePlayerNameInput(char key);
    bool textInput(char key);
    bool customMapMenu();
    bool updateCustomMapIndex(int value);
    bool customMapSelect();
    bool updateMenuLanguage();
    bool loadHeroes(sf::Vector2f screenEdge);
    bool loadHeroesDescription();
    bool updateLastOptionDescription();
    bool optionSelectUpdate(bool forceUpdate = false);
    bool openTutorial();

    FrameModel& findModel(std::string name);
    FrameText& findLabel(std::string name);
};

#endif


