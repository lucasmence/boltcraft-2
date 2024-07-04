#include <string>
#include <list>

#pragma once

#ifndef SCRIPT_HPP
#define SCRIPT_HPP

class Manager;

namespace script
{
	enum class CommandType 
	
	{
		ctNone, 
		ctSetExp, 
		ctSetGold, 
		ctChangeUnit, 
		ctReloadUnit, 
		ctResetUnit, 
		ctGetPositionUnit, 
		ctShowStatistics, 
		ctSetUnit, 
		ctSpawnUnit,
		ctExecuteCopyboardCommand,
		ctChangeMap,
		ctShow,
		ctResetAchievements,
		ctHostGame,
		ctJoinGame,
		ctMessage,
		ctSpawnItem
	};

	bool execute(std::string command, Manager* manager);
	bool checkPrefix(std::string command);
	std::list<std::string> getParameters(std::string command);
	bool runCommand(CommandType type, std::list<std::string> parameters, Manager* manager);
	CommandType getCommandType(std::string parameter);

	bool commandSetExp(std::list<std::string> parameters, Manager* manager);
	bool commandSetGold(std::list<std::string> parameters, Manager* manager);
	bool commandChangeUnit(std::list<std::string> parameters, Manager* manager, bool verifiedFile = false);
	bool commandReloadUnit(std::list<std::string> parameters, Manager* manager);
	bool commandResetUnit(std::list<std::string> parameters, Manager* manager);
	bool commandGetPositionUnit(std::list<std::string> parameters, Manager* manager);
	bool commandShowStatistics(std::list<std::string> parameters, Manager* manager);
	bool commandSetUnit(std::list<std::string> parameters, Manager* manager);
	bool commandSpawnUnit(std::list<std::string> parameters, Manager* manager);
	bool commandSpawnItem(std::list<std::string> parameters, Manager* manager);
	bool commandExecuteCopyboardCommand(std::list<std::string> parameters, Manager* manager);
	bool commandChangeMap(std::list<std::string> parameters, Manager* manager);
	bool commandShow(std::list<std::string> parameters, Manager* manager);
	bool commandResetAchievements(std::list<std::string> parameters, Manager* manager);
}

#endif
