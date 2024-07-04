#include <SFML/Graphics.hpp>
#include <vector>

#pragma once

#ifndef INTELLIGENCE_HPP
#define INTELLIGENCE_HPP

class Unit;
class Manager;

struct IntelligenceAbility
{
    float range;
    float healthLesserThan;
    float minimumRange;
    int key;
};

class Intelligence
{
    public:
        Unit *unit;
        Unit *target;
        Unit *targetFollow;
        sf::Vector2f originalPosition;
        sf::Vector2f kitePositionTarget;
        std::string namedata;
        float minRange;
        float minRangeDefault;
        float maxRange;
        float defaultRange;
        float chaseTimeMax;
        float chaseTime;
        float resetTime;
        float resetTimeTeleport;
        float resetTimeMax;
        float resetTimeFollower;
        float followerRange;
        float followerRangeTeleport;
        float kiteRange;
        float kiteDistance;
        float kiteInterval;
        float kiteCooldownMax;
        float kiteAngle;
        float forcedMove;
        float energyCostLimit;
        float alertCooldown;
        float alertCooldownMax;
        float engaged;
        float engagedTimeMax;
        float surpriseTime;
        bool resetChaseWhenAttacks;
        bool triggered;
        bool active;
        bool isReseting;
        bool follower;
        bool moveAttack;
        bool targetDead;
        bool resetPositionWhenCollides;
        bool taunted;
        bool noTarget;
        std::vector<IntelligenceAbility> intelligenceAbilities;

        Intelligence();
        ~Intelligence();
        bool load(std::string filename, Unit *unit, sf::Vector2f originalPosition);
        bool update(Manager &manager, float timer);
        bool findNewTarget(Manager &manager);
        bool lockTarget(Unit &target);
        bool changeRange(float range);
        bool resetRange();
        bool configureSkillList(int index);
        float calculateDistance(sf::Vector2f beginPosition, sf::Vector2f endPosition);
        bool isSurpriseAttack(Unit* unit);

};

#endif


