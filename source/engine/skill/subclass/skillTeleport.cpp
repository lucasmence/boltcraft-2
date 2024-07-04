#include "skillTeleport.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../../combat/damage.hpp"

SkillTeleport::SkillTeleport()
{
    this->castingTimeMax = 0.f;
    this->distance = 0.f;
    this->scale = 0.f;
    this->random = false;
    this->forgetTarget = false;
    this->motionTrail = false;
    this->useAbilityOnCast = false;
    this->forceCast = false;
    this->autoForward = false;
    this->missileSource = "";
}

SkillTeleport::~SkillTeleport()
{
    this->manager->log->append("Destroying skillTeleport...");
}

std::string SkillTeleport::getField(std::string fieldName)
{
    if (fieldName == "distance")
        return TextLib::floatToString(this->distance + this->getAttributesValue("distance"), 0);

    return AbilityActive::getField(fieldName);
}

bool SkillTeleport::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->useSpecialEffect = (this->specialEffectTexture != "none");

    this->distance = jsonFile.value("distance", 0.f);
    this->scale = jsonFile.value("scale", 1.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->random = jsonFile.value("random", false);
    this->forgetTarget = jsonFile.value("forget-target", false);
    this->motionTrail = jsonFile.value("motion-trail", false);
    this->useAbilityOnCast = jsonFile.value("use-ability-on-cast", false);
    this->forceCast = jsonFile.value("force-cast", false);
    this->autoForward = jsonFile.value("auto-forward", false);
    this->missileSource = Json::getString(jsonFile.value("missile-source", ""));

    return true;
}

bool SkillTeleport::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {

        this->triggered = true;
        this->active = false;
        bool missileFound = false;

        if (this->missileSource != "")
            for (auto& missile : this->manager->missiles)
                if (missile->owner == this->unit && missile->alive && missile->origin == this->missileSource)
                {
                    this->positionEnd = missile->model->getPosition(PositionRegion::prCenter);
                    missile->alive = false;
                    missileFound = true;
                    break;
                }

        if (this->autoForward)
            this->positionEnd = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), this->unit->movement->getAngle(), this->distance + this->getAttributesValue("distance"));

        if (this->random)
        {
            int distanceValue = trunc(this->distance / 2 + 1);
            sf::Vector2i randomDirection(-1 + rand() % 2, -1 + rand() % 2);

            if (randomDirection.x >= 0)
                randomDirection.x = 1;
            if (randomDirection.y >= 0)
                randomDirection.y = 1;

            sf::Vector2f randomDistance(this->positionEnd.x +
                                            ((this->distance / 2) + (rand() % distanceValue)) * randomDirection.x,
                                        this->positionEnd.y +
                                            ((this->distance / 2) + (rand() % distanceValue)) * randomDirection.y);

            this->positionEnd = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                       randomDistance,
                                                                       this->distance,
                                                                       true);
        }
        else
            this->positionEnd = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                       this->positionEnd,
                                                                       this->distance + this->getAttributesValue("distance"),
                                                                       true);

        bool teleportSuccess = this->forceCast;

        if (!this->forceCast)
        {
            for (auto &terrain : this->manager->terrain)
                if (terrain->allowTeleport && terrain->model->sprite->getGlobalBounds().contains(this->positionEnd))
                {
                    teleportSuccess = true;
                    break;
                }
               

            if (teleportSuccess)
                for (auto &prop : this->manager->props)
                    if (prop->model->sprite->getGlobalBounds().contains(this->positionEnd))
                    {
                        teleportSuccess = false;
                        break;
                    }

            if (teleportSuccess)
                for (auto& portal : this->manager->portals)
                    if (portal->type == PortalType::ptWall && portal->regionFloat.contains(this->positionEnd))
                    {
                        teleportSuccess = false;
                        break;
                    }
        }     

        if (teleportSuccess)
            teleportSuccess = (this->unit->movement->getMovementSpeedTotal() > 0.f && !this->unit->snared && !this->manager->blockMapTeleport);

        if (teleportSuccess)
            teleportSuccess = (this->missileSource == "" || (this->missileSource != "" && missileFound));

        if (teleportSuccess)
        {
            if (this->useAbilityOnCast)
                for (auto& ability : this->abilities)
                    ability->cast(this->unit->stats->energy, this->unit->model->getPosition(PositionRegion::prDefault), this->unit->model->getPosition(PositionRegion::prDefault));

            Ability::specialEffect(this->specialEffectTexture, "",
                                   this->unit->model->getPosition(PositionRegion::prCenter),
                                   0.f,
                                   this->scale);

            if (this->particles.color.a > 0)
                this->unit->model->generateParticles(PositionRegion::prCenter,
                                                    false,
                                                    this->particles.color,
                                                    this->particles.count,
                                                    this->particles.duration,
                                                    this->particles.size);

            if (this->motionTrail)
            {
                SpecialEffect *sfx = sfxlib::add(this->manager, 
                                            this->unit->model->filename,
                                            "", 
                                            this->unit->model->getPosition(PositionRegion::prDefault), 
                                            this->unit->model->currentAnimation->animationName,
                                            this->unit->model->lastAngle,
                                            this->unit->model->sprite->getScale().x,
                                            0.40f, 
                                            true);
        
                if (sfx == nullptr)
                    return false;

                sfx->fade = true;
                sfx->simpleFade = true;
                sfx->limitedTime = true;
                sfx->fadeSpeed = 10.f;
                sfx->model->sprite->setColor(sf::Color(this->unit->model->sprite->getColor().r, this->unit->model->sprite->getColor().g, this->unit->model->sprite->getColor().b, 255));
                sfx->model->colorOriginal = sf::Color(this->unit->model->sprite->getColor().r, this->unit->model->sprite->getColor().g, this->unit->model->sprite->getColor().b, 255);
                sfx->model->playAnimation(this->unit->model->currentAnimation->animationName, this->unit->model->lastAngle, timer, true);
                sfx->model->colorChangeTrigger(sf::Color(this->unit->model->sprite->getColor().r, this->unit->model->sprite->getColor().g, this->unit->model->sprite->getColor().b, 255));
                sfx->model->sprite->setRotation(this->unit->model->sprite->getRotation());
                sfx->model->sprite->setOrigin(this->unit->model->sprite->getOrigin());
            }

            this->unit->model->sprite->setPosition(sf::Vector2f(this->positionEnd.x - this->unit->model->sprite->getGlobalBounds().width / 2.f,
                                                                this->positionEnd.y - this->unit->model->sprite->getGlobalBounds().height / 2.f));
            this->unit->movement->checkCollision(timer);
            this->unit->model->safePosition = this->positionBegin;

            for (auto &buffIndex : this->buffs)
                buffIndex->addSession(this->unit);

            this->manager->playSound(this->soundName);

            Ability::specialEffect(this->specialEffectTexture, "",
                                   this->unit->model->getPosition(PositionRegion::prCenter),
                                   0.f,
                                   this->scale);

            if (this->particles.color.a > 0)
                this->unit->model->generateParticles(PositionRegion::prCenter,
                                                    false,
                                                    this->particles.color,
                                                    this->particles.count,
                                                    this->particles.duration,
                                                    this->particles.size);

            if (this->forgetTarget && this->unit->intelligence)
                if (this->unit->intelligence->target)
                {
                    this->unit->intelligence->target = nullptr;
                    this->unit->intelligence->targetDead = true;
                    this->unit->movement->setMoving(false);
                }
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
        }
    }

    return true;
}

