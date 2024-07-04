#include <SFML/Graphics.hpp>
#include <string>
#include <list>
#include "../object/object.hpp"

#pragma once

#ifndef MATHLIB_HPP
#define MATHLIB_HPP

namespace MathLib
{
    enum class SortOrder {soIncrease, soDecrease};
    enum class SortField {sfName};

    sf::Vector2f getAreaCenter(sf::FloatRect area, int direction = 1);
    float getDistance(sf::Vector2f positionBegin, sf::Vector2f positionEnd);
    float getDistance(sf::Vector2i positionBegin, sf::Vector2i positionEnd);
    sf::Vector2f getAngleDirection(float angle, bool negativesAllowed = true, float negativesDefault = 0.f);
    sf::Vector2f getPoint(sf::Vector2f position, float angle, float distance);  
    sf::Vector2f getPointRandom(sf::Vector2f position, float distance, float distanceMinimum = 0.f, float angle = -1.f, float angleFacing = -1.f);
    int getRandomNumber(int minimum, int maximum);
    float getRandomNumberFloat(float minimum, float maximum);
    int getRandomNumberList(int size);
    int getRandomNumberListException(int size, int exception);
    int getRandomNumberInterval(int minimum, int maximum, std::vector<int> interval);
    int getQueueOrder(std::vector<int> queue, int value);
    int getQueueStringOrder(std::vector<std::string> queue, std::string value, int defaultValue = 0);
    void sortStringList(std::list<std::string>& list, SortOrder order = SortOrder::soIncrease);
    void sortObjectList(std::list<Object*> &list, SortField field = SortField::sfName, SortOrder order = SortOrder::soIncrease);
    Object* getRandomObjectList(std::list<Object*>& list);
    bool checkProbabilityPercentage(int chance);
    int alwaysPositive(int value);
    float alwaysPositive(float value);
    float range(float value, float minimum, float maximum);
    int range(int value, int minimum, int maximum);
    bool between(float value, float minimumValue, float maximumValue);
    float getAngleRandom(float min = 0.f, float max = 360.f);
    float getAngle(sf::Vector2f startPoint, sf::Vector2f endPoint);
    float getAngleByDirection(sf::Vector2f direction);
    float getAngleAnchorNearest(float angle);
    float getDamageReduction(float armor);
    float getSpriteSize(sf::FloatRect rect);
    sf::Vector2f getAngleAnchorDirection(float angle, bool negativesAllowed = true);
    bool getBiLineCollision(sf::Vector2f positionLineABegin, sf::Vector2f positionLineAEnd, sf::Vector2f positionLineBBegin, sf::Vector2f positionLineBEnd);
    bool getLineCollision(sf::FloatRect bounds, sf::Vector2f positionLineBegin, sf::Vector2f positionLineEnd);
    sf::Vector2f getBiLineCollisionPosition(sf::Vector2f positionLineABegin, sf::Vector2f positionLineAEnd, sf::Vector2f positionLineBBegin, sf::Vector2f positionLineBEnd);
    sf::Vector2f getLineCollisionPosition(sf::FloatRect bounds, sf::Vector2f positionLineBegin, sf::Vector2f positionLineEnd);
    std::string formatTimer(int time);
    std::string zeroMask(std::string value, int size);
    std::vector<int> dissolveValue(std::vector<int> listValue, int value);
}

#endif
