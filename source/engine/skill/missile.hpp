#include "../object/object.hpp"
#include "../model/model.hpp"
#include "../movement/movement.hpp"
#include "../unit/unit.hpp"
#include "../combat/damage.hpp"
#include "../library/missileLib.hpp"
#include <vector>

#pragma once 

#ifndef MISSILE_HPP
#define MISSILE_HPP

enum class AbilityFoundCondition {aftNotAllowed, aftAllowed, aftFound};

class Manager;

class Buff;

class Prop;

class AbilityActive;

class Missile: public Object
{
    public:
        missiles::MissileData data;
        Unit *owner;
        Unit* ownerOriginal;
        Unit* unitBeam;
        Unit* unitBeamTarget;
        Unit* unitTarget;
        Unit* unitOrbit;
        Prop *prop;
        Movement *movement;
        Model *model;
        SpecialEffect *sfxChain;
        SpecialEffect *sfxHomingTarget;
        AbilityActive *abilityParent;
        AbilityActive *abilityOwner;
        sf::Vector2f initialPosition;
        sf::Vector2f finalPosition;
        sf::Vector2f beamPosition;
        sf::Vector2f beamPositionTarget;
        sf::Vector2f finalPositionAbility;;
        std::list<sf::Vector2f> previousPosition;
        std::vector<std::string> buffExceptList;
        std::vector<std::string> abilityTriggerKill;
        std::vector<int> collidedUnits;
        std::vector<int> priorityUnits;
        std::vector<int> *collidedUnitsGroup;
        std::vector<Buff*> buffs;
        std::vector<Buff*> buffsBoomerang;
        std::vector<Ability*> abilities;
        std::vector<Model*> modelExtra;
        std::string origin;
        int movementType = 0;
        int group = 0;
        float range = 0.f;
        float damageOriginal = 0.f;
        float damageTotal = 0.f;
        float energyCost = 0.f;
        float beamAngle = 0.f;
        float abilityRecastDelay = 0.f;
        float homingDelay = 0.f;
        float ghostTime = 0.10f;
        bool alive = true;
        bool collisionFirstTime = true;
        bool damageDealt = false;
        bool collided = false;
        bool temporary = true;
        bool boomerangReturning;
        bool standing = false;
        bool collisionEnabled = true;
        bool bounceWallTrigger = false;
        bool abilityActive = true;
        bool distanceCalculated = false;
        bool propCollided = false;
        int targetsHit = 0;
        int bounceWallCount = 0;
        float particleRange = 0.f;
        float particleFrequency = 0.f;
        float shaderFrequency = 0.f;
        float trailRange = 0.f;
        float trailFrequency = 0.f;
        float delayBoomerangTime = 0.f;
        float abilityRecastLoopTimer = 0.f;
        float initialAngle = -1.f;
        float initialHomingAngle = -1.f;
        float particlesFrequencyTime = 0.f;
        bool deathAnimation = false;
        bool checkTargetExceptions = false;
        int bounceTimes;
        int beamGenerated = 0;
        bool returnToCasterActive;
        bool beamAngleCalculate;
        bool jumpToggle;
        bool bounceWallAvailable;

        Missile(missiles::MissileData data, sf::Vector2f position, Unit *owner, std::string origin = "none");
        ~Missile();

        bool update(float timer);
        bool target(sf::Vector2f position, bool useMissileTarget = false, bool resetRange = true);
        void centralize();
        bool checkBuffConditions(Buff *buff, Unit *target);
        bool checkTargetBuffs(Unit *target);
        bool checkTargetAlive(Unit *target);
        AbilityFoundCondition checkAbilityTriggerKill(Ability *ability, Unit *target);
        bool reloadBeamPosition();
        bool castSfxParticles(std::string texture);
        bool castShaders(float timer);
        bool addPreviousPosition(sf::Vector2f position);
        sf::Vector2f getPreviousPosition(bool first);

        bool behaviorInitialWallCollision();
        bool behaviorMovement(float timer);
        bool behaviorParticles(float timer);
        bool behaviorTrail();
        bool behaviorSmooth();
        bool behaviorMisc(float timer);
        bool behaviorBounceUnit(Unit *unit);
        bool behaviorBounceWall();
        bool behaviorDeflect();
        bool behaviorReturnBegin(float timer);
        bool behaviorReturnEnd();
        bool behaviorDeathAnimation(Unit *unit);
        bool behaviorBeam();
        bool behaviorAbilityLoop(float timer);
        bool actionDealDamage(Unit *unit);
        bool actionApplyBuffs(Unit *unit);
        bool actionCastAbilities(Unit *unit);
        bool actionKill(Unit *unit);
        bool actionBeamReset();
        bool actionBeamTarget(Unit *unit, sf::Vector2f position);
        SpecialEffect* actionGenerateBeamSfx(Unit* unitBegin, Unit* unitEnd);
        bool checkTarget(Unit *unit);
        bool checkCollision(Unit *unit);
        bool checkCollisionSingleTarget(Unit *unit);
        bool checkCollisionGroup(Unit *unit);
        bool checkCollisionList(Unit *unit);
        bool checkCollisionDirect(Model* model);
        bool checkCollisionEdge(sf::Vector2f positionBegin, sf::Vector2f positionEnd);
        bool checkAlive();
        bool checkBuffBonusDamage(Unit *unit, float &value);   
        bool checkBeam();
        bool checkCircleReset();

};

#endif


