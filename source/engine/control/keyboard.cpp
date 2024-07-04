#include "keyboard.hpp"

namespace Keyboard
{
    std::string verifyKey(sf::Keyboard::Key key)
    {
        if (key == sf::Keyboard::A)
            return "A";
        else if (key == sf::Keyboard::B)
            return "B";
        else if (key == sf::Keyboard::C)
            return "C";
        else if (key == sf::Keyboard::D)
            return "D";
        else if (key == sf::Keyboard::E)
            return "E";
        else if (key == sf::Keyboard::F)
            return "F";
        else if (key == sf::Keyboard::G)
            return "G";
        else if (key == sf::Keyboard::H)
            return "H";
        else if (key == sf::Keyboard::I)
            return "I";
        else if (key == sf::Keyboard::J)
            return "J";
        else if (key == sf::Keyboard::K)
            return "K";
        else if (key == sf::Keyboard::L)
            return "L";
        else if (key == sf::Keyboard::M)
            return "M";
        else if (key == sf::Keyboard::N)
            return "N";
        else if (key == sf::Keyboard::O)
            return "O";
        else if (key == sf::Keyboard::P)
            return "P";
        else if (key == sf::Keyboard::Q)
            return "Q";
        else if (key == sf::Keyboard::R)
            return "R";
        else if (key == sf::Keyboard::S)
            return "S";
        else if (key == sf::Keyboard::T)
            return "T";
        else if (key == sf::Keyboard::U)
            return "U";
        else if (key == sf::Keyboard::V)
            return "V";
        else if (key == sf::Keyboard::W)
            return "W";
        else if (key == sf::Keyboard::X)
            return "X";
        else if (key == sf::Keyboard::Y)
            return "Y";
        else if (key == sf::Keyboard::Z)
            return "Z";
        else if (key == sf::Keyboard::Space)
            return "SPACE";
        else if (key == sf::Keyboard::Num0 || key == sf::Keyboard::Numpad0)
            return "0";
        else if (key == sf::Keyboard::Num1 || key == sf::Keyboard::Numpad1)
            return "1";
        else if (key == sf::Keyboard::Num2 || key == sf::Keyboard::Numpad2)
            return "2";
        else if (key == sf::Keyboard::Num3 || key == sf::Keyboard::Numpad3)
            return "3";
        else if (key == sf::Keyboard::Num4 || key == sf::Keyboard::Numpad4)
            return "4";
        else if (key == sf::Keyboard::Num5 || key == sf::Keyboard::Numpad5)
            return "5";
        else if (key == sf::Keyboard::Num6 || key == sf::Keyboard::Numpad6)
            return "6";
        else if (key == sf::Keyboard::Num7 || key == sf::Keyboard::Numpad7)
            return "7";
        else if (key == sf::Keyboard::Num8 || key == sf::Keyboard::Numpad8)
            return "8";
        else if (key == sf::Keyboard::Num9 || key == sf::Keyboard::Numpad9)
            return "9";
        else
            return "";
    }

    std::string verifyKeyEvent(sf::Event::KeyEvent key)
    {
        return verifyKey(key.code);
    }

    std::string verifyButton(sf::Event::MouseButtonEvent button)
    {
        if (button.button == sf::Mouse::Right)
            return "Mouse-Right";
        else if (button.button == sf::Mouse::Left)
            return "Mouse-Left";
        else if (button.button == sf::Mouse::Middle)
            return "Mouse-Middle";

        return "";
    }

}
