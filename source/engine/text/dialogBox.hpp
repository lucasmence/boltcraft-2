#include "../library/json.hpp"
#include "../external/RichText/RichText.hpp"
#include "../model/model.hpp"
#include <vector>
#include <SFML/Graphics.hpp>

#pragma once 

#ifndef DIALOGBOX_HPP
#define DIALOGBOX_HPP

struct DialogBoxOption
{
    sfe::RichText* labelOption;
    sf::RectangleShape* frameOption;
    std::string description;
    bool focused;
    int hotkey;
};

class Manager;

class DialogMessageBox
{
    public:
        int id;
        bool active;
        bool alreadyCinematic;
        bool isTyping;
        Manager* manager;
        std::string title;
        std::wstring description;
        std::wstring descriptionTyping;
        sf::Vector2f frameSize;

        sf::RectangleShape* frameTitle;
        sf::RectangleShape* frameDescription;
        sfe::RichText* labelTitle;
        sfe::RichText* labelDescription;
        sfe::RichText* labelHotkey;
        std::vector<DialogBoxOption> options;
        int labelHotkeyAlphaIndex;
        int optionSelected;

        float typingSpeechTime;
        float typingSpeechTimeMax;

        Model* icon;
        Model* button;

        DialogMessageBox(std::string title, std::string description, Manager* manager, std::string portrait = "", std::string animation = "stand", int id = 0);
        ~DialogMessageBox();

        bool show();
        bool close(sf::Vector2f cursor, bool forced = false);
        bool update(float timer, sf::Vector2f position, sf::Vector2f positionCursor);
        bool reload(std::string portrait = "", std::string animation = "");
        bool resize();
        bool updateScale();
        bool updateMouseClick();
        bool updateTooltip();
        bool updateTyping(float timer);
        bool abortTyping();
        sf::Vector2f updateOptions(sf::Vector2f positionCursor);
        bool addOptions(std::vector<std::string> optionText);
        bool addOption(std::string option);
        bool clearOptions();
        int getTextSize();
        bool optionCheckClick(int key);
        bool optionCheckClick(sf::Vector2f positionCursor);
        bool optionClick(int key);
        bool optionArrowMove(bool moveDown);
};

#endif


