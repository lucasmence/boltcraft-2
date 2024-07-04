#include <string>
#include <list>
#include <SFML/Graphics.hpp>

#pragma once

#ifndef CONTROL_HPP
#define CONTROL_HPP

enum class ControlMode {cmDefault, cmJoystick};

struct Hotkey
{
    std::string key;
    int id;
};

struct MovementJoystick
{
    bool up, down, left, right;
};

class Manager;

class Control
{
    public:
        sf::Event::MouseButtonEvent pressedMouseButton;
        bool mouseButtonPressed;
        int idPlayer;
        int hotkeyPressed;
        int hotkeyPressedMouse;
        bool freezeClick;
        ControlMode controlMode;
        MovementJoystick movementJoystick;
        std::list<Hotkey> hotkeys;

        Control(int idPlayer, Manager* manager);
        ~Control();
        int recognizeKey(sf::Event::KeyEvent key);
        int recognizeButton(sf::Event::MouseButtonEvent button);
        int buttonToHotkey(sf::Event::MouseButtonEvent button);
        std::string getHotkeyChar(int value);
        bool loadControls(Manager* manager);
        bool joystickClear();
};

#endif


