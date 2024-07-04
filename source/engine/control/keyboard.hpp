#include <string>
#include <list>
#include <SFML/Graphics.hpp>

#pragma once

#ifndef KEYBOARD_HPP
#define KEYBOARD_HPP


namespace Keyboard
{
    std::string verifyKeyEvent(sf::Event::KeyEvent key);
    std::string verifyButton(sf::Event::MouseButtonEvent button);
    std::string verifyKey(sf::Keyboard::Key key);
}

#endif

