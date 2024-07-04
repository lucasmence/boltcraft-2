#include <string>

#pragma once

#ifndef FINDER_HPP
#define FINDER_HPP

class Manager;
class Unit;
class Item;
class Player;

namespace finder
{
	enum class DatafileType {dftUnit, dftMap, dftNone, dftItem};

	Unit* checkUnit(Manager* manager, Unit* unit);
	Unit* unitFinder(Manager *manager, std::string value, int id = -1);
	Item* itemFinder(Manager *manager, std::string value, int id = -1);
	Player* playerFinder(Manager *manager, int id);
	std::string datafileFinder(DatafileType type, std::string value, bool returnFullpath = false);
}

#endif
