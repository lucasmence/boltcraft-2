#include "movement.hpp"
#include "../external/SimpleCollisionDetection/Collision.h"
#include "../combat/stats.hpp"
#include "../unit/unit.hpp"
#include "../sfx/specialEffect.hpp"
#include "../library/mathLib.hpp"
#include "../manager.hpp"

Movement::Movement(Unit *unit)
{
    this->unit = unit;
    this->pathTerrain.clear();
    this->pathTerrainBackup.clear();
    this->pointX;
    this->pointY;
    this->angle = 270.f;
    this->movementSpeed = 0.15f;
    this->movementSpeedBonus = 0.f;
    this->moving = false;
    this->infiniteMove = false;
    this->infiniteRevert = false;
    this->movementSpeedX = 0.f;
    this->movementSpeedY = 0.f;
    this->stuckTime = 0.f;
    this->rangeMinimum = 0.f;
    this->rangeMinimumDefault = 3.f;
    this->rangeMinimumInfinite = 15.f;
    this->rangeMinimumPath = 3.f;
    this->distancePathMinimum = 3.f;
    this->speedFactor = 1.f;
    this->pathBlockCooldown = 0.f;
    this->pathfindingCooldown = 0.f;
    this->propCollided = false;
    this->isProjectile = false;
    this->pathManager.execute = false;
    this->manager = this->unit ? this->unit->manager : nullptr;
    this->pathManager.pathShow = this->manager ? this->manager->globalSettings.pathShow : false;
    this->usePath = true;
    this->lastSafePath = sf::Vector2f(0.f, 0.f);
    this->movementSpeedModifier = sf::Vector2f(1.f, 1.f);
    this->finalPointPath = sf::Vector2f(0.f, 0.f);
    this->pointX = 0.f;
    this->pointY = 0.f;  
    this->exceptions = {};
}

Movement::~Movement()
{
    this->unit = nullptr;
}

void Movement::setDirectPoint(sf::Sprite *sprite, sf::Vector2f point)
{
    this->pointX = point.x;
    this->pointY = point.y;
    this->moving = true;

    if (this->infiniteMove)
        this->rangeMinimum = this->rangeMinimumInfinite;
    else if (this->usePath)
        this->rangeMinimum = this->rangeMinimumPath;
    else
        this->rangeMinimum = this->rangeMinimumDefault;

    sf::Vector2f startPoint(sprite->getPosition().x + sprite->getGlobalBounds().width * 0.5f,
                            sprite->getPosition().y + sprite->getGlobalBounds().width * 0.5f);

    sf::Vector2f endPoint(this->pointX, this->pointY);

    this->angle = calculateAngle(startPoint, endPoint);

    this->infiniteRevert = false;
    this->movementSpeedX = 0;
    this->movementSpeedY = 0;
}

bool Movement::checkAvailableTerrain(sf::Vector2f position)
{
    for (auto& prop : this->manager->props)
        if (prop->model->sprite->getGlobalBounds().contains(position))
        {
            return false;
            break;
        }     
    return true;
}

bool Movement::setPointPath(sf::Sprite* sprite)
{
    if (this->pathTerrain.size() <= 0 || !this->usePath || this->pathBlockCooldown > 0.f)
        return false;

    if (this->unit != nullptr)
        this->lastSafePath = this->unit->model->getPosition(PositionRegion::prDefault);

    if (this->pathTerrain.size() <= 0)
        return true;

    this->setDirectPoint(sprite, sf::Vector2f(this->pathTerrain.front()->area.left + this->pathTerrain.front()->area.width / 2.f, 
                                              this->pathTerrain.front()->area.top + this->pathTerrain.front()->area.height / 2.f));

    this->pathTerrain.pop_front();

    return true;
}

bool Movement::clearPathNode()
{
    this->pathTerrain.clear();
    this->pathTerrainBackup.clear();

    return true;
}

bool Movement::checkPathUpdateNeeded(sf::Vector2f point)
{
    if (this->pathTerrain.size() <= 0)
        return true;

    return (!this->pathTerrain.back()->area.contains(point));
}

void Movement::setPoint(sf::Sprite* sprite, sf::Vector2f point, float speedFactor)
{
    if (this->pathBlockCooldown > 0.f)
        return;

    this->speedFactor = speedFactor;

    if (!this->usePath || (this->usePath && this->getDistance(MathLib::getAreaCenter(sprite->getGlobalBounds()), point) < this->distancePathMinimum))
        this->setDirectPoint(sprite, point);
    else if (this->pathfindingCooldown <= 0.f && !this->pathManager.execute && this->usePath && (!this->getMoving() || this->checkPathUpdateNeeded(point)))
    {
        this->pathfindingCooldown = this->manager->globalSettings.pathfindingCooldown;
        sf::Vector2f position(sprite->getPosition().x + (sprite->getGlobalBounds().width / 2.f), sprite->getPosition().y + (sprite->getGlobalBounds().height / 2.f));
        this->finalPointPath = point;
        this->pathManager.execute = true;
        this->clearPathNode();
        this->pathTerrain = this->pathManager.movePath(this->manager, this, position, point, this->exceptions);
        this->pathTerrainBackup = this->pathTerrain;

        if (this->pathTerrain.size() <= 0)
        {
            this->exceptions.clear();
            this->pathBlockCooldown = 0.4f;
        }

        this->setPointPath(sprite);
        this->pathManager.execute = false;  
    }  
}

void Movement::setPointMissile(sf::Sprite *sprite, sf::Vector2f pointBegin, sf::Vector2f pointEnd)
{
    this->isProjectile = true;
    this->pointX = pointEnd.x;
    this->pointY = pointEnd.y;
    this->moving = true;

    if (this->infiniteMove)
        this->rangeMinimum = this->rangeMinimumInfinite;
    else
        this->rangeMinimum = this->rangeMinimumDefault;

    sf::Vector2f startPoint(pointBegin.x,
                            pointBegin.y);

    sf::Vector2f endPoint(this->pointX, this->pointY);

    this->angle = calculateAngle(startPoint, endPoint);

    this->infiniteRevert = false;
    this->movementSpeedX = 0;
    this->movementSpeedY = 0;
}

void Movement::moveLinearMirror(sf::Sprite *sprite, sf::Vector2f position, float movementSpeed, float angle)
{
    sprite->setPosition(MathLib::getPoint(sprite->getPosition(), angle, movementSpeed / 100.f));
}

void Movement::moveLinearDirect(sf::Sprite *sprite)
{
    if (!this->getMoving())
        return;

    sf::Vector2f position = sprite->getPosition();

    if (this->usePath)
        position = sf::Vector2f(position.x + (sprite->getGlobalBounds().width / 2.f), position.y + (sprite->getGlobalBounds().height / 2.f));

    float diferenceX = (position.x - this->pointX);
    float diferenceY = (position.y - this->pointY);

    sf::Vector2f point(this->pointX, this->pointY);

    if (diferenceX < 0.f)
    {
        diferenceX = diferenceX * -1.f;
        if (!this->isProjectile)
            point.x -= (sprite->getGlobalBounds().width / 2.f);
    }
    else if (!this->isProjectile)
        point.x -= (sprite->getGlobalBounds().width / 2.f);

    if (diferenceY < 0.f)
    {
        diferenceY = diferenceY * -1.f;
        if (!this->isProjectile)
            point.y -= (sprite->getGlobalBounds().height / 2.f);
    }
    else if (!this->isProjectile)
        point.y -= (sprite->getGlobalBounds().height / 2.f);

    diferenceX = (sprite->getPosition().x - point.x);
    diferenceY = (sprite->getPosition().y - point.y);

    if (diferenceX < 0.f)
        diferenceX = diferenceX * -1.f;

    if (diferenceY < 0.f)
        diferenceY = diferenceY * -1.f;

    float speed = this->getMovementSpeedTotal();

    if (speed < 0.f)
        speed = 0.f;

    float movementX = speed * this->movementSpeedModifier.x;
    float movementY = speed * this->movementSpeedModifier.y;

    float distance = sqrt((diferenceY * diferenceY) + (diferenceX * diferenceX));

    sf::Vector2f movement(sprite->getPosition().x - point.x, sprite->getPosition().y - point.y);    
    sf::Vector2f direction(movement.x / distance, movement.y / distance);
    sf::Vector2f movementStep = direction * speed * -1.f;

    if ((distance <= this->rangeMinimum) && (this->infiniteMove) && (!this->infiniteRevert))
    {
        this->infiniteRevert = true;
        this->movementSpeedX = movementStep.x;
        this->movementSpeedY = movementStep.y;
    }

    if ((distance > this->rangeMinimum) || (this->infiniteMove))
    {
        sf::Vector2f positionInitial = sprite->getPosition();
        if (this->moving)
        {
            if (this->infiniteRevert)
            {
                movementX = this->movementSpeedX * this->movementSpeedModifier.x;
                movementY = this->movementSpeedY * this->movementSpeedModifier.y;

                sprite->move(movementX, movementY);
            }
            else
                sprite->move(movementStep);
        }
        else
            sprite->move(movementStep);

        this->checkCollisionMove(positionInitial);
                
    }
    else
    {
        this->moving = false;
        this->setPointPath(sprite);     
    }
        
}

bool Movement::checkCollision(float timer)
{
    if (!this->unit)
        return false;
    if (this->unit->ethereal)
        return false;

    float angleUnit = 0.f;
    unit->model->knockbacked = false;

    bool isMoving = true;

    this->unit->updateCollision();

    for (auto& wall : this->manager->portals)
        if (wall->regionFloat.intersects(unit->collisionBounds) && !unit->model->knockbacked && wall->type == PortalType::ptWall)
        {
            isMoving = false;
            unit->model->knockbacked = true;
            this->propCollided = true;
            this->setMoving(false);
            angleUnit = MathLib::getAngle(unit->model->sprite->getPosition(), unit->movement->getPoint());
            break;
        }

    if (isMoving)
        for (auto& propCollide : this->manager->props) 
            if (propCollide->model->sprite->getGlobalBounds().intersects(this->unit->collisionBounds))
                if (Collision::PixelPerfectTestModel(*this->unit->model, *propCollide->model))
                {
                    isMoving = false;
                    unit->model->knockbacked = true;
                    this->propCollided = true;
                    this->setMoving(false);
                    angleUnit = MathLib::getAngle(unit->model->sprite->getPosition(), unit->movement->getPoint());
                    break;
                }

    if (unit->model->knockbacked && !isMoving)
    {
        unit->movement->stuckTime += timer;
        unit->model->knockbacked = false;

        if (this->stuckTime >= 0.06f)
        {
            this->stuckTime = 0.f;
            unit->model->safePosition = this->manager->findNearestSafePosition(unit);
        }

        float push = 180.f * timer;
        if (push < 1.f)
            push = 1.f;
        if (push > 4.f)
            push = 4.f;

        unit->knockback(-100.f * push, unit->model->safePosition);
    }
    else
    {
        unit->lastMoveDirection = sf::Vector2f(0.f, 0.f);
        unit->model->safePosition = unit->model->getPosition(PositionRegion::prDefault);
        unit->movement->stuckTime = 0.f;
    }

    return true;
}

bool Movement::checkCollisionMove(sf::Vector2f positionInitial)
{
    if (!this->unit)
        return false;
    if (this->unit->ethereal)
        return false;
        
    float angleUnit = 0.f, angleProp = 0.f;
    unit->model->knockbacked = false;

    this->unit->updateCollision();

    this->propCollided = false;
    for (auto& wall : this->manager->portals)
        if (wall->regionFloat.intersects(unit->collisionBounds) && !unit->model->knockbacked && wall->type == PortalType::ptWall)
        {
            unit->model->knockbacked = true;
            this->propCollided = true;
            this->setMoving(false);
            unit->model->sprite->setPosition(positionInitial);
            angleUnit = MathLib::getAngle(unit->model->sprite->getPosition(), unit->movement->getPoint());
            angleProp = MathLib::getAngle(unit->movement->getPoint(), unit->model->sprite->getPosition());
            break;
        }

    if (!this->propCollided)
        for (auto& propCollide : this->manager->props)
            if (propCollide->model->sprite->getGlobalBounds().intersects(this->unit->collisionBounds))
                if (Collision::PixelPerfectTestModel(*this->unit->model, *propCollide->model))
                {
                    unit->model->knockbacked = true;
                    this->propCollided = true;
                    this->setMoving(false);
                    unit->model->sprite->setPosition(positionInitial);
                    angleUnit = MathLib::getAngle(unit->model->sprite->getPosition(), unit->movement->getPoint());
                    angleProp = MathLib::getAngle(propCollide->model->getPosition(PositionRegion::prCenter), unit->model->sprite->getPosition());
                    break;
                }
    if (this->unit->model->knockbacked && this->unit->intelligence->active && this->unit->intelligence->forcedMove <= 0.f)
    {      
        unit->model->safePosition = this->manager->findNearestSafePosition(unit);

        unit->knockback(-1024.f, unit->model->safePosition);

        this->unit->intelligence->forcedMove = 0.2f;
        this->unit->movePoint(MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prDefault),
                              angleProp,
                              MathLib::alwaysPositive(this->unit->model->sprite->getGlobalBounds().width * 2.f)), 1.f);  

        this->exceptions = this->pathManager.getExceptions(this->manager, this->unit->model->sprite->getGlobalBounds(), this->exceptions);

        return true;
    }

    if (this->unit->model->knockbacked && this->unit->hero && !this->unit->intelligence->active && this->unit->player->control->controlMode == ControlMode::cmDefault)
    {
        sf::Vector2f positionNewAreaX = MathLib::getPoint(unit->model->getPosition(PositionRegion::prCenter),
            MathLib::getAngleByDirection(sf::Vector2f(MathLib::getAngleDirection(angleUnit).x, 0.f)),
            MathLib::alwaysPositive(unit->model->sprite->getGlobalBounds().width));

        sf::Vector2f positionNewAreaY = MathLib::getPoint(unit->model->getPosition(PositionRegion::prCenter),
            MathLib::getAngleByDirection(sf::Vector2f(0.f, MathLib::getAngleDirection(angleUnit).y)),
            MathLib::alwaysPositive(unit->model->sprite->getGlobalBounds().height));

        sf::Vector2f pointOriginal = unit->movement->getPoint();
        bool xSide = false, ySide = false;

        if (this->manager->worldMap->checkAreaWalkable(sf::FloatRect(positionNewAreaX.x, positionNewAreaX.y,
            unit->model->sprite->getGlobalBounds().width / 4.f,
            unit->model->sprite->getGlobalBounds().height / 4.f)))
        {
            xSide = true;
            unit->movement->setMoving(true);
            unit->movement->setPoint(unit->model->sprite, sf::Vector2f(pointOriginal.x, unit->model->getPosition(PositionRegion::prCenter).y));
        }
        else
            unit->lastMoveDirection.x = 0.f;
        if (this->manager->worldMap->checkAreaWalkable(sf::FloatRect(positionNewAreaY.x, positionNewAreaY.y,
            unit->model->sprite->getGlobalBounds().width / 4.f,
            unit->model->sprite->getGlobalBounds().height / 4.f)))
        {
            ySide = true;
            unit->movement->setMoving(true);
            unit->movement->setPoint(unit->model->sprite, sf::Vector2f(unit->model->getPosition(PositionRegion::prCenter).x, pointOriginal.y));
        }
        else
            unit->lastMoveDirection.y = 0.f;

        if (xSide && ySide)
        {
            sf::Vector2f directionProp = MathLib::getAngleAnchorDirection(MathLib::getAngleAnchorNearest(angleUnit), false);

            if (directionProp.x == 1.f)
            {
                unit->knockback(-1024.f, MathLib::getPoint(unit->model->getPosition(PositionRegion::prCenter),
                                        -MathLib::getAngleByDirection(sf::Vector2f(0.f, MathLib::getAngleDirection(angleUnit).y)),
                                         MathLib::alwaysPositive(unit->model->sprite->getGlobalBounds().height)));
                unit->movement->setPoint(unit->model->sprite, sf::Vector2f(pointOriginal.x, unit->model->getPosition(PositionRegion::prCenter).y));
            }
                
            else if (directionProp.y == 1.f)
            {
                unit->knockback(-1024.f, MathLib::getPoint(unit->model->getPosition(PositionRegion::prCenter),
                                         -MathLib::getAngleByDirection(sf::Vector2f(MathLib::getAngleDirection(angleUnit).x, 0.f)),
                                         MathLib::alwaysPositive(unit->model->sprite->getGlobalBounds().width)));
                unit->movement->setPoint(unit->model->sprite, sf::Vector2f(unit->model->getPosition(PositionRegion::prCenter).x, pointOriginal.y));
            }
                
            else
                unit->movement->setMoving(false);
        }
        else if (xSide)
            unit->lastMoveDirection = sf::Vector2f(1.f, 0.f);
        else if (ySide)
            unit->lastMoveDirection = sf::Vector2f(0.f, 1.f);
    }

    return true;
}

void Movement::moveCircular(sf::Sprite *sprite)
{
    if (circularProperties.angle > 360.f)
        circularProperties.angle = 0.f;

    circularProperties.angle += circularProperties.speed;

    this->circularProperties.radius = this->circularProperties.radius < this->circularProperties.radiusMax && this->circularProperties.radiusSpeed > 0.f ? this->circularProperties.radius + this->circularProperties.radiusSpeed : this->circularProperties.radiusMax;

    sprite->setPosition(this->circularProperties.initialPosition.x +
                        circularProperties.radius * std::sin(circularProperties.angle * M_PI / 180),

                        this->circularProperties.initialPosition.y +
                        circularProperties.radius * std::cos(circularProperties.angle * M_PI / 180));

    this->setAngle(circularProperties.angle);
}

void Movement::moveLoop(sf::Sprite* sprite)
{
    if (this->moving) {
        switch (this->movementType)
        {
        case MovementType::mtLinear:
            moveLinearDirect(sprite);
            break;
        case MovementType::mtCircular:
            moveCircular(sprite);
            break;
        }
    }
    else if (this->usePath)
        this->setPointPath(sprite);
}

float Movement::calculateAngle(sf::Vector2f startPoint, sf::Vector2f endPoint) 
{
    float angleValue = atan2(startPoint.x - endPoint.x, startPoint.y - endPoint.y);
    angleValue = (angleValue/M_PI*180) + (angleValue > 0 ? 0 : 360);
    angleValue += 90;

    if (angleValue < 0) {
        angleValue += 360;
    } else if (angleValue >= 360) {
        angleValue -= 360;
    }

    return angleValue;

}

bool Movement::updateAngle(sf::Vector2f position, sf::Vector2f point)
{
    sf::Vector2f endPoint(point.x, point.y);
    this->angle = calculateAngle(position, endPoint);
    return true;
}

void Movement::knockback(sf::Sprite* sprite, sf::Vector2f basePosition, bool powered)
{
    float diferenceX = (sprite->getPosition().x - basePosition.x);
    float diferenceY = (sprite->getPosition().y - basePosition.y);

    if (diferenceX < 0) {diferenceX = diferenceX * -1;}
    if (diferenceY < 0) {diferenceY = diferenceY * -1;}

    float knockbackPower = 2.f;
    if (powered)
        knockbackPower = 100.f;

    float movementX = movementSpeed * knockbackPower;
    float movementY = movementSpeed * knockbackPower;

    if (diferenceX > diferenceY)
    {
        movementY = movementY * (diferenceY/diferenceX);
    }
    else if (diferenceX < diferenceY)
    {
        movementX = movementX * (diferenceX/diferenceY);
    }

    if (sprite->getPosition().x > basePosition.x) {sprite->move(movementX, 0.0);}
    if (sprite->getPosition().x < basePosition.x) {sprite->move(-movementX, 0.0);}

    if (sprite->getPosition().y > basePosition.y) {sprite->move(0.0, movementY);}
    if (sprite->getPosition().y < basePosition.y) {sprite->move(0.0, -movementY);}
}

void Movement::knockbackGlobal(sf::Sprite* sprite, sf::Vector2f worldSize)
{
    if (sprite->getPosition().x > worldSize.x || sprite->getPosition().x < 0.f ||
        sprite->getPosition().y > worldSize.y || sprite->getPosition().y < 0.f)
    {
        sf::Vector2f centerMap(worldSize.x / 2, worldSize.y / 2);
        sf::Vector2f diference(sprite->getPosition().x - centerMap.x, sprite->getPosition().y - centerMap.y);
        sf::Vector2f speed(this->movementSpeed * 2.f, this->movementSpeed * 2.f);

        if (diference.x < 0) diference.x = diference.x * -1;
        if (diference.y < 0) diference.y = diference.y * -1;

        if (diference.x > diference.y)
            speed.y = speed.y * (diference.y/diference.x);
        else if (diference.x < diference.y)
            speed.x = speed.x * (diference.x/diference.y);

        if (sprite->getPosition().x > centerMap.x) {sprite->move(-speed.x, 0.0);}
        if (sprite->getPosition().x < centerMap.x) {sprite->move(speed.x, 0.0);}

        if (sprite->getPosition().y > centerMap.y) {sprite->move(0.0, -speed.y);}
        if (sprite->getPosition().y < centerMap.y) {sprite->move(0.0, speed.y);}
    }
}

sf::Vector2f Movement::getPointDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition, float range, bool directPoint)
{
    float distanceValue = getDistance(beginPosition, endPosition);

    if (distanceValue <= range && directPoint)
        return endPosition;

    float angle = this->calculateAngle(beginPosition, endPosition) * -1;

    sf::Vector2f point(beginPosition.x + (range * std::cos(angle * M_PI / 180)),
                       beginPosition.y + (range * std::sin(angle * M_PI / 180)));

    return point;
}

float Movement::getDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition)
{
    sf::Vector2f diference(beginPosition.x - endPosition.x, beginPosition.y - endPosition.y);
    if (diference.x < 0) diference.x = diference.x * -1;
    if (diference.y < 0) diference.y = diference.y * -1;
    return sqrt((diference.y * diference.y) + (diference.x * diference.x));
}

float Movement::getAngle()
{
    return this->angle;
}

float Movement::getAngleUnit()
{
    if (this->unit)
        if (this->unit->intelligence->active && this->unit->intelligence->triggered && this->unit->intelligence->target)
            return this->calculateAngle(this->unit->model->getPosition(PositionRegion::prCenter), this->unit->intelligence->target->model->getPosition(PositionRegion::prDefault));

    return this->angle;
}


void Movement::setAngle(float const value)
{
    this->angle = value;
}

bool Movement::getMoving()
{
    return this->moving;
}
void Movement::setMoving(bool const moving)
{
    this->moving = moving;
}

void Movement::setMovementSpeedBonus(float movementSpeed)
{
    this->movementSpeedBonus = movementSpeed;
}
float Movement::getMovementSpeedBonus()
{
    return this->movementSpeedBonus;
}

float Movement::getMovementSpeedTotal()
{
    return (this->getMovementSpeed() + this->getMovementSpeedBonus()) * this->speedFactor;
}

void Movement::setMovementSpeed(float movementSpeed)
{
    this->movementSpeed = movementSpeed;
}
float Movement::getMovementSpeed()
{
    float movementSpeedValue = this->movementSpeed;
    if (this->unit != nullptr)
        movementSpeedValue += Stats::getAttribute(Stats::AttributeType::atMovementSpeedBonus, this->unit->stats);
    return movementSpeedValue;
}

bool Movement::getInfiniteMove()
{
    return this->infiniteMove;
}

void Movement::setInfiniteMove(bool const infiniteMove)
{
    this->infiniteMove = infiniteMove;
}

sf::Vector2f Movement::getPoint()
{
    return sf::Vector2f(this->pointX, this->pointY);
}

void Movement::setLocationPoint(sf::Vector2i point)
{
    this->pointX = point.x;
    this->pointY = point.y;
}
