#include "sight.hpp"
#include "../manager.hpp"
#include "../unit/unit.hpp"
#include "../library/mathLib.hpp"
#include "../external/SimpleCollisionDetection/Collision.h"
#include <iostream>
#include <boost/geometry/geometries/geometries.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/segment.hpp> 
#include <boost/geometry/algorithms/intersection.hpp>

Sight::Sight()
{
    this->edgeCollision = true;
    this->lineLimit = 20;
    this->timeElapsed = 0.f;
    this->timeInterval = 0.1f;
    this->nearestProp = 0.f;
    this->color = sf::Color(255, 200, 100, 5);
    this->polygon = new sf::ConvexShape();
}

Sight::~Sight()
{
    delete this->polygon;
}

bool Sight::entityRadiusSighted(sf::FloatRect bounds, sf::Vector2f position)
{
    return this->polygon->getGlobalBounds().intersects(bounds);
}

bool Sight::entitySighted(sf::FloatRect bounds, sf::Vector2f position)
{
    if (!this->polygon->getGlobalBounds().intersects(bounds))
        return false;

    std::vector<Edge> unitPoints;
    unitPoints.clear();

    unitPoints.emplace_back(Edge{sf::Vector2f(bounds.left, bounds.top),
                                 sf::Vector2f(bounds.left + bounds.width, bounds.top) });

    unitPoints.emplace_back(Edge{sf::Vector2f(bounds.left, bounds.top),
                                 sf::Vector2f(bounds.left, bounds.top + bounds.height) });

    unitPoints.emplace_back(Edge{sf::Vector2f(bounds.left, bounds.top + bounds.height),
                                 sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height) });

    unitPoints.emplace_back(Edge{sf::Vector2f(bounds.left + bounds.width, bounds.top),
                                 sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height) });

    typedef boost::geometry::model::d2::point_xy<double> Point;
    typedef boost::geometry::model::segment<Point> Segment;

    for (auto& point : this->polygonPoints)
    {
        Segment lineSight(Point(position.x, position.y), Point(point.position.x, point.position.y));

        for (auto& edge : unitPoints)
        {
            Segment edgeLine(Point(edge.positionBegin.x, edge.positionBegin.y), Point(edge.positionEnd.x, edge.positionEnd.y));
            std::vector<Point> result;
            boost::geometry::intersection(lineSight, edgeLine, result);

            if (result.size() > 0)
            {
                return true;
                break;
            }
        }
    }

    return false;
}

bool Sight::targetSighted(Unit* unit, sf::Vector2f position, bool hudOwner)
{
    return this->modelSighted(unit->model, position, hudOwner);
}

bool Sight::modelSighted(Model* model, sf::Vector2f position, bool hudOwner)
{
    bool sighted = this->entitySighted(model->sprite->getGlobalBounds(), position);

    if (hudOwner && sighted && !model->sightVisible)
    {
        model->sightVisible = true;
        model->fadeIn();
    }
    else if (hudOwner && !sighted && model->sightVisible)
    {
        model->sightVisible = false;
        model->fadeOut();
    }

    return sighted;
}

bool Sight::update(Manager* manager, sf::Vector2f position, float sightDistance, float time)
{
    if (manager->globalSettings.showVertexSight)
        for (int index = 0; index < this->polygonPoints.size(); index++)
        {
            sf::Vertex line[] =
            {
                sf::Vertex(sf::Vector2f(position)),
                sf::Vertex(sf::Vector2f(this->polygonPoints[index].position))
            };

            line->color = sf::Color::Red;

            manager->window->draw(line, 2, sf::Lines);
        }

    this->timeElapsed += time;
    if (this->timeElapsed >= this->timeInterval)
        this->timeElapsed = 0.f;
    else
        return false;

    this->polygonPoints.clear();

    float distance = sightDistance;
    this->nearestProp = 0.f;

    for (int index = 0; index < this->lineLimit; index++)
    {
        float angle = 360.f / this->lineLimit * index;

        sf::Vector2f positionLine = MathLib::getPoint(position, angle, distance);

        typedef boost::geometry::model::d2::point_xy<double> Point;
        typedef boost::geometry::model::segment<Point> Segment;

        Segment lineSight(Point(position.x, position.y), Point(positionLine.x, positionLine.y));
        float distanceLine = distance;

        if (this->edgeCollision)
            for (auto& edge : manager->worldMap->edges)
            {
                Segment edgeLine(Point(edge.positionBegin.x, edge.positionBegin.y), Point(edge.positionEnd.x, edge.positionEnd.y));
                std::vector<Point> result;
                boost::geometry::intersection(lineSight, edgeLine, result);

                sf::Vector2f positionCurrent = positionLine;

                if (result.size() > 0)
                {
                    positionCurrent = sf::Vector2f(result.at(0).x(), result.at(0).y());
                    float distanceCurrent = MathLib::getDistance(position, positionCurrent);
                    this->nearestProp = distanceCurrent < this->nearestProp || this->nearestProp <= 0.f ? distanceCurrent : this->nearestProp;

                    if (distanceLine > distanceCurrent)
                    {
                        positionLine = positionCurrent;
                        distanceLine = distanceCurrent;
                    }                  
                }   
            }

        this->polygonPoints.push_back({ angle, positionLine });
    }

    this->polygon->setPointCount(this->lineLimit);
    this->polygon->setFillColor(this->color);
   
    for (int index = 0; index < this->polygonPoints.size(); index++)
        this->polygon->setPoint(index, this->polygonPoints[index].position);

    return true;
}