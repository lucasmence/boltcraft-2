#include "mathLib.hpp"
#include "textLib.hpp"
#include <iostream>
#include <stdlib.h>
#include <boost/geometry/geometries/geometries.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/segment.hpp> 
#include <boost/geometry/algorithms/intersection.hpp>

#define M_PI 3.14159265358979323846

namespace MathLib
{
    sf::Vector2f getAreaCenter(sf::FloatRect area, int direction)
    {
        return sf::Vector2f(area.left + direction * area.width / 2.f, area.top + direction * area.height / 2.f);
    }

    float getDistance(sf::Vector2f positionBegin, sf::Vector2f positionEnd)
    {
        sf::Vector2f diference(positionBegin.x - positionEnd.x, positionBegin.y - positionEnd.y);
        if (diference.x < 0) diference.x = diference.x * -1;
        if (diference.y < 0) diference.y = diference.y * -1;
        return sqrt((diference.y * diference.y) + (diference.x * diference.x));
    }

    float getDistance(sf::Vector2i positionBegin, sf::Vector2i positionEnd)
    {
        sf::Vector2f diference(positionBegin.x - positionEnd.x, positionBegin.y - positionEnd.y);
        if (diference.x < 0) diference.x = diference.x * -1;
        if (diference.y < 0) diference.y = diference.y * -1;
        return sqrt((diference.y * diference.y) + (diference.x * diference.x));
    }

    sf::Vector2f getAngleDirection(float angle, bool negativesAllowed, float negativesDefault)
    {
        sf::Vector2f direction(0.f, 0.f);

        if (angle >= 0.f && angle < 90.f)
            direction = sf::Vector2f(1.f, -1.f);
        else if (angle >= 90.f && angle < 180.f)
            direction = sf::Vector2f(-1.f, -1.f);
        else if (angle >= 180.f && angle < 270.f)
            direction = sf::Vector2f(-1.f, 1.f);
        else if (angle >= 270.f && angle <= 360.f)
            direction = sf::Vector2f(1.f, 1.f);

        if (!negativesAllowed)
        {
            if (direction.x < 0.f)
                direction.x = negativesDefault;
            if (direction.y < 0.f)
                direction.y = negativesDefault;
        }

        return direction;
    }

    sf::Vector2f getPoint(sf::Vector2f position, float angle, float distance)
    {
        return sf::Vector2f(position.x + std::cos(angle * (M_PI / 180.0)) * distance, position.y + std::sin(angle * (M_PI / 180.0)) * distance * - 1);
    }

    sf::Vector2f getPointRandom(sf::Vector2f position, float distance, float distanceMinimum, float angle, float angleFacing)
    {
        if (angle > -1.f && angleFacing > -1.f)
            return getPoint(position, getRandomNumber(angleFacing - angle / 2.f, angleFacing + angle / 2.f), getRandomNumber(distanceMinimum, distance));
            
        return getPoint(position, getRandomNumber(0, 360), getRandomNumber(distanceMinimum, distance));        
    }

    int getRandomNumber(int minimum, int maximum)
    {
        if (minimum == maximum || minimum > maximum)
            return minimum;

        int value = rand() % (maximum - minimum + 1) + minimum;
        if (value < minimum)
            value = minimum;
        if (value > maximum)
            value = maximum;
        return value;
    }

    float getRandomNumberFloat(float minimum, float maximum)
    {
        if (minimum == maximum || minimum > maximum)
            return minimum;

        minimum *= 100.f;
        maximum *= 100.f;

        float value = rand() / float((maximum - minimum + 0.01f) + minimum);
        if (value < minimum)
            value = minimum;
        if (value > maximum)
            value = maximum;

        return value / 100.f;
    }

    int getRandomNumberList(int size)
    {
        return getRandomNumber(1, size) - 1;
    }

    int getRandomNumberListException(int size, int exception)
    {
        int value = getRandomNumber(1, size) - 1;
        if (value >= 0 && value == exception && size > 1)
            if (value < size - 1)
                value += 1;
            else if (value >= size - 1)
                value = 0;
        return value;
    }

    int getRandomNumberInterval(int minimum, int maximum, std::vector<int> interval)
    {
        int value = getRandomNumber(minimum, maximum);

        for (auto& index : interval)
            if (value == index || value < index)
                return index;

        return value;
    }

    int getQueueOrder(std::vector<int> queue, int value)
    {
        for (int index = 0; index < queue.size(); index++)
            if (index + 1 < queue.size())
                if (queue.at(index) <= value && queue.at(index + 1) > value)
                    return index;

        return queue.size() - 1;
    }

    int getQueueStringOrder(std::vector<std::string> queue, std::string value, int defaultValue)
    {
        for (int index = 0; index < queue.size(); index++)
            if (queue.at(index) == value)
                return index;

        return defaultValue;
    }

    void sortStringList(std::list<std::string>& list, SortOrder order)
    {
        int sizeOriginal = list.size();
        std::list<std::string> listMemory = list;
        list.clear();

        std::string lowestValue = "";
        std::string dataSaved = "";
        do
        {
            bool dataFound = true;
            for (auto& data : listMemory)
                if (lowestValue == "" || lowestValue >= data)
                {
                    lowestValue = data;
                    dataSaved = data;
                    dataFound = true;
                }

            if (dataFound)
            {
                list.emplace_back(dataSaved);

                int dataCount = 0;
                for (auto& data : listMemory)
                    if (data == dataSaved)
                    {
                        dataCount++;
                        if (dataCount > 1)
                            list.emplace_back(dataSaved);
                    }                    

                lowestValue = "";
            }

            listMemory.erase(std::remove_if(listMemory.begin(),
                                            listMemory.end(),
                                            [dataSaved](std::string data) {return dataSaved == data; }),
                                            listMemory.end());

        } while (list.size() < sizeOriginal);

        if (order == SortOrder::soDecrease)
        {
            listMemory = list;
            list.clear();
            
            do
            {
                list.emplace_back(listMemory.back());
                listMemory.pop_back();

            } while (list.size() < sizeOriginal);
        }
    }

    void sortObjectList(std::list<Object*>& list, SortField field, SortOrder order)
    {
        std::list<std::string> listName;
        listName.clear();

        for (auto& object : list)
            listName.emplace_back(object->getName());

        sortStringList(listName, order);

        std::list<Object*> listMemory = list;
        list.clear();

        for (auto& name : listName)
        {
            Object* dataSaved = nullptr;

            for (auto& data : listMemory)
                if (data->getName() == name)
                {
                    dataSaved = data;
                    list.emplace_back(data);
                    break;
                }

            listMemory.erase(std::remove_if(listMemory.begin(),
                                            listMemory.end(),
                                            [dataSaved](Object *object) {return dataSaved == object; }),
                                            listMemory.end());

        }    
    }

    Object* getRandomObjectList(std::list<Object*>& list)
    {
        int randomNumber = getRandomNumberList(list.size());
        int index = 0;
        for (auto& object : list)
        {
            if (index == randomNumber)
            {
                return object;
                break;
            }
            index++;
        }
        return nullptr;
    }

    bool checkProbabilityPercentage(int chance)
    {
        return (getRandomNumber(1, 100) <= chance);
    }

    int alwaysPositive(int value)
    {
        if (value < 0)
            return value * -1;
        return value;
    }

    float alwaysPositive(float value)
    {
        if (value < 0.f)
            return value * -1.f;
        return value;
    }

    float range(float value, float minimum, float maximum)
    {
        return value > maximum ? value < minimum ? minimum : maximum : value;
    }

    int range(int value, int minimum, int maximum)
    {
        return value > maximum ? value < minimum ? minimum : maximum : value;
    }

    bool between(float value, float minimumValue, float maximumValue)
    {
        return (value >= minimumValue && value <= maximumValue);
    }

    float getAngleRandom(float min, float max)
    {
        return getRandomNumber(min, max);
    }

    float getAngle(sf::Vector2f startPoint, sf::Vector2f endPoint)
    {
        float angleValue = atan2(startPoint.x - endPoint.x, startPoint.y - endPoint.y);
        angleValue = (angleValue / M_PI * 180) + (angleValue > 0 ? 0 : 360);
        angleValue += 90;

        if (angleValue < 0) {
            angleValue += 360;
        }
        else if (angleValue >= 360) {
            angleValue -= 360;
        }

        return angleValue;
    }

    float getAngleByDirection(sf::Vector2f direction)
    {
        if (direction.x == 1.f && direction.y == 0.f)
            return 0.f;
        if (direction.x == 1.f && direction.y == -1.f)
            return 45.f;
        if (direction.x == 1.f && direction.y == 1.f)
            return 315.f;

        if (direction.x == -1.f && direction.y == 0.f)
            return 180.f;
        if (direction.x == -1.f && direction.y == -1.f)
            return 135.f;
        if (direction.x == -1.f && direction.y == 1.f)
            return 225.f;

        if (direction.x == 0.f && direction.y == 1.f)
            return 270.f;
        if (direction.x == 0.f && direction.y == -1.f)
            return 90.f;
        if (direction.x == 0.f && direction.y == 0.f)
            return 0.f;

        return 0.f;
    }

    float getAngleAnchorNearest(float angle)
    {
        float nearestAngle = -1.f, nearestRange = -1.f;
        std::vector<float> angleList = {0.f, 90.f, 180.f, 270.f, 360.f};

        for (auto& angleIndex : angleList)
        {
            float range = alwaysPositive(angleIndex - angle);
            if (nearestAngle == -1.f || range < nearestRange)
            {
                nearestRange = range;
                nearestAngle = angleIndex;
            }
        }

        return nearestAngle;
    }

    float getDamageReduction(float armor)
    {
        float reduction = 1.f;

        if (armor > 0.f)
            reduction = 1 - (armor * 0.03) / (1.f + (0.03 * armor));
        else if (armor < 0.f)
            reduction = pow(0.97, armor);

        return reduction;
    }

    float getSpriteSize(sf::FloatRect rect)
    {
        return (rect.width + rect.height) / 2.f;
    }

    sf::Vector2f getAngleAnchorDirection(float angle, bool negativesAllowed)
    {
        if (angle == 0.f || angle == 360.f)
            return sf::Vector2f(1.f, 0.f);
        else if (angle == 90.f && negativesAllowed)
            return sf::Vector2f(0.f, -1.f);
        else if (angle == 90.f && !negativesAllowed)
            return sf::Vector2f(0.f, 1.f);
        else if (angle == 180.f && negativesAllowed)
            return sf::Vector2f(-1.f, 0.f);
        else if (angle == 180.f && !negativesAllowed)
            return sf::Vector2f(1.f, 0.f);
        else if (angle == 270.f)
            return sf::Vector2f(0.f, 1.f);

        return sf::Vector2f(0.f, 0.f);
    }

    sf::Vector2f getBiLineCollisionPosition(sf::Vector2f positionLineABegin, sf::Vector2f positionLineAEnd, sf::Vector2f positionLineBBegin, sf::Vector2f positionLineBEnd)
    {
        typedef boost::geometry::model::d2::point_xy<double> Point;
        typedef boost::geometry::model::segment<Point> Segment;

        Segment edgeLineA(Point(positionLineABegin.x, positionLineABegin.y), Point(positionLineAEnd.x, positionLineAEnd.y));
        Segment edgeLineB(Point(positionLineBBegin.x, positionLineBBegin.y), Point(positionLineBEnd.x, positionLineBEnd.y));

        std::vector<Point> result;
        boost::geometry::intersection(edgeLineA, edgeLineB, result);

        sf::Vector2f position(-1.f, -1.f);

        if (result.size() > 0)
            position = sf::Vector2f(result.at(0).x(), result.at(0).y());

        return position;
    }

    bool getBiLineCollision(sf::Vector2f positionLineABegin, sf::Vector2f positionLineAEnd, sf::Vector2f positionLineBBegin, sf::Vector2f positionLineBEnd)
    {
        typedef boost::geometry::model::d2::point_xy<double> Point;
        typedef boost::geometry::model::segment<Point> Segment;

        Segment edgeLineA(Point(positionLineABegin.x, positionLineABegin.y), Point(positionLineAEnd.x, positionLineAEnd.y));
        Segment edgeLineB(Point(positionLineBBegin.x, positionLineBBegin.y), Point(positionLineBEnd.x, positionLineBEnd.y));

        std::vector<Point> result;
        boost::geometry::intersection(edgeLineA, edgeLineB, result);

        return (result.size() > 0);
    }

    bool getLineCollision(sf::FloatRect bounds, sf::Vector2f positionLineBegin, sf::Vector2f positionLineEnd)
    {
        return (getBiLineCollision(sf::Vector2f(bounds.left, bounds.top), sf::Vector2f(bounds.left + bounds.width, bounds.top), positionLineBegin, positionLineEnd) ||
                getBiLineCollision(sf::Vector2f(bounds.left, bounds.top), sf::Vector2f(bounds.left, bounds.top + bounds.height), positionLineBegin, positionLineEnd) ||
                getBiLineCollision(sf::Vector2f(bounds.left + bounds.width, bounds.top), sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height), positionLineBegin, positionLineEnd) ||
                getBiLineCollision(sf::Vector2f(bounds.left, bounds.top + bounds.height), sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height), positionLineBegin, positionLineEnd));
    }

    sf::Vector2f getLineCollisionPosition(sf::FloatRect bounds, sf::Vector2f positionLineBegin, sf::Vector2f positionLineEnd)
    {
        sf::Vector2f position = getBiLineCollisionPosition(sf::Vector2f(bounds.left, bounds.top), sf::Vector2f(bounds.left + bounds.width, bounds.top), positionLineBegin, positionLineEnd);
        
        if (position.x != -1.f && position.y != -1.f)
            return position;

        position = getBiLineCollisionPosition(sf::Vector2f(bounds.left, bounds.top), sf::Vector2f(bounds.left, bounds.top + bounds.height), positionLineBegin, positionLineEnd);

        if (position.x != -1.f && position.y != -1.f)
            return position;


        position = getBiLineCollisionPosition(sf::Vector2f(bounds.left + bounds.width, bounds.top), sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height), positionLineBegin, positionLineEnd);

        if (position.x != -1.f && position.y != -1.f)
            return position;

        position = getBiLineCollisionPosition(sf::Vector2f(bounds.left, bounds.top + bounds.height), sf::Vector2f(bounds.left + bounds.width, bounds.top + bounds.height), positionLineBegin, positionLineEnd);

        return position;            
    }

    std::string formatTimer(int time)
    {
        std::string hours = zeroMask(TextLib::floatToString(div(time, 3600).quot, 0), 2), 
                    minutes = zeroMask(TextLib::floatToString(div(div(time, 3600).rem, 60).quot, 0), 2),
                    seconds = zeroMask(TextLib::floatToString(div(div(time, 3600).rem, 60).rem, 0), 2);
        return hours + ":" + minutes + ":" + seconds;
    }

    std::string zeroMask(std::string value, int size)
    {
        std::string valueFinal = value;
        if (value.size() < size)
            for (int index = 0; index < size - value.size(); index++)
                valueFinal = "0" + valueFinal;

        return valueFinal;

    }

    std::vector<int> dissolveValue(std::vector<int> listValue, int value)
    {
        std::vector<int> listReturn;
        listReturn.clear();

        if (listValue.size() <= 0)
            return listReturn;

        while (value > 0)
        {
            bool found = false;
            int index = 0;
            
            for (auto& valueIndex : listValue)
            {
                if (valueIndex <= value)
                {
                    listReturn.emplace_back(index);
                    value -= valueIndex;
                    found = true;
                    break;
                }

                index++;
            }   

            value = !found ? 0 : value;
        }
        

        return listReturn;
    }

}
