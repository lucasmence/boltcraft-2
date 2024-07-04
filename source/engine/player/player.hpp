#include <string>
#include "../control/control.hpp"
#include "../combat/damage.hpp"
#include "storage.hpp"

#pragma once

#ifndef PLAYER_HPP
#define PLAYER_HPP

enum class playerType {ptHuman, ptCpu};
enum class statisticsDamageCondition {sdcDealt, sdcTaken};

class Manager;

struct StatisticsCustomData
{
    std::string field;
    float value;
};

class Statistics
{
    public:
        float timePlayed = 0.f;
        float damageDealt = 0.f;
        float damageCriticalDealt = 0.f;
        float damageTaken = 0.f;
        float shieldGenerated = 0.f;
        float shieldDamageAbsorbed = 0.f;
        float physicalDamageDealt = 0.f;
        float physicalDamageCriticalDealt = 0.f;
        float physicalDamageTaken = 0.f;
        float magicalDamageDealt = 0.f;
        float magicalDamageCriticalDealt = 0.f;
        float magicalDamageTaken = 0.f;
        float pureDamageDealt = 0.f;
        float pureDamageTaken = 0.f;
        float healthHealed = 0.f;
        float distanceTravelled = 0.f;
        int enemiesKilled = 0;
        int spellsCast = 0;
        int itemsPicked = 0;
        int itemsUsed = 0;
        int totalGoldSum = 0;
        int totalGoldSpent = 0;
        int totalItemsPurchased = 0;
        int totalItemsSold = 0;
        std::list<StatisticsCustomData> customData;

        bool addDamage(float value, Damage::DamageType damageType, statisticsDamageCondition damageCondition = statisticsDamageCondition::sdcDealt, bool critical = false);
        bool addCustomField(std::string field, float value);
};

class Player
{
    public:
        int id;
        int gold;
        int multiplayerId;
        bool canControl;
        std::string name;
        playerType type;
        Control* control;
        Storage* storage;
        Statistics statistics;

        Player(int id, std::string name, playerType type, Manager* manager);
        ~Player();
};

#endif

