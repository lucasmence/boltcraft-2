#include "script.hpp"
#include "finder.hpp"
#include "../manager.hpp"
#include "../library/textLib.hpp"
#include "../library/achievements.hpp"

namespace script
{
	bool execute(std::string command, Manager* manager)
	{
		if (command == "")
			return false;

		if (!checkPrefix(command))
		{
			return false;
		}
			
		command.erase(0, 1);

		std::list<std::string> parameters = getParameters(command);

		if (parameters.size() <= 0)
			return false;

		std::string parameterCommand = parameters.front();
		parameters.pop_front();

		return runCommand(getCommandType(parameterCommand), parameters, manager);
	}

	bool checkPrefix(std::string command)
	{
		return ((int)command.at(0) == 47);
	}

	std::list<std::string> getParameters(std::string command)
	{
		std::list<std::string> parameters;
		parameters.clear();

		std::string parameter = "";
		char prefix = ' ';

		for (char& charIndex : command)
		{
			if (charIndex == prefix)
			{
				if (parameter != "")
				{
					parameters.emplace_back(parameter);
					parameter = "";
				}
			}
			else
				parameter += charIndex;
				
		}

		if (parameter != "")
		{
			parameters.emplace_back(parameter);
			parameter = "";
		}

		return parameters;
	}

	bool runCommand(CommandType type, std::list<std::string> parameters, Manager* manager)
	{
		if (type == CommandType::ctNone || manager == nullptr)
			return false;

		switch (type)
		{
			case (CommandType::ctSetExp):
			{
				return commandSetExp(parameters, manager);
				break;
			}
			case (CommandType::ctSetGold):
			{
				return commandSetGold(parameters, manager);
				break;
			}
			case (CommandType::ctChangeUnit):
			{
				return commandChangeUnit(parameters, manager);
				break;
			}
			case (CommandType::ctReloadUnit):
			{
				return commandReloadUnit(parameters, manager);
				break;
			}
			case (CommandType::ctResetUnit):
			{
				return commandResetUnit(parameters, manager);
				break;
			}
			case (CommandType::ctGetPositionUnit):
			{
				return commandGetPositionUnit(parameters, manager);
				break;
			}
			case (CommandType::ctShowStatistics):
			{
				return commandShowStatistics(parameters, manager);
				break;
			}
			case (CommandType::ctSetUnit):
			{
				return commandSetUnit(parameters, manager);
				break;
			}
			case (CommandType::ctSpawnUnit):
			{
				return commandSpawnUnit(parameters, manager);
				break;
			}
			case (CommandType::ctExecuteCopyboardCommand):
			{
				return commandExecuteCopyboardCommand(parameters, manager);
				break;
			}
			case (CommandType::ctChangeMap):
			{
				return commandChangeMap(parameters, manager);
				break;
			}
			case (CommandType::ctShow):
			{
				return commandShow(parameters, manager);
				break;
			}
			case (CommandType::ctResetAchievements):
			{
				return commandResetAchievements(parameters, manager);
				break;
			}
			case (CommandType::ctSpawnItem):
			{
				return commandSpawnItem(parameters, manager);
				break;
			}
			
		}

		return false;
	}

	CommandType getCommandType(std::string parameter)
	{
		if (parameter == "setExp" || parameter == "se")
			return CommandType::ctSetExp;
		
		if (parameter == "setGold" || parameter == "sg")
			return CommandType::ctSetGold;

		if (parameter == "changeUnit" || parameter == "cu")
			return CommandType::ctChangeUnit;

		if (parameter == "reloadUnit" || parameter == "rlu")
			return CommandType::ctReloadUnit;

		if (parameter == "resetUnit" || parameter == "ru")
			return CommandType::ctResetUnit;

		if (parameter == "getPosition" || parameter == "gp")
			return CommandType::ctGetPositionUnit;

		if (parameter == "showStatistics" || parameter == "ss")
			return CommandType::ctShowStatistics;

		if (parameter == "setUnit" || parameter == "stu")
			return CommandType::ctSetUnit;

		if (parameter == "spawnUnit" || parameter == "su")
			return CommandType::ctSpawnUnit;

		if (parameter == "spawnItem" || parameter == "si")
			return CommandType::ctSpawnItem;

		if (parameter == "changeMap" || parameter == "cm")
			return CommandType::ctChangeMap;

		if (parameter == "show" || parameter == "s")
			return CommandType::ctShow;

		if (parameter == "resetAchievements")
			return CommandType::ctResetAchievements;

		if (parameter == "!")
			return CommandType::ctExecuteCopyboardCommand;

		return CommandType::ctNone;
	}

	bool commandSetExp(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 2)
			return false;

		int value = 0;

		try
		{
			value = boost::lexical_cast<int>(parameters.back());
		}		
		catch (boost::bad_lexical_cast&)
		{
			return false;
		}

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		unit->stats->experience = value;
		Stats::gainExperience(unit->stats, 0, unit->manager->globalSettings.levelCap);

		if (unit == manager->hud->owner)
			manager->hud->checkSkillTree();

		return true;
	}
	bool commandSetGold(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 2)
			return false;

		int value = 0;
		int id = 0;

		try
		{
			value = boost::lexical_cast<int>(parameters.back());
			id = boost::lexical_cast<int>(parameters.front());
		}
		catch (boost::bad_lexical_cast&)
		{
			return false;
		}

		Player* player = finder::playerFinder(manager, id);

		if (player == nullptr)
			return false;

		player->gold = value;
		player->statistics.totalGoldSum += value;

		return true;
	}
	bool commandChangeUnit(std::list<std::string> parameters, Manager* manager, bool verifiedFile)
	{
		if (parameters.size() < 2)
			return false;

		std::string unitFile = "";
		if (verifiedFile)
			unitFile = parameters.back();
		else
			unitFile = finder::datafileFinder(finder::DatafileType::dftUnit, parameters.back());	

		if (unitFile == "")
			return false;

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		Unit* newUnit = new Unit(unitFile,
								 unit->model->getPosition(PositionRegion::prDefault),
								 unit->owner,
								 manager,
								 unit->hero);
		newUnit->setName(unit->getName());
		newUnit->summoned = unit->summoned;
		newUnit->summonedGroupId = unit->summonedGroupId;
		newUnit->setId(unit->getId());
		newUnit->group = unit->group;
		newUnit->movement->usePath = unit->movement->usePath;
		
		if (unit->intelligence != nullptr)
		{
			newUnit->intelligence->targetFollow = unit->intelligence->targetFollow;
			newUnit->intelligence->follower = unit->intelligence->follower;
		}
		if (unit->labelled && unit->label != nullptr)
			newUnit->updateLabel(Json::getString(unit->label->getString()));

		if (unitFile == unit->originFile)
			Stats::copyBaseStats(newUnit->stats, unit->stats);
		else
			Stats::copyCurrentStats(newUnit->stats, unit->stats);
		Stats::copyAttributes(newUnit->stats, unit->stats);

		if (unit == manager->hud->owner)
		{
			manager->hud->loaded = false;
			manager->hud->firstTime = false;
		}

		unit->giveRewards = false;
		unit->hero = false;
		unit->kill();

		manager->addUnit(*newUnit);

		return true;
	}
	bool commandReloadUnit(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 1)
			return false;

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		std::list<std::string> newParameters = parameters;
		newParameters.emplace_back(unit->originFile);

		return commandChangeUnit(newParameters, manager, true);
	}
	bool commandResetUnit(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 1)
			return false;

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		unit->reset();

		return true;
	}

	bool commandGetPositionUnit(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 1)
			return false;

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		manager->log->append("X: " + TextLib::floatToString(unit->model->getPosition(PositionRegion::prDefault).x, 0) + 
									 " Y: " + TextLib::floatToString(unit->model->getPosition(PositionRegion::prDefault).y, 0));

		return true;
	}

	bool commandShowStatistics(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 1)
			return false;

		int id = 0;

		try
		{
			id = boost::lexical_cast<int>(parameters.front());
		}
		catch (boost::bad_lexical_cast&)
		{
			return false;
		}
			
		Player* player = finder::playerFinder(manager, id);

		if (player == nullptr)
			return false;

		manager->log->append(
			"\nname: " + player->name +
			"\n[cg] current gold: " + TextLib::floatToString(player->gold, 0) +
			"\n[tmp] time played: " + TextLib::floatToString(player->statistics.timePlayed, 0) +
			"\n[dd] damage dealt: " + TextLib::floatToString(player->statistics.damageDealt, 0) +
			"\n[dcd] damage critical dealt: " + TextLib::floatToString(player->statistics.damageCriticalDealt, 0) +
			"\n[dt] damage taken " + TextLib::floatToString(player->statistics.damageTaken, 0) +
			"\n[sg] shield generated: " + TextLib::floatToString(player->statistics.shieldGenerated, 0) +
			"\n[sda] shield damage absorbed: " + TextLib::floatToString(player->statistics.shieldDamageAbsorbed, 0) +
			"\n[pdd] physical damage dealt: " + TextLib::floatToString(player->statistics.physicalDamageDealt, 0) +
			"\n[pdcd] physical damage critical dealt: " + TextLib::floatToString(player->statistics.physicalDamageCriticalDealt, 0) +
			"\n[pdt] physical damage taken: " + TextLib::floatToString(player->statistics.physicalDamageTaken, 0) +
			"\n[mdt] magical damage dealt: " + TextLib::floatToString(player->statistics.magicalDamageDealt, 0) +
			"\n[mdcd] magical damage critical dealt: " + TextLib::floatToString(player->statistics.magicalDamageCriticalDealt, 0) +
			"\n[mdt] magical damage taken: " + TextLib::floatToString(player->statistics.magicalDamageTaken, 0) +
			"\n[prdd] pure damage dealt: " + TextLib::floatToString(player->statistics.pureDamageDealt, 0) +
			"\n[prdt] pure damage taken: " + TextLib::floatToString(player->statistics.pureDamageTaken, 0) +
			"\n[hh] health healed: " + TextLib::floatToString(player->statistics.healthHealed, 0) +
			"\n[dtt] distance traveled: " + TextLib::floatToString(player->statistics.distanceTravelled, 0) +
			"\n[ek] enemies killed: " + TextLib::floatToString(player->statistics.enemiesKilled, 0) +
			"\n[spc] spells cast: " + TextLib::floatToString(player->statistics.spellsCast, 0) +
			"\n[ip] items picked: " + TextLib::floatToString(player->statistics.itemsPicked, 0) +
			"\n[iu] items used: " + TextLib::floatToString(player->statistics.itemsUsed, 0) +
			"\n[tgsm] total gold sum: " + TextLib::floatToString(player->statistics.totalGoldSum, 0) +
			"\n[tgst] total gold spent: " + TextLib::floatToString(player->statistics.totalGoldSpent, 0) +
			"\n[tip] total items purchased: " + TextLib::floatToString(player->statistics.totalItemsPurchased, 0) +
			"\n[tis] total items sold: " + TextLib::floatToString(player->statistics.totalItemsSold, 0) +
			"\n------------------------");

		std::string customData = "";
		for (auto& data : player->statistics.customData)
			customData += "\n" + data.field + ": " + TextLib::floatToString(data.value, 2);

		manager->log->append(customData + "\n------------------------");

		return true;
	}

	bool commandSetUnit(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() < 1)
			return false;

		Unit* unit = finder::unitFinder(manager, parameters.front());

		if (unit == nullptr)
			return false;

		/*debug area begin*/

		unit->model->enabled = false;

		/*debug area end*/
		return true;
	}

	bool commandSpawnUnit(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() <= 0)
			return false;

		std::vector<std::string> parameter = {};
		for (auto& parameterIndex : parameters)
			parameter.push_back(parameterIndex);

		std::string unitFile = finder::datafileFinder(finder::DatafileType::dftUnit, parameter.at(0));

		if (unitFile == "")
			return false;

		int owner = 2;
		if (parameter.size() > 1)
			owner = boost::lexical_cast<int>(parameter.at(1));

		Unit* unitIndex = new Unit(unitFile,
									manager->getMousePosition(),
									owner,
									manager);

		if (parameter.size() > 2)
			unitIndex->setName(parameter.at(2));
		if (parameter.size() > 3)
			unitIndex->group = boost::lexical_cast<int>(parameter.at(3));
		if (parameter.size() > 4)
			unitIndex->summonedPortal = boost::lexical_cast<int>(parameter.at(4));
		if (parameter.size() > 5)
			unitIndex->itemDrops.emplace_back(parameter.at(5));

		unitIndex->intelligence->moveAttack = true;
		manager->addUnit(*unitIndex);

		return true;
	}

	bool commandSpawnItem(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() <= 0)
			return false;

		std::vector<std::string> parameter = {};
		for (auto& parameterIndex : parameters)
			parameter.push_back(parameterIndex);

		std::string itemFile = finder::datafileFinder(finder::DatafileType::dftItem, parameter.at(0));

		if (itemFile == "")
			return false;

		Item* item = new Item(itemFile,
							  manager->getMousePosition(),
							  manager);

		item->naturalSpawn = true;
		manager->addItem(*item);

		return true;
	}

	bool commandExecuteCopyboardCommand(std::list<std::string> parameters, Manager* manager)
	{
		return true;
	}

	bool commandChangeMap(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.size() <= 0)
			return false;

		std::vector<std::string> parameter = {};
		for (auto& parameterIndex : parameters)
			parameter.push_back(parameterIndex);

		manager->moveStage = true;
		manager->stageName = parameter.at(0);
		manager->spawnerIndex = 0;

		if (parameter.size() > 1)
			manager->spawnerIndex = boost::lexical_cast<int>(parameter.at(1));

		return true;
	}

	bool commandShow(std::list<std::string> parameters, Manager* manager)
	{
		if (parameters.front() == "fps")
			manager->hud->showFps = !manager->hud->showFps;
		else if (parameters.front() == "vertexSight" || parameters.front() == "vs")
			manager->globalSettings.showVertexSight = !manager->globalSettings.showVertexSight;
		else if (parameters.front() == "polygonsSight" || parameters.front() == "ps")
			manager->globalSettings.showPolygonsSight = !manager->globalSettings.showPolygonsSight;
		else if (parameters.front() == "mapEdges" || parameters.front() == "me")
			manager->globalSettings.showMapEdges = !manager->globalSettings.showMapEdges;
		else if (parameters.front() == "fog")
			manager->globalSettings.fog = !manager->globalSettings.fog;
		else if (parameters.front() == "stats" || parameters.front() == "st")
		{
			manager->hud->layoutVisibility.info = !manager->hud->layoutVisibility.info;
			manager->hud->layoutVisibility.portrait = !manager->hud->layoutVisibility.portrait;
		}

		return true;
	}

	bool commandResetAchievements(std::list<std::string> parameters, Manager* manager)
	{
		achievements::resetAllAchievements(manager);
		return true;
	}
}
