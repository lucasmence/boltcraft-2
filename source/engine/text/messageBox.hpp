#include "../library/json.hpp"
#include "../external/RichText/RichText.hpp"
#include "../model/model.hpp"
#include <vector>
#include <SFML/Graphics.hpp>

#pragma once 

#ifndef MESSAGEBOX_HPP
#define MESSAGEBOX_HPP

enum class MessageBoxType {mbtInfo, mbtWarning};

class Manager;

class MessageBoxObject
{
    public:
        bool active;
        int labelHotkeyAlphaIndex;
        Manager* manager;
        MessageBoxType type;
        std::string title;
        std::string description;
        std::string slideTexture;
        sf::Vector2f frameSize;

        sf::RectangleShape* frameTitle;
        sf::RectangleShape* frameDescription;
        sfe::RichText* labelTitle;
        sfe::RichText* labelDescription;
        sfe::RichText* labelHotkey;

        Model* icon;
        Model* button;
        Model* slide;

        MessageBoxObject(MessageBoxType type, std::string title, std::string description, Manager* manager, std::string slideTexture = "");
        ~MessageBoxObject();

        bool show();
        bool close(sf::Vector2f cursor, bool forced = false);
        bool update(float timer, sf::Vector2f position);
        bool reload();
        bool resize();
        bool updateScale();
        bool updateTooltip();
};

#endif


