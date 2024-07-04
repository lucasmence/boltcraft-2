#include "textureLoader.hpp"
#include "texturepack.hpp"
#include "../manager.hpp"
#include "../external/SimpleCollisionDetection/Collision.h"

TextureLoader::TextureLoader(std::string name, std::string textureName)
{
    this->name = name;

    this->texture = new sf::Texture();
    Collision::CreateTextureAndBitmask(*this->texture, "resources/sprites/" + textureName + ".png");
}

TextureLoader::~TextureLoader()
{
    this->name = "";
    delete this->texture;
}

