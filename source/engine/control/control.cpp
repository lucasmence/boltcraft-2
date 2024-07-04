#include "control.hpp"
#include "keyboard.hpp"
#include "../library/json.hpp"
#include "../manager.hpp"

Control::Control(int idPlayer, Manager* manager)
{
    this->idPlayer = idPlayer;
    this->controlMode = ControlMode::cmDefault;
    this->movementJoystick = {false, false, false, false};

    this->loadControls(manager);

    sf::Event::MouseButtonEvent pressedButton;
    this->mouseButtonPressed = false;
    this->freezeClick = false;
    this->hotkeyPressed = -1;
    this->hotkeyPressedMouse = -1;
}

Control::~Control()
{
    this->hotkeys.clear();
}

bool Control::loadControls(Manager* manager)
{
    json jsonFile = Json::loadFromFile("data/options/options.json");

    if (jsonFile.value("control-mode", 0) == 1)
        this->controlMode = ControlMode::cmJoystick;
    else
        this->controlMode = ControlMode::cmDefault;

    this->hotkeys.clear();

    switch (this->controlMode)
    {
        case ControlMode::cmDefault:
        {
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move", "Mouse-Right")), 9 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-primary", "Mouse-Left")), 0 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-secondary", "Mouse-Middle")), 8 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-alpha", "Q")), 1 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-beta", "W")), 2 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-gamma", "E")), 3 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-delta", "R")), 4 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-omega", "T")), 5 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-rest", "Z")), 6 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-movement-ability", "SPACE")), 7 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-interact", "V")), 80 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-storage", "G")), 81 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-skill-tree", "J")), 82 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-passive-tree", "K")), 83 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-help", "H")), 84 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-swap", "C")), 85 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-special", "T")), 86 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-skill-choose", "P")), 87 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-eat", "Y")), 88 });

            break;
        }

        case ControlMode::cmJoystick:
        {
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move-joystick", "!")), 9 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-primary-joystick", "Mouse-Left")), 0 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-secondary-joystick", "Mouse-Middle")), 8 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-alpha-joystick", "Mouse-Right")), 1 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-beta-joystick", "F")), 2 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-gamma-joystick", "E")), 3 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-delta-joystick", "R")), 4 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-omega-joystick", "X")), 5 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-rest-joystick", "Q")), 6 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-movement-ability-joystick", "SPACE")), 7 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-interact-joystick", "V")), 80 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-storage-joystick", "G")), 81 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-skill-tree-joystick", "J")), 82 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-passive-tree-joystick", "K")), 83 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-help-joystick", "H")), 84 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-swap-joystick", "C")), 85 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-weapon-special-joystick", "T")), 86 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-skill-choose-joystick", "P")), 87 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-eat-joystick", "Y")), 88 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move-up-joystick", "W")), 90 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move-down-joystick", "S")), 91 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move-left-joystick", "A")), 92 });
            this->hotkeys.push_back({ Json::getString(jsonFile.value("control-move-right-joystick", "D")), 93 });

            break;
        }
    }

    int hotkey = 10;

    for (int index = 0; index < std::stoi(constant::getField(manager->constantList, "INVENTORY-ITEMS-LIMIT")); index++)
        this->hotkeys.push_back({ Json::getString(jsonFile.value("control-item-" + std::to_string(index), "")), hotkey + index });

    jsonFile.clear();

    return true;
}

int Control::buttonToHotkey(sf::Event::MouseButtonEvent button)
{
    std::string input = Keyboard::verifyButton(button);

    if (input == "")
        return -1;

    for (auto hotkey : this->hotkeys)
        if (hotkey.key == input)
            return hotkey.id;
   
    return -1;
}

std::string Control::getHotkeyChar(int value)
{
    for (auto hotkey : this->hotkeys)
        if (hotkey.id == value)
            return hotkey.key;

    return "";
}

int Control::recognizeButton(sf::Event::MouseButtonEvent button)
{
    bool buttonFound = false;

    int value = -1;

    if (this->freezeClick)
        return value;

    value = this->buttonToHotkey(button);

    if (value <= 0)
    {
        this->mouseButtonPressed = true;
        this->pressedMouseButton = button;
    }

    return value;
}

int Control::recognizeKey(sf::Event::KeyEvent key)
{
    bool keyFound = false;
    int value = -1;
    std::string input = Keyboard::verifyKeyEvent(key);
    for (auto hotkey : this->hotkeys)
    {
        if (hotkey.key == input && !keyFound)
        {
            keyFound = true;
            value = hotkey.id;
        }
    }
    return value;
}

bool Control::joystickClear()
{
    this->movementJoystick = { false, false, false, false };
    return true;
}

