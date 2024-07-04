#include <cstring>
#include <iostream>
#include <sstream>
#include <type_traits>
#include <boost/algorithm/string.hpp>
#include <SFML/Graphics.hpp>
#include "finder.hpp"
#include "../manager.hpp"
#include "../library/searchLib.hpp"

namespace finder
{
	Unit* checkUnit(Manager* manager, Unit* unit)
	{
		if (manager == nullptr || unit == nullptr)
			return nullptr;

		for (auto& unitIndex : manager->units)
			if (unit == unitIndex)
				return unit;

		return nullptr;
	}

	Unit* unitFinder(Manager* manager, std::string value, int id)
	{
		if (value == "" && id == -1)
			return nullptr;

		for (auto& unit : manager->units)
			if (unit->getName() == value || unit->getId() == id)
				return unit;

		return nullptr;
	}
	Item* itemFinder(Manager* manager, std::string value, int id)
	{
		if (value == "" && id == -1)
			return nullptr;

		for (auto& item : manager->items)
			if ((item->getName() == value || item->getId() == id) && !item->deathrattle)
				return item;

		return nullptr;
	}

	Player* playerFinder(Manager* manager, int id)
	{
		if (id == -1)
			return nullptr;

		for (auto& player : manager->players)
			if (player->id == id)
				return player;

		return nullptr;
	}

	std::string datafileFinder(DatafileType type, std::string value, bool returnFullpath)
	{
		std::string filepath = "";
		std::string fullpath = "data/";

		switch (type)
		{
			case (DatafileType::dftUnit):
			{
				filepath += "characters/";
				fullpath += "characters/";
				break;
			}
			case (DatafileType::dftMap):
			{
				filepath += "maps/";
				fullpath += "maps/";
				break;
			}
			case (DatafileType::dftItem):
			{
				filepath += "items/";
				fullpath += "items/";
				break;
			}
			case (DatafileType::dftNone):
			{
				filepath += "";
				fullpath += "";
				break;
			}
		}

		filepath += value;
		fullpath += value + ".json";
		
		if (SearchLib::fileExists(fullpath))
			if (returnFullpath)
				return fullpath;
			else
				return filepath;

		return "";
	}
}
