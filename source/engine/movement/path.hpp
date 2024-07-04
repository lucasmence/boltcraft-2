#include <iostream>
#include <list>
#include <vector>
#include <memory>
#include "../world/terrain.hpp"

#pragma once

#ifndef PATH_HPP
#define PATH_HPP

class PathNode
{
public:
	std::shared_ptr<PathNode> parent;
	bool available;
	std::vector<std::shared_ptr<PathNode>> neighbours;
	float distanceStart;
	float distanceEnd;
	sf::Vector2i axis;
	sf::FloatRect area;

	PathNode();
	~PathNode();
};

class Manager;

class Movement;

class PathManager
{

public:
	bool execute;
	bool pathShow;

	bool load(Manager *manager, Movement *movement);
	bool free();

	std::list<std::shared_ptr<PathNode>> movePath(Manager* manager, Movement* movement, sf::Vector2f positionBegin, sf::Vector2f positionEnd, std::list<std::shared_ptr<PathNode>> exceptions = {});
	std::list<std::shared_ptr<PathNode>> getNeighbours(std::list<std::shared_ptr<PathNode>>& list, std::shared_ptr<PathNode> node, std::list<std::shared_ptr<PathNode>> exceptions = {});
	std::shared_ptr<PathNode> getNodeByAxis(std::list<std::shared_ptr<PathNode>>& list, sf::Vector2i axis);
	std::shared_ptr<PathNode> getNodeClosest(std::list<std::shared_ptr<PathNode>>& list, Movement* movement, sf::Vector2f position);
	std::shared_ptr<PathNode> nextNode(Movement* movement,
					   std::shared_ptr<PathNode> currentNode,
					   std::shared_ptr<PathNode> nodeStart,
					   std::shared_ptr<PathNode> nodeEnd,
					   std::list<std::shared_ptr<PathNode>>& list,
				       std::list<std::shared_ptr<PathNode>>& listOpen,
					   std::list<std::shared_ptr<PathNode>>& listClosed, 
					   std::list<std::shared_ptr<PathNode>> exceptions = {});
	std::list<std::shared_ptr<PathNode>> getTerrainPath(std::shared_ptr<PathNode> nodeLast, std::shared_ptr<PathNode> nodeStart, Manager* manager);
	bool clearPath(std::list<std::shared_ptr<PathNode>>& list, sf::FloatRect area);
	int checkNodesExistence(std::list<std::shared_ptr<PathNode>>& list, std::vector<sf::Vector2i> axisList);
	std::list<std::shared_ptr<PathNode>> getExceptions(Manager* manager, sf::FloatRect body, std::list<std::shared_ptr<PathNode>> exceptions);
	std::list<std::shared_ptr<PathNode>> removeExceptions(std::list<std::shared_ptr<PathNode>> list, std::list<std::shared_ptr<PathNode>> exceptions);

};


#endif // PATH_HPP
