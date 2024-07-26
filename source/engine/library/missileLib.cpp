#include "missileLib.hpp"
#include "textLib.hpp"
#include "../manager.hpp"
#include <boost/lexical_cast.hpp>

namespace missiles
{
    MissileData load(json& jsonFile)
    {
        MissileData data;

        std::string missileGroup = "missile";

        data.attributes.clear();
        std::string attributeGroup = "attributes";
        for (int fieldIndex = 0; fieldIndex < jsonFile[missileGroup][attributeGroup].size(); fieldIndex++)
        {
            MissileAttribute attribute;
            attribute.name = jsonFile[missileGroup][attributeGroup][fieldIndex].value("name", "");
            attribute.damage = jsonFile[missileGroup][attributeGroup][fieldIndex].value("damage", 0.f);
            attribute.damageCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("damage-cap", 0.f);
            attribute.damageBoomerang = jsonFile[missileGroup][attributeGroup][fieldIndex].value("damage-boomerang", 0.f);
            attribute.damageBoomerangCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("damage-boomerang-cap", 0.f);
            attribute.criticalChance = jsonFile[missileGroup][attributeGroup][fieldIndex].value("critical-chance", 0.f);
            attribute.criticalChanceCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("critical-chance-cap", 0.f);
            attribute.speed = jsonFile[missileGroup][attributeGroup][fieldIndex].value("speed", 0.f);
            attribute.speedCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("speed-cap", 0.f);
            attribute.range = jsonFile[missileGroup][attributeGroup][fieldIndex].value("range", 0.f);
            attribute.rangeCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("range-cap", 0.f);
            attribute.scale = jsonFile[missileGroup][attributeGroup][fieldIndex].value("scale", 0.f);
            attribute.scaleCap = jsonFile[missileGroup][attributeGroup][fieldIndex].value("scale-cap", 0.f);
            attribute.attributesValue = jsonFile[missileGroup][attributeGroup][fieldIndex].value("attributes-value", 0.f);
            attribute.attributesUse = jsonFile[missileGroup][attributeGroup][fieldIndex].value("attributes-use", false);
            data.attributes.emplace_back(attribute);
        }

        float movementSpeed = jsonFile[missileGroup].value("speed", 0.f);

        data.texture = Json::getString(jsonFile[missileGroup].value("texture", ""));
        data.textureChain = Json::getString(jsonFile[missileGroup].value("texture-chain", ""));
        data.textureHomingTarget = Json::getString(jsonFile[missileGroup].value("texture-homing-target", ""));
        data.updateAttributeLock = false;

        data.textureExtra.clear();
        for (int fieldIndex = 0; fieldIndex < jsonFile[missileGroup]["texture-extra"].size(); fieldIndex++)
            data.textureExtra.emplace_back(jsonFile[missileGroup]["texture-extra"][fieldIndex].value("value", ""));

        data.damageBase = jsonFile[missileGroup].value("damage", 0.f);
        data.damageBoomerangBase = jsonFile[missileGroup].value("damage-boomerang", 0.f);
        data.criticalChanceBase = jsonFile[missileGroup].value("critical-chance", 0.f);
        data.rangeBase = jsonFile[missileGroup].value("range", 0.f);
        data.rangePosHit = jsonFile[missileGroup].value("range-pos-hit", 0.f);
        data.speedBase = (movementSpeed / 100.f);
        data.scaleBase = jsonFile[missileGroup].value("scale", 1.f);
        data.scaleSfx = jsonFile[missileGroup].value("scale-sfx", 1.f);
        data.durationBeam = jsonFile[missileGroup].value("duration-beam", 0.f);

        data.damage = data.damageBase;
        data.damageBoomerang = data.damageBoomerangBase;
        data.criticalChance = data.criticalChanceBase;
        data.range = data.rangeBase;
        data.speed = data.speedBase;
        data.scale = data.scaleBase;
        data.speedIncrease = float(jsonFile[missileGroup].value("speed-increase", 0.f)) / 100.f;

        data.efficiency = 1.f;
        data.lifesteal = jsonFile[missileGroup].value("lifesteal", 0.f);
        data.damageType = static_cast<Damage::DamageType>(jsonFile[missileGroup].value("damage-type", 0));
        data.smooth = jsonFile[missileGroup].value("smooth", false);
        data.boomerang = jsonFile[missileGroup].value("boomerang", false);

        data.particles = jsonFile[missileGroup].value("particles", false);
        data.earthbreaker = jsonFile[missileGroup].value("earthbreaker", 0);
        data.wave = jsonFile[missileGroup].value("wave", false);
        data.trail = jsonFile[missileGroup].value("trail", false);
        data.motionTrail = jsonFile[missileGroup].value("motion-trail", false);
        data.singleTarget = jsonFile[missileGroup].value("single-target", true);
        data.center = jsonFile[missileGroup].value("center", true);
        data.autoRotate = jsonFile[missileGroup].value("auto-rotate", true);
        data.rotateOnce = jsonFile[missileGroup].value("rotate-once", false);
        data.deflect = jsonFile[missileGroup].value("deflect", false);
        data.propCollide = jsonFile[missileGroup].value("prop-collide", true);
        data.propCollideEdge = jsonFile[missileGroup].value("prop-collide-edge", false);
        data.killEnergyRestore = jsonFile[missileGroup].value("kill-energy-restore", 0.f);
        data.delayBoomerang = jsonFile[missileGroup].value("delay-boomerang", 0.f);
        data.bounce = jsonFile[missileGroup].value("bounce", false);
        data.bounceRepeatTargets = jsonFile[missileGroup].value("bounce-repeat-targets", false);
        data.bounceOnUser = jsonFile[missileGroup].value("bounce-on-user", false);
        data.bouncePriorizeNewTargets = jsonFile[missileGroup].value("bounce-priorize-new-targets", true);
        data.bounceReductionPercent = jsonFile[missileGroup].value("bounce-reduction-percent", 0.f);
        data.bounceReductionMax = jsonFile[missileGroup].value("bounce-reduction-max", 0.f);
        data.bounceRange = jsonFile[missileGroup].value("bounce-range", 0.f);
        data.bounceTargets = jsonFile[missileGroup].value("bounce-targets", 0);
        data.bounceSingleTargetEnergyReduction = jsonFile[missileGroup].value("bounce-single-target-energy-reduction", 0.f);
        data.bounceWall = jsonFile[missileGroup].value("bounce-wall", false);
        data.bounceWallReset = jsonFile[missileGroup].value("bounce-wall-reset", false);
        data.bounceWallResetRange = jsonFile[missileGroup].value("bounce-wall-reset-range", false);
        data.bounceWallLimit = jsonFile[missileGroup].value("bounce-wall-limit", 0);
        data.beamBindLimit = jsonFile[missileGroup].value("beam-bind-limit", 0);
        data.returnToCaster = jsonFile[missileGroup].value("return-to-caster", false);
        data.selfAngle = jsonFile[missileGroup].value("self-angle", false);
        data.returnLifestealDamageDealt = jsonFile[missileGroup].value("return-lifesteal-damage-dealt", 0.f);
        data.buffBonusDamageValue = jsonFile[missileGroup].value("buff-bonus-damage-value", 0.f);
        data.buffBonusDamageName = Json::getString(jsonFile[missileGroup].value("buff-bonus-damage-name", ""));
        data.buffActivateExceptBuffName = Json::getString(jsonFile.value("buff-activate-except-buff-name", ""));
        data.casterPositionSpawn = jsonFile[missileGroup].value("caster-position-spawn", true);
        data.castAbilityEnd = jsonFile[missileGroup].value("cast-ability-end", false);
        data.castAbilityEndSuccessful = jsonFile[missileGroup].value("cast-ability-end-successful", false);
        data.castAbilityPropOnly = jsonFile[missileGroup].value("cast-ability-prop-only", false);
        data.pointArea = jsonFile[missileGroup].value("point-area", false);
        data.abilityRecastLoop = jsonFile[missileGroup].value("ability-recast-loop", 0.f);
        data.abilityRecastDelay = jsonFile[missileGroup].value("ability-recast-delay", 0.f);
        data.deathEffect = jsonFile[missileGroup].value("death-effect", false);
        data.circularLockUnit = jsonFile[missileGroup].value("circular-lock-unit", false); 
        data.homing = jsonFile[missileGroup].value("homing", false);
        data.homingBasePosition = jsonFile[missileGroup].value("homing-base-position", false);
        data.homingRangeCheck = jsonFile[missileGroup].value("homing-range-check", 0.f);
        data.radius = jsonFile[missileGroup].value("radius", 0.f);
        data.radiusMax = jsonFile[missileGroup].value("radius-max", data.radius);
        data.distance = jsonFile[missileGroup].value("distance", 0.f);
        data.soundNameDamage = Json::getString(jsonFile[missileGroup].value("sound-name-damage", ""));
        data.returnToCasterInstant = jsonFile[missileGroup].value("return-to-caster-instant", false);
        data.spawnPoint = jsonFile[missileGroup].value("spawn-point", false);
        data.propCollideCenter = jsonFile[missileGroup].value("prop-collide-center", false); 
        data.propDestroy = jsonFile[missileGroup].value("prop-destroy", false);
        data.impactDestroy = jsonFile[missileGroup].value("impact-destroy", false);
        data.environmentsDestroy = jsonFile[missileGroup].value("environments-destroy", true);
        data.jumpSpeed = jsonFile[missileGroup].value("jump-speed", 0.f);
        data.jumpSpeedScale = jsonFile[missileGroup].value("jump-speed-scale", 0.f);
        data.homingDelay = jsonFile[missileGroup].value("homing-delay", 0.f);
        data.homingAngleSpeed = jsonFile[missileGroup].value("homing-angle-speed", 0.f);
        data.cameraShakeDamage = jsonFile[missileGroup].value("camera-shake-damage", 0.f);
        data.ownerTexture = jsonFile[missileGroup].value("owner-texture", false);
        data.absorb = jsonFile[missileGroup].value("absorb", false);
        data.immune = jsonFile[missileGroup].value("immune", false);
        data.textureChainRepeat = jsonFile[missileGroup].value("texture-chain-repeat", false);
        data.useParticlesOrigin = jsonFile[missileGroup].value("use-particles-origin", false);
        data.useParticlesCenter = jsonFile[missileGroup].value("use-particles-center", false);
        data.damageReduction = jsonFile[missileGroup].value("damage-reduction", 0.f);
        data.environmentDestroy = jsonFile[missileGroup].value("environment-destroy", true);
        data.sfxExternal = jsonFile[missileGroup].value("sfx-external", true);
        data.flipParticles = jsonFile[missileGroup].value("flip-particles", false);
        data.castMissileMovement = jsonFile[missileGroup].value("cast-missile-movement", false);
        data.circleResetTargets = jsonFile.value("circle-reset-targets", false);
        data.weaponDamage = jsonFile[missileGroup].value("weapon-damage", false);
        data.particlesCount = jsonFile[missileGroup].value("particles-count", 6);
        data.particlesDuration = jsonFile[missileGroup].value("particles-duration", 0.4f);
        data.particlesSize = jsonFile[missileGroup].value("particles-size", 25.f);
        data.particlesFrequency = jsonFile[missileGroup].value("particles-frequency", 0.f);
        data.maxTargets = jsonFile[missileGroup].value("max-targets", 0);
        data.converge = jsonFile[missileGroup].value("converge", false);
        data.grabItems = jsonFile[missileGroup].value("grab-items", false);

        if (data.bounceTargets == -1)
            data.bounceTargets = 99999;

        std::string movementType = jsonFile[missileGroup].value("movement-type", "linear");
        
        if (movementType == "circle")
            data.movementType = MovementType::mtCircular;
        else
            data.movementType = MovementType::mtLinear;

        std::string missileType = Json::getString(jsonFile[missileGroup].value("type", "projectile"));

        if (missileType == "projectile")
            data.type = MissileType::mtProjectile;
        else if (missileType == "beam")
            data.type = MissileType::mtBeam;

        if (jsonFile[missileGroup]["particles-origin"].size() > 0)
            data.particlesOrigin = sf::Vector2f(jsonFile[missileGroup]["particles-origin"].value("x", 0.f), jsonFile[missileGroup]["particles-origin"].value("y", 0.f));

        data.distanceAxis = sf::Vector2f(1.f, 1.f);
        if (jsonFile[missileGroup]["distance-axis"].size() > 0)
            data.distanceAxis = sf::Vector2f(jsonFile[missileGroup]["distance-axis"][0].value("x", 1.f), jsonFile[missileGroup]["distance-axis"][1].value("y", 1.f));

        if (jsonFile[missileGroup]["rgba"].size() == 4)
            data.color = sf::Color(jsonFile[missileGroup]["rgba"][0].value("red", 255),
                                   jsonFile[missileGroup]["rgba"][1].value("green", 255),
                                   jsonFile[missileGroup]["rgba"][2].value("blue", 255),
                                   jsonFile[missileGroup]["rgba"][3].value("alpha", 255));
        else
            data.color = sf::Color(255, 255, 255, 255);

        if (jsonFile[missileGroup]["particles-rgba"].size() == 4)
            data.particlesRgba = sf::Color(jsonFile[missileGroup]["particles-rgba"][0].value("red", 255),
                jsonFile[missileGroup]["particles-rgba"][1].value("green", 255),
                jsonFile[missileGroup]["particles-rgba"][2].value("blue", 255),
                jsonFile[missileGroup]["particles-rgba"][3].value("alpha", 255));
        else
            data.particlesRgba = sf::Color(255, 255, 255, 255);

        if (jsonFile[missileGroup]["shaders"].size() > 0)
        {
            data.shaders.color.emplace_back(sf::Vector2f(jsonFile[missileGroup]["shaders"]["color"]["min"].value("red", 255), jsonFile[missileGroup]["shaders"]["color"]["max"].value("red", 255)));
            data.shaders.color.emplace_back(sf::Vector2f(jsonFile[missileGroup]["shaders"]["color"]["min"].value("green", 255), jsonFile[missileGroup]["shaders"]["color"]["max"].value("green", 255)));
            data.shaders.color.emplace_back(sf::Vector2f(jsonFile[missileGroup]["shaders"]["color"]["min"].value("blue", 255), jsonFile[missileGroup]["shaders"]["color"]["max"].value("blue", 255)));
            data.shaders.color.emplace_back(sf::Vector2f(jsonFile[missileGroup]["shaders"]["color"]["min"].value("alpha", 255), jsonFile[missileGroup]["shaders"]["color"]["max"].value("alpha", 255)));
            data.shaders.fadeTime = sf::Vector2f(jsonFile[missileGroup]["shaders"]["fade-time"].value("min", 0.5f), jsonFile[missileGroup]["shaders"]["fade-time"].value("max", 0.5f));
            data.shaders.shape = jsonFile[missileGroup]["shaders"].value("shape", "circle") == "rectangle" ? ShaderShape::sfRectangle : ShaderShape::sfCircle;
            data.shaders.radius = sf::Vector2f(jsonFile[missileGroup]["shaders"]["radius"].value("min", 3.f), jsonFile[missileGroup]["shaders"]["radius"].value("max", 5.f));
            data.shaders.frequency = jsonFile[missileGroup]["shaders"].value("frequency", 0.06f);
            data.shaders.time = sf::Vector2f(jsonFile[missileGroup]["shaders"]["time"].value("min", 20.f), jsonFile[missileGroup]["shaders"]["time"].value("max", 50.f));
            data.shaders.size = sf::Vector2f(jsonFile[missileGroup]["shaders"]["size"].value("min", 1.f), jsonFile[missileGroup]["shaders"]["size"].value("max", 3.f));
            data.shaders.speed = sf::Vector2f(jsonFile[missileGroup]["shaders"]["speed"].value("min", 100.f), jsonFile[missileGroup]["shaders"]["speed"].value("max", 300.f));
        }
        else
            data.shaders.shape = ShaderShape::sfNone;

        data.target = nullptr;

        return data;
    }

    bool updateAttributes(MissileData &missileData, Stats::Stats *stats, int maxCharge)
    {
        if (missileData.updateAttributeLock || !stats)
            return false;

        missileData.damage = missileData.damageBase;
        missileData.damageBoomerang = missileData.damageBoomerangBase;
        missileData.criticalChance = missileData.criticalChanceBase;
        missileData.range = missileData.rangeBase;
        missileData.speed = missileData.speedBase;
        missileData.scale = missileData.scaleBase;

        for (auto& attributeData : missileData.attributes)
            for (auto& attribute : stats->attributes)
                if (attributeData.name == attribute.name)
                {
                    float attributeExtra = 1.f;
                    if (attributeData.attributesUse)
                        for (auto& subAttributeData : missileData.attributes)
                            if (attributeData.name != subAttributeData.name && subAttributeData.attributesValue > 0.f)
                                for (auto& subAttribute : stats->attributes)
                                    if (subAttributeData.name == subAttribute.name)
                                    {
                                        attributeExtra += (subAttributeData.attributesValue * Stats::getAttributeDirect(subAttribute, stats)) / 100.f;
                                        break;
                                    }

                    float attributeValue = 0.f;
                    float attributeRealValue = Stats::getAttributeDirect(attribute, stats);
                    if (attributeData.name == "CHARGED-POWER" && maxCharge >= 0)
                        attributeRealValue = maxCharge;

                    attributeValue = (attributeData.damage * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.damageCap && attributeData.damageCap > 0.f)
                        attributeValue = attributeData.damageCap;

                    missileData.damage += attributeValue;

                    attributeValue = (attributeData.damageBoomerang * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.damageBoomerangCap && attributeData.damageBoomerangCap > 0.f)
                        attributeValue = attributeData.damageBoomerangCap;

                    missileData.damageBoomerang += attributeValue;

                    attributeValue = (attributeData.criticalChance * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.criticalChanceCap && attributeData.criticalChanceCap > 0.f)
                        attributeValue = attributeData.criticalChanceCap;

                    missileData.criticalChance += attributeValue;

                    attributeValue = (attributeData.range * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.rangeCap && attributeData.rangeCap > 0.f)
                        attributeValue = attributeData.rangeCap;

                    missileData.range += attributeValue;

                    attributeValue = (attributeData.speed * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.speedCap && attributeData.speedCap > 0.f)
                        attributeValue = attributeData.speedCap;

                    missileData.speed += (attributeValue / 100.f);

                    attributeValue = (attributeData.scale * attributeExtra) * attributeRealValue;
                    if (attributeValue > attributeData.scaleCap && attributeData.scaleCap > 0.f)
                        attributeValue = attributeData.scaleCap;

                    missileData.scale += (attributeValue / 100.f);
                }

        return true;
    }

    float getFieldAttribute(MissileData &missileData, Stats::Stats *stats, MissileAttributeType type, int maxCharge)
    {
        updateAttributes(missileData, stats, maxCharge);
        MissileData currentData = missileData;

        if (maxCharge >= 0)
            updateAttributes(missileData, stats, -1);

        switch (type)
        {
            case MissileAttributeType::matDamage:
            {
                return currentData.damage;
                break;
            }
            case MissileAttributeType::matDamageBoomerang:
            {
                return currentData.damageBoomerang;
                break;
            }
            case MissileAttributeType::matCriticalChance:
            {
                return currentData.criticalChance;
                break;
            }
            case MissileAttributeType::matRange:
            {
                return currentData.range;
                break;
            }
            case MissileAttributeType::matSpeed:
            {
                return currentData.speed;
                break;
            }
            case MissileAttributeType::matScale:
            {
                return currentData.scale;
                break;
            }
        }

        return 0.f;
    }

    std::string getField(MissileData &missileData, Unit *unit, std::string fieldName, Manager *manager)
    {
        Stats::Stats* stats = nullptr;
        if (unit != nullptr)
            stats = unit->stats;

        int fullCharge = -1;
        if (fieldName.find(',') >= 0 && fieldName.find(',') <= fieldName.size())
        {
            std::vector<std::string> parameters = TextLib::getSplit(fieldName, ",");

            if (parameters.size() <= 2)
                if (parameters.at(1) == "full")
                    fullCharge = 100;
                else if (parameters.at(1) == "empty")
                    fullCharge = 0;

            fieldName = parameters.at(0);
        }      

        if (fieldName == "damage")
            return TextLib::floatToStringDamage(getFieldAttribute(missileData, stats, MissileAttributeType::matDamage, fullCharge), 0, true, manager);
        if (fieldName == "damage-base")
            return TextLib::floatToStringDamage(missileData.damage, 0, true, manager);
        if (fieldName == "damage-boomerang")
            return TextLib::floatToStringDamage(getFieldAttribute(missileData, stats, MissileAttributeType::matDamageBoomerang, fullCharge), 0, true, manager);
        if (fieldName == "damage-reduction")
            return TextLib::floatToStringDamage(missileData.damageReduction, 2, true, manager);
        if (fieldName == "ability-recast-loop")
            return TextLib::floatToString(missileData.abilityRecastLoop, 2);
        if (fieldName == "delay-boomerang")
            return TextLib::floatToString(missileData.delayBoomerang, 2);
        if (fieldName == "range")
            return boost::lexical_cast<std::string>(getFieldAttribute(missileData, stats, MissileAttributeType::matRange, fullCharge));
        if (fieldName == "range-base")
            return boost::lexical_cast<std::string>(missileData.range);
        if (fieldName == "buff-bonus-damage-value")
            return TextLib::floatToString(missileData.buffBonusDamageValue, 2);
        if (fieldName == "buff-bonus-damage-name")
            return missileData.buffBonusDamageName;
        if (fieldName == "damage-type")
            return TextLib::getDamageType((int)missileData.damageType, manager->language);
        if (fieldName == "bounce-wall-limit")
            return boost::lexical_cast<std::string>(missileData.bounceWallLimit);
        if (fieldName == "kill-energy-restore")
            return boost::lexical_cast<std::string>(missileData.killEnergyRestore);
        if (fieldName == "lifesteal")
            return boost::lexical_cast<std::string>(missileData.lifesteal);
        if (fieldName == "critical-chance")
            return boost::lexical_cast<std::string>(getFieldAttribute(missileData, stats, MissileAttributeType::matCriticalChance, fullCharge));
        if (fieldName == "critical-chance-base")
            return boost::lexical_cast<std::string>(missileData.criticalChance);
        if (fieldName == "bounce-reduction-percent")
            return boost::lexical_cast<std::string>(missileData.bounceReductionPercent);
        if (fieldName == "bounce-reduction-max")
            return boost::lexical_cast<std::string>(missileData.bounceReductionMax);
        if (fieldName == "bounce-range")
            return boost::lexical_cast<std::string>(missileData.bounceRange);
        if (fieldName == "bounce-targets")
            return boost::lexical_cast<std::string>(missileData.bounceTargets);
        if (fieldName == "bounce-single-target-energy-reduction")
            return boost::lexical_cast<std::string>(missileData.bounceSingleTargetEnergyReduction);
        if (fieldName == "return-lifesteal-damage-dealt")
            return boost::lexical_cast<std::string>(missileData.returnLifestealDamageDealt);
        if (fieldName == "speed")
            return boost::lexical_cast<std::string>(getFieldAttribute(missileData, stats, MissileAttributeType::matSpeed, fullCharge));
        if (fieldName == "speed-base")
            return boost::lexical_cast<std::string>(missileData.speed);
        if (fieldName == "scale")
            return boost::lexical_cast<std::string>(getFieldAttribute(missileData, stats, MissileAttributeType::matScale, fullCharge));
        if (fieldName == "scale-base")
            return boost::lexical_cast<std::string>(missileData.scale);

        return "";
    }
}
