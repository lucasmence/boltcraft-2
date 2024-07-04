#include <SFML/Graphics.hpp>
#include <string.h>

#pragma once

#ifndef TEXTURE_LOADER_HPP
#define TEXTURE_LOADER_HPP

class TextureLoader
{
    public:
        std::string name;
        sf::Texture *texture;

        TextureLoader(std::string name, std::string textureName);
        ~TextureLoader();
};

#endif
