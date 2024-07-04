#include <iostream>
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>

#pragma once

#ifndef MINIMAP_HPP
#define MINIMAP_HPP

enum class TileType { ttVoid, ttWall, ttWater, ttTerrain, ttHero, ttPortal, ttMerchant };

struct MinimapTile
{
	sf::Vector2i coordinates;
	sf::FloatRect area;
	TileType tileType;
	sf::Color color;
	bool discovered;
};

class Manager;

class Movement;

class Minimap
{

public:

	Manager* manager;
	std::vector<std::vector<MinimapTile>> mapMatrix;
	sf::Image mapImage;
	sf::Sprite sprite;
	sf::Color colorDefault;
	sf::Vector2i coordinatesHero;
	float timeCheckMax;
	float timeCheck;

	Minimap(Manager* manager);
	~Minimap();

	bool load();
	bool unload();
	bool update(float timer);
	bool reset();

};


#endif // MINIMAP_HPP
