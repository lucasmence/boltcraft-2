#include <SFML/Graphics.hpp>
#include "../text/floatingText.hpp"
#include "stats.hpp"

#pragma once

#ifndef DAMAGE_HPP
#define DAMAGE_HPP

class Manager;

class Unit;

namespace Damage
{
    enum class DamageType {dtPhysical,
                           dtMagical,
                           dtPure};

    float dealDamage(Manager* manager,
                     Unit& target,
                     Unit& owner,
                     DamageType type,
                     float lifesteal,
                     float value,
                     float efficiency,
                     sf::Vector2f position,
                     sf::Vector2f positionLifesteal,
                     int ownerId,
                     float criticalChance,
                     bool ignoreArmor,
                     std::string source = "",
                     bool sessionSource = false,
                     bool damageShieldsOnly = false,
                     bool weapon = false);

    void heal(Manager *manager,
              float value,
              sf::Vector2f position,
              int ownerId,
              Unit* unit);

    void addFloatingText(Manager *manager,
                         std::string value,
                         sf::Vector2f position,
                         FloatingTextType type,
                         int ownerId,
                         float originalValue = 0.f,
                         bool critical = false,
                         bool mustBeUpdated = false,
                         bool shield = false,
                         bool bounce = false);

    void addFloatingText(Manager *manager,
                         float value,
                         sf::Vector2f position,
                         FloatingTextType type,
                         int ownerId,
                         float originalValue,
                         bool critical = false,
                         bool shield = false,
                         bool bounce = false);

    void shareExperience(Manager *manager,
                         int level,
                         int owner);

    void gainExperience(Manager *manager,
                        Unit *unit,
                        int value);

    void shareGold(Manager *manager,
                   int level,
                   int owner,
                   sf::Vector2f position);
}

#endif

