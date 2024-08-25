#include <cmath>
#include <iostream>
#include "path.hpp"
#include "../object/object.hpp"
#define M_PI 3.14159265358979323846

#pragma once

#ifndef MOVEMENT_HPP
#define MOVEMENT_HPP

enum class MovementType {mtLinear, mtCircular};

struct MovementCircularProperties
{
    float speed = 1.f;
    float angle = 0.f;
    float radius = 0.f;
    float radiusMax = 0.f;
    float radiusSpeed = 0.f;
    sf::Vector2f initialPosition;
};

class Manager;

class Unit;

class Movement
{
private:
    int pointX;
    int pointY;
    float angle = 0.f;
    float movementSpeed = 0.15f;
    float movementSpeedBonus = 0.f;
    bool moving = false;
    bool infiniteMove = false;

public:
    Unit *unit;
    Manager* manager;
    std::list<std::shared_ptr<PathNode>> pathTerrain;
    std::list<std::shared_ptr<PathNode>> pathTerrainBackup;
    std::list<std::shared_ptr<PathNode>> exceptions;
    PathManager pathManager;

    float stuckTime;
    float movementSpeedX = 0.f;
    float movementSpeedY = 0.f;
    float rangeMinimum;
    float rangeMinimumDefault;
    float rangeMinimumInfinite;
    float rangeMinimumPath;
    float distancePathMinimum;
    float speedFactor;
    float pathBlockCooldown;
    float pathfindingCooldown;

    bool isProjectile = false;
    bool propCollided = false;
    bool infiniteRevert = false;
    bool usePath;

    sf::Vector2f dimension;
    sf::Vector2f currentPathPosition;
    sf::Vector2f movementSpeedModifier;
    sf::Vector2f finalPointPath;
    sf::Vector2f lastSafePath;   
    
    Movement(Unit *unit = nullptr);
    ~Movement();

    MovementType movementType = MovementType::mtLinear;
    MovementCircularProperties circularProperties;

    void moveLoop(sf::Sprite *sprite);
    void moveLinearDirect(sf::Sprite *sprite);
    void moveCircular(sf::Sprite *sprite);
    void moveLinearMirror(sf::Sprite *sprite, sf::Vector2f position, float movementSpeed, float angle);

    bool clearPathNode();

    void setPoint(sf::Sprite *sprite, sf::Vector2f point, float speedFactor = 1.f);
    void setPointMissile(sf::Sprite *sprite, sf::Vector2f pointBegin, sf::Vector2f pointEnd);
    void setDirectPoint(sf::Sprite *sprite, sf::Vector2f point);
    bool setPointPath(sf::Sprite* sprite);
    void setMovementSpeed(float movementSpeed);
    float getMovementSpeed();
    void setMovementSpeedBonus(float movementSpeed);
    float getMovementSpeedBonus();
    float getMovementSpeedTotal();
    float getAngle();
    float getAngleUnit();
    void setAngle(float const value);
    bool getMoving();
    void setMoving(bool const moving);
    bool getInfiniteMove();
    void setInfiniteMove(bool const infiniteMove);
    bool checkPathUpdateNeeded(sf::Vector2f point);

    void knockback(sf::Sprite* sprite, sf::Vector2f basePosition, bool powered = false);
    void knockbackGlobal(sf::Sprite* sprite, sf::Vector2f worldSize);
    float calculateAngle(sf::Vector2f startPoint, sf::Vector2f endPoint);
    bool updateAngle(sf::Vector2f position, sf::Vector2f point);
    sf::Vector2f getPointDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition, float range, bool directPoint = false);
    float getDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition);
    sf::Vector2f getPoint();
    void setLocationPoint(sf::Vector2i point);
    bool checkAvailableTerrain(sf::Vector2f position);
    bool checkCollisionMove(sf::Vector2f positionInitial);
    bool checkCollision(float timer);
};

#endif
