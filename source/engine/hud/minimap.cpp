#include "minimap.hpp"
#include "../library/MathLib.hpp"
#include "../manager.hpp"

Minimap::Minimap(Manager* manager)
{
	this->manager = manager;
	this->timeCheckMax = manager->globalSettings.minimapCheckInterval;
	this->timeCheck = 0.f;
	this->colorDefault = sf::Color(0, 0, 0, 100);
	this->coordinatesHero = sf::Vector2i(-1, -1);
	this->unload();
}

Minimap::~Minimap()
{
	this->unload();
}

bool Minimap::load()
{
	this->unload();

	sf::Vector2i matrixLimit = sf::Vector2i(div(static_cast<int>(this->manager->worldMap->regionPointHighest.x - this->manager->worldMap->regionPointLowerest.x), static_cast<int>(this->manager->pathNodeMinimapSize)).quot,
                                            div(static_cast<int>(this->manager->worldMap->regionPointHighest.y - this->manager->worldMap->regionPointLowerest.y), static_cast<int>(this->manager->pathNodeMinimapSize)).quot);

	this->mapImage.create(matrixLimit.x, matrixLimit.y, this->colorDefault);

    for (int y = 0; y < matrixLimit.y; y++)
		for (int x = 0; x < matrixLimit.x; x++)
		{
			sf::FloatRect area = sf::FloatRect(this->manager->worldMap->regionPointLowerest.x + x * this->manager->pathNodeMinimapSize,
											   this->manager->worldMap->regionPointLowerest.y + y * this->manager->pathNodeMinimapSize,
										       this->manager->pathNodeMinimapSize,
										       this->manager->pathNodeMinimapSize);

			TileType tileType = TileType::ttVoid;
			sf::Color color = this->colorDefault;

			for (auto& propIndex : this->manager->props)
				if (area.intersects(propIndex->model->sprite->getGlobalBounds()))
				{
					color = sf::Color(50,50,0,255);
					tileType = TileType::ttWall;
					break;
				}

			if (tileType == TileType::ttVoid)
				for (auto& portal : this->manager->portals)
					if (portal->type == PortalType::ptWall && area.intersects(portal->regionFloat))
					{
						color = sf::Color(150, 150, 255, 255);
						tileType = TileType::ttWater;
						break;
					}
					else if ((portal->type == PortalType::ptExit || portal->type == PortalType::ptLevel) && area.intersects(portal->regionFloat))
					{
						color = sf::Color(255, 0, 255, 255);
						tileType = TileType::ttPortal;
						break;
					}

			if (tileType == TileType::ttVoid)
				for (auto& merchant : this->manager->merchants)
					if (area.contains(merchant->model->getPosition(PositionRegion::prCenter)))
					{
						color = sf::Color(0, 255, 255, 255);
						tileType = TileType::ttMerchant;
						break;
					}

			if (tileType == TileType::ttVoid)
				for (auto& terrain : this->manager->terrain)
					if (area.intersects(terrain->model->sprite->getGlobalBounds()))
					{
						color = sf::Color(100, 100, 0, 255);
						tileType = TileType::ttTerrain;
						break;
					}


			if (x == 0)
				this->mapMatrix.push_back({});

			this->mapMatrix.at(y).push_back(MinimapTile{ sf::Vector2i(x, y), area, tileType, color, false });
		}

	this->coordinatesHero = sf::Vector2i(-1, -1);

	return true;
}

bool Minimap::unload()
{
	for (auto& row : this->mapMatrix)
		row.clear();

	this->mapMatrix.clear();
	this->mapImage.create(1, 1, sf::Color::Black);

	return true;
}

bool Minimap::update(float timer)
{	
	this->timeCheck = this->timeCheck <= 0.f ? this->timeCheckMax : this->timeCheck - timer;

	if (this->timeCheck <= 0.f)
	{
		for (auto& row : this->mapMatrix)
			for (auto& minimapTile : row)
			{
		
				if (minimapTile.area.contains(this->manager->hud->owner->model->getPosition(PositionRegion::prCenter)))
				{
					this->mapImage.setPixel(minimapTile.coordinates.x, minimapTile.coordinates.y, sf::Color::Yellow);
					this->coordinatesHero = minimapTile.coordinates;
				}		
				else if (minimapTile.discovered)
					this->mapImage.setPixel(minimapTile.coordinates.x, minimapTile.coordinates.y, minimapTile.color);
				else
					this->mapImage.setPixel(minimapTile.coordinates.x, minimapTile.coordinates.y, this->colorDefault);

				if (this->coordinatesHero.x > 0 && MathLib::getDistance(coordinatesHero, minimapTile.coordinates) <= 5.f)
					minimapTile.discovered = true;
			}	
	}

	return true;
}

bool Minimap::reset()
{
	for (auto& row : this->mapMatrix)
		for (auto& minimapTile : row)
			minimapTile.discovered = false;

	return true;
}