#include <iostream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "json.hpp"
#include "../combat/damage.hpp"
#include "../combat/stats.hpp"
#include "../movement/movement.hpp"

#pragma once

#ifndef MISSILES_HPP
#define MISSILES_HPP

class Manager;

namespace missiles
{
    enum class MissileType {mtProjectile, mtBeam};

    enum class MissileAttributeType {matDamage,
                                     matDamageBoomerang,
                                     matCriticalChance,
                                     matSpeed,
                                     matRange,
                                     matScale};

    enum class ShaderShape {sfNone, sfCircle, sfRectangle};

    struct MissileAttribute
    {
        std::string name;
        float damage;
        float damageCap;
        float damageBoomerang;
        float damageBoomerangCap;
        float criticalChance;
        float criticalChanceCap;
        float speed;
        float speedCap;
        float range;
        float rangeCap;
        float scale;
        float scaleCap;
        float attributesValue;
        bool attributesUse;
    };

    struct Shaders
    {
        ShaderShape shape;
        sf::Vector2f size;
        sf::Vector2f time;
        sf::Vector2f speed;
        sf::Vector2f fadeTime;
        sf::Vector2f radius;
        float frequency;
        std::vector<sf::Vector2i> color;
    };

    struct MissileData
    {
        std::vector<MissileAttribute> attributes;
        std::vector<std::string> textureExtra;
        std::string texture;
        std::string textureChain;
        std::string textureHomingTarget;
        std::string soundNameDamage;
        MissileType type;
        Shaders shaders;
        bool boomerang;
        int earthbreaker;
        float damage;
        float damageBase;
        float efficiency;
        float criticalChance;
        float criticalChanceBase;
        float range;
        float rangeBase;
        float rangePosHit;
        float speed;
        float speedBase;
        float speedIncrease;
        float scale;
        float scaleBase;
        float scaleSfx;
        float damageBoomerang;
        float damageBoomerangBase;
        float lifesteal;
        float durationBeam;
        float delayBoomerang;
        float radius;
        float radiusMax;
        float distance;
        float damageReduction;
        float cameraShakeDamage;
        Damage::DamageType damageType;
        bool smooth;
        bool wave;
        bool singleTarget;
        bool center;
        bool autoRotate;
        bool rotateOnce;
        bool deflect;
        bool propCollide;
        bool propCollideEdge;
        bool castAbilityEnd;
        bool castAbilityPropOnly;
        bool castAbilityEndSuccessful;
        bool pointArea;
        bool deathEffect;
        bool homing;
        bool homingBasePosition;
        bool absorb;
        bool immune;
        bool sfxExternal;
        bool particles;
        bool textureChainRepeat;
        bool environmentsDestroy;
        bool weaponDamage;
        bool converge;
        bool grabItems;
        float homingRangeCheck;
        float killEnergyRestore;
        float abilityRecastLoop;
        float abilityRecastDelay;
        bool bounce;
        bool bounceRepeatTargets;
        bool bounceOnUser;
        bool bouncePriorizeNewTargets;
        float bounceReductionPercent;
        float bounceReductionMax;
        float bounceRange;
        int bounceTargets;
        float bounceSingleTargetEnergyReduction;
        bool bounceWall;
        bool bounceWallReset;
        bool bounceWallResetRange;
        int bounceWallLimit;
        int beamBindLimit;
        float jumpSpeed;
        float jumpSpeedScale;
        bool selfAngle;
        bool returnToCaster;
        float returnLifestealDamageDealt;
        float buffBonusDamageValue;
        float homingDelay;
        float homingAngleSpeed;
        bool casterPositionSpawn;
        bool trail;
        bool motionTrail;
        bool updateAttributeLock;
        bool circularLockUnit;
        bool returnToCasterInstant;
        bool spawnPoint;
        bool propCollideCenter;
        bool propDestroy;
        bool impactDestroy;
        bool ownerTexture;
        bool useParticlesOrigin;
        bool useParticlesCenter;
        bool environmentDestroy;
        bool flipParticles;
        bool castMissileMovement;
        bool circleResetTargets;
        int maxTargets;
        int particlesCount;
        float particlesDuration;
        float particlesSize;
        float particlesFrequency;
        sf::Vector2f distanceAxis;
        sf::Vector2f particlesOrigin;
        MovementType movementType;
        std::string buffBonusDamageName;
        std::string buffActivateExceptBuffName;
        sf::Color color;
        sf::Color particlesRgba;
        Unit* target;
    };

    MissileData load(json& jsonFile);
    float getFieldAttribute(MissileData& missileData, Stats::Stats* stats, MissileAttributeType type, int maxCharge = -1);
    std::string getField(MissileData &missileData, Unit* unit, std::string fieldName, Manager *manager);

    bool updateAttributes(MissileData &missileData, Stats::Stats *stats, int maxCharge = -1);
}

#endif

