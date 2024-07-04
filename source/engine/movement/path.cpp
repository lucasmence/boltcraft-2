#include "path.hpp"
#include "movement.hpp"
#include "../manager.hpp"
#include "../library/mathLib.hpp"

PathNode::PathNode()
{
	this->parent = nullptr;
	this->available = false;
	this->neighbours.clear();
	this->distanceStart = 0.f;
	this->distanceEnd = 0.f;
	this->axis = sf::Vector2i(0, 0);
	this->area = sf::FloatRect(0.f, 0.f, 0.f, 0.f);
}

PathNode::~PathNode()
{
	this->parent = nullptr;
	this->available = false;
	this->neighbours.clear();
	this->distanceStart = 0.f;
	this->distanceEnd = 0.f;
	this->axis = sf::Vector2i(0, 0);
	this->area = sf::FloatRect(0.f, 0.f, 0.f, 0.f);
}

bool PathManager::load(Manager* manager, Movement* movement)
{
	return true;
}

bool PathManager::free()
{
	return true;
}

std::shared_ptr<PathNode> PathManager::getNodeByAxis(std::list<std::shared_ptr<PathNode>>& list, sf::Vector2i axis)
{
	if (axis.x < 0 || axis.y < 0)
		return nullptr;

	std::shared_ptr<PathNode> node = nullptr;

	for (auto& nodeIndex : list)
		if (node == nullptr && nodeIndex->axis == axis)
		{
			node = nodeIndex;
			break;
		}

	return node;
}

std::shared_ptr<PathNode> PathManager::getNodeClosest(std::list<std::shared_ptr<PathNode>>& list, Movement *movement, sf::Vector2f position)
{
	std::shared_ptr<PathNode> node = nullptr;
	float distanceNearest = 0.f;

	for (auto& nodeIndex : list)
	{
		float distanceCurrent = movement->getDistance(MathLib::getAreaCenter(nodeIndex->area), position);
		if (node == nullptr || distanceCurrent < distanceNearest)
		{
			node = nodeIndex;
			distanceNearest = distanceCurrent;
		}
	}
		
	return node;
}

int PathManager::checkNodesExistence(std::list<std::shared_ptr<PathNode>>& list, std::vector<sf::Vector2i> axisList)
{
	int size = 0;

	for (auto& axis : axisList)
	{
		std::shared_ptr<PathNode> node = this->getNodeByAxis(list, axis);
		if (node != nullptr)
			size++;
	}

	return size;
}

std::list<std::shared_ptr<PathNode>> PathManager::getNeighbours(std::list<std::shared_ptr<PathNode>>& list, std::shared_ptr<PathNode> node, std::list<std::shared_ptr<PathNode>> exceptions)
{
	std::list<std::shared_ptr<PathNode>> neighbours;
	neighbours.clear();

	/*primary nodes - cross direction*/

	if (node == nullptr)
		return neighbours;

	sf::Vector2i directionNorth(node->axis.x, node->axis.y - 1);
	sf::Vector2i directionSouth(node->axis.x, node->axis.y + 1);
	sf::Vector2i directionWest(node->axis.x - 1, node->axis.y);
	sf::Vector2i directionEast(node->axis.x + 1, node->axis.y);

	std::shared_ptr<PathNode> nodeNorth = this->getNodeByAxis(list, directionNorth);
	std::shared_ptr<PathNode> nodeSouth = this->getNodeByAxis(list, directionSouth);
	std::shared_ptr<PathNode> nodeWest = this->getNodeByAxis(list, directionWest);
	std::shared_ptr<PathNode> nodeEast = this->getNodeByAxis(list, directionEast);

	/*secondary nodes - diagonal direction*/

	sf::Vector2i directionNorthwest(node->axis.x - 1, node->axis.y - 1);
	sf::Vector2i directionNortheast(node->axis.x + 1, node->axis.y - 1);
	sf::Vector2i directionSouthwest(node->axis.x - 1, node->axis.y + 1);
	sf::Vector2i directionSoutheast(node->axis.x + 1, node->axis.y + 1);

	std::shared_ptr<PathNode> nodeNorthwest = nullptr;
	std::shared_ptr<PathNode> nodeNortheast = nullptr;
	std::shared_ptr<PathNode> nodeSouthwest = nullptr;
	std::shared_ptr<PathNode> nodeSoutheast = nullptr;

	if (nodeNorth != nullptr && nodeWest != nullptr)
		nodeNorthwest = this->getNodeByAxis(list, directionNorthwest);
	if (nodeNorth != nullptr && nodeEast != nullptr)
		nodeNortheast = this->getNodeByAxis(list, directionNortheast);
	if (nodeSouth != nullptr && nodeWest != nullptr)
		nodeSouthwest = this->getNodeByAxis(list, directionSouthwest);
	if (nodeSouth != nullptr && nodeEast != nullptr)
		nodeSoutheast = this->getNodeByAxis(list, directionSoutheast);

	/*node validation*/
	if (nodeNorth != nullptr)
		neighbours.emplace_back(nodeNorth);
	if (nodeSouth != nullptr)
		neighbours.emplace_back(nodeSouth);
	if (nodeWest != nullptr)
		neighbours.emplace_back(nodeWest);
	if (nodeEast != nullptr)
		neighbours.emplace_back(nodeEast);
	if (nodeNorthwest != nullptr)
		neighbours.emplace_back(nodeNorthwest);
	if (nodeNortheast != nullptr)
		neighbours.emplace_back(nodeNortheast);
	if (nodeSouthwest != nullptr)
		neighbours.emplace_back(nodeSouthwest);
	if (nodeSoutheast != nullptr)
		neighbours.emplace_back(nodeSoutheast);

	/*validating neighbours*/
	neighbours.erase(std::remove_if(neighbours.begin(),
									neighbours.end(),
									[](std::shared_ptr<PathNode> pathNode) {return pathNode->parent != nullptr;}),
									neighbours.end());

	for (auto& nodeIndex : neighbours)
		nodeIndex->parent = node;

	neighbours = this->removeExceptions(neighbours, exceptions);

	return neighbours;
}

std::shared_ptr<PathNode> PathManager::nextNode(Movement* movement,
												std::shared_ptr<PathNode> currentNode,
												std::shared_ptr<PathNode> nodeStart, 
												std::shared_ptr<PathNode> nodeEnd, 
												std::list<std::shared_ptr<PathNode>>& list, 
												std::list<std::shared_ptr<PathNode>>& listOpen,
												std::list<std::shared_ptr<PathNode>>& listClosed, 
												std::list<std::shared_ptr<PathNode>> exceptions)
{
	if (currentNode == nullptr)
		return nullptr;

	list.remove(currentNode);
	listOpen.remove(currentNode);
	listClosed.emplace_back(currentNode);

	std::list<std::shared_ptr<PathNode>> neighbours = this->getNeighbours(list, currentNode, exceptions);

	for (auto& nodeIndex : neighbours)
	{
		nodeIndex->distanceStart = movement->getDistance(sf::Vector2f(nodeIndex->area.left, nodeIndex->area.top), sf::Vector2f(nodeStart->area.left, nodeStart->area.top));
		nodeIndex->distanceEnd = movement->getDistance(sf::Vector2f(nodeIndex->area.left, nodeIndex->area.top), sf::Vector2f(nodeEnd->area.left, nodeEnd->area.top));
		listOpen.emplace_back(nodeIndex);
	}
		
	neighbours.clear();

	std::shared_ptr<PathNode> node = nullptr;
	for (auto& nodeIndex : listOpen)
		if (node == nullptr)
			node = nodeIndex;
		else if ((node->distanceStart + node->distanceEnd) > (nodeIndex->distanceStart + nodeIndex->distanceEnd))
			node = nodeIndex;

	return node;
}

std::list<std::shared_ptr<PathNode>> PathManager::getTerrainPath(std::shared_ptr<PathNode> nodeLast, std::shared_ptr<PathNode> nodeStart, Manager* manager)
{
	std::list<std::shared_ptr<PathNode>> terrainPath;
	terrainPath.clear();

	std::shared_ptr<PathNode> node = nodeLast;
	do 
	{
		if (node == nullptr)
			continue;
		if (node == nodeStart || !node->available)
			continue;

		if (this->pathShow)
		{
			SpecialEffect* nodeSfx = new SpecialEffect(manager, true, false, SpecialEffectType::setShape);
			nodeSfx->shape = new sf::RectangleShape(manager->pathNodeDimension);
			nodeSfx->shape->setOrigin(sf::Vector2f(manager->pathNodeDimension.x / 12.f, manager->pathNodeDimension.y / 12.f));
			nodeSfx->shape->setPosition(MathLib::getAreaCenter(node->area));
			nodeSfx->shape->setFillColor(sf::Color(255, 255, 0, 50));
			nodeSfx->limitedTime = true;
			nodeSfx->fade = true;
			nodeSfx->timeLimitMax = 0.33f;
			manager->addSpecialEffect(*nodeSfx);
		}

		terrainPath.insert(terrainPath.begin(), node);
		node = node->parent;

	} while (node != nodeStart && node != nullptr);

	return terrainPath;
}

std::list<std::shared_ptr<PathNode>> PathManager::movePath(Manager* manager, Movement* movement, sf::Vector2f positionBegin, sf::Vector2f positionEnd, std::list<std::shared_ptr<PathNode>> exceptions)
{
	std::list<std::shared_ptr<PathNode>> pathFinal;
	pathFinal.clear();

	std::list<std::shared_ptr<PathNode>> nodesAvailable;
	std::list<std::shared_ptr<PathNode>> nodesOpen;
	std::list<std::shared_ptr<PathNode>> nodesClosed;
	nodesAvailable.clear();
	nodesOpen.clear();
	nodesClosed.clear();

	std::shared_ptr<PathNode> nodeStart = nullptr;
	std::shared_ptr<PathNode> nodeEnd = nullptr;

	/*getting the nodemap*/
	/*discover node from start/end*/
	for (auto& node : manager->pathNodes)
	{
		std::shared_ptr<PathNode> nodeIndex(new PathNode);
		nodeIndex->distanceStart = INFINITY;
		nodeIndex->distanceEnd = INFINITY;
		nodeIndex->neighbours.clear();
		nodeIndex->parent = nullptr;
		nodeIndex->axis = node->axis;
		nodeIndex->area = node->area;
		nodeIndex->available = node->available;

		if (nodeIndex->available)
		{
			nodesAvailable.emplace_back(nodeIndex);

			if (nodeIndex->area.contains(positionBegin) && nodeStart == nullptr)
				nodeStart = nodeIndex;
			if (nodeIndex->area.contains(positionEnd) && nodeEnd == nullptr)
				nodeEnd = nodeIndex;
		}
	}

	if (nodeStart == nullptr)
		nodeStart = this->getNodeClosest(nodesAvailable, movement, positionBegin);
	if (nodeEnd == nullptr)
		nodeEnd = this->getNodeClosest(nodesAvailable, movement, positionEnd);

	if (nodeStart == nullptr || nodeEnd == nullptr)
		return pathFinal;

	/*a* algorithm*/

	std::shared_ptr<PathNode> node = nodeStart;

	nodesAvailable = this->removeExceptions(nodesAvailable, exceptions);

	while (node != nodeEnd && node != nullptr)
		node = this->nextNode(movement, node, nodeStart, nodeEnd, nodesAvailable, nodesOpen, nodesClosed, exceptions);

	/*get terrain from nodes*/

	pathFinal = this->getTerrainPath(node, nodeStart, manager);

	nodesAvailable.clear();
	nodesOpen.clear();
	nodesClosed.clear();

	return pathFinal;
}

bool PathManager::clearPath(std::list<std::shared_ptr<PathNode>>& list, sf::FloatRect area)
{

	return true;
}

std::list<std::shared_ptr<PathNode>> PathManager::getExceptions(Manager* manager, sf::FloatRect body, std::list<std::shared_ptr<PathNode>> exceptions)
{
	for (auto& node : manager->pathNodes)
		if (node->area.intersects(body))
		{
			bool nodeFound = false;

			for (auto& nodeException : exceptions)
				if (node->area == nodeException->area)
				{
					nodeFound = true;
					break;
				}

			if (!nodeFound)
				exceptions.emplace_back(node);
		}	

	return exceptions;
}

std::list<std::shared_ptr<PathNode>> PathManager::removeExceptions(std::list<std::shared_ptr<PathNode>> list, std::list<std::shared_ptr<PathNode>> exceptions)
{
	for (auto& node : exceptions)
		list.erase(std::remove_if(list.begin(),
                                  list.end(),
								  [node](std::shared_ptr<PathNode> nodeIndex) {return nodeIndex->area == node->area; }),
							      list.end());
	return list;
}