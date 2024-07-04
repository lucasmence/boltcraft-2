#include <boost/lexical_cast.hpp>
#include <math.h>
#include <time.h>

#include "damage.hpp"
#include "../manager.hpp"
#include "../unit/unit.hpp"
#include "../library/constant.hpp"
#include "../library/sfxLib.hpp"
#include "../library/mathLib.hpp"

namespace Damage
{
    float dealDamage(Manager *manager,
                    Unit &target,
                    Unit &owner,
                    DamageType type,
                    float lifesteal,
                    float value,
                    float efficiency,
                    sf::Vector2f position,
                    sf::Vector2f positionLifesteal,
                    int ownerId,
                    float criticalChance,
                    bool ignoreArmor,
                    std::string source,
                    bool sessionSource,
                    bool damageShieldsOnly,
                    bool weapon)
    {
        if (value > 0.f && target.hiddenTimer <= 0.f && target.invulnerabilityTimer <= 0.f && target.etherealTimer <= 0.f)
        {
            if (weapon && owner.stats->weaponDamage > 0.f)
                value = value * (1.f + owner.stats->weaponDamage);

            if (value > 1.f)
                value = std::trunc(value);

            bool critical = false;
            float criticalValue = rand() % 100;
            FloatingTextType textType = FloatingTextType::fttDamagePhysical;
            float criticalChanceValue = criticalChance > 0.f ? (criticalChance + owner.stats->criticalChance) : 0.f;

            if (criticalValue <= criticalChanceValue && type != DamageType::dtPure && criticalChanceValue > 0.f && owner.player->type == playerType::ptHuman)
            {
                critical = true;
                value = value * 2;
            }

            float armorReduction = 0.f;

            switch (type)
            {
                case DamageType::dtPhysical:
                {
                    armorReduction = MathLib::getDamageReduction(Stats::getAttribute(Stats::AttributeType::atPhysicalArmor, target.stats));
                    break;
                }
                case DamageType::dtMagical:
                {
                    textType = FloatingTextType::fttDamageMagical;
                    armorReduction = MathLib::getDamageReduction(Stats::getAttribute(Stats::AttributeType::atMagicalArmor, target.stats));
                    break;
                }
                case DamageType::dtPure:
                {
                    ignoreArmor = true;
                    textType = FloatingTextType::fttDamagePure;
                    break;
                }
            }

            if (ignoreArmor)
                armorReduction = 1.f;

            if (armorReduction < 0.f)
                armorReduction = 0.f;

            value = (value * armorReduction);
   
            if (value > 1.f)
                value = std::trunc(value);

            value *= owner.damagePercent;
            value *= efficiency;

            if (sessionSource)
                owner.eventListener(UnitListenerEvent::uleDealDamageSession, &target, 0, value, source);
            else if (critical)
                owner.eventListener(UnitListenerEvent::uleDealDamageCritical, &target, 0, value, source);
            else
                owner.eventListener(UnitListenerEvent::uleDealDamage, &target, 0, value, source);
            target.eventListener(UnitListenerEvent::uleTakeDamage, &owner, 0, value, source);

            Unit* finalTarget = &target;
            
            if (target.isSegment && target.head && target.head->alive)
            {
                finalTarget = target.head;
                if (target.head->segmentTotalDamageCooldown <= 0.f)
                    target.head->segmentTotalDamageCooldown = target.head->segmentTotalDamageCooldownMax;
                else
                    value *= target.head->segment.damageReduction;
                
            }
            else if (target.segments.size() > 0)
                target.segmentTotalDamageCooldown = target.segmentTotalDamageCooldownMax;

            float valueTextDamage = value;
            float valueTextDamageShield = 0.f; 

            if (finalTarget->stats->shield > 0.f)
            {
                finalTarget->stats->shield -= value;
                valueTextDamageShield = value;
                valueTextDamage = 0.f;
                if (finalTarget->stats->shield < 0.f && !damageShieldsOnly)
                {
                    valueTextDamageShield = value + finalTarget->stats->shield;
                    valueTextDamage = finalTarget->stats->shield * -1;
                    finalTarget->stats->health += finalTarget->stats->shield;
                    finalTarget->stats->shield = 0.f;
                }
            }
            else if (!damageShieldsOnly)
                finalTarget->stats->health -= value;

            owner.player->statistics.addDamage(valueTextDamage, type, statisticsDamageCondition::sdcDealt, critical);
            target.player->statistics.addDamage(valueTextDamage, type, statisticsDamageCondition::sdcTaken, critical);
            target.player->statistics.shieldDamageAbsorbed += valueTextDamageShield;

            if (owner.player->type == playerType::ptHuman && value >= 1000.0)
                manager->achievementData.spellburst = true;

            valueTextDamage = std::trunc(valueTextDamage);
            valueTextDamageShield = std::trunc(valueTextDamageShield);

            if (valueTextDamage >= 1.f && !damageShieldsOnly)
                addFloatingText(manager, valueTextDamage, position, textType, ownerId, value, critical, false, true);
            if (valueTextDamageShield >= 1.f)
                addFloatingText(manager, valueTextDamageShield, position, textType, ownerId, value, critical, true, true);
            
            target.eventAttacked(owner);

            target.setInvisibility(false);

            if (lifesteal > 0.f && Stats::getAttribute(Stats::AttributeType::atHealth, owner.stats) < Stats::getAttribute(Stats::AttributeType::atHealthMax, owner.stats))
            {
                float healValue = (value * lifesteal);
                owner.stats->health += healValue;
                addFloatingText(manager, round(healValue), positionLifesteal, FloatingTextType::fttHeal, owner.owner, healValue, false, false, true);
            }

            if (target.stats->health <= 0.f && target.alive && !target.fatalDamage)
            {
                owner.player->statistics.enemiesKilled++;
                target.fatalDamage = true;

                if (target.getId() != owner.getId() && !target.isSegment)
                {
                    if (target.summoned || target.summonedPortal || !target.giveRewards)
                        owner.eventListener(UnitListenerEvent::uleKillUnitSummoned, &target, 0, value, source);
                    else
                        owner.eventListener(UnitListenerEvent::uleKillUnit, &target, 0, value, source);

                    if (owner.summoned && owner.player->type == playerType::ptHuman)
                    {
                        owner.manager->achievementData.mesmer = true;
                        if (owner.summoned && owner.player->type == playerType::ptHuman && owner.getName() == "madness-totem")
                            owner.manager->achievementData.madnessTotemKill = true;
                    }
                }
                
                target.eventListener(UnitListenerEvent::uleFatalDamage, &owner, 0, value, source);
            }

            if (valueTextDamage > 0.f || valueTextDamageShield > 0.f)
            {
                target.model->colorDamageTrigger();
                if (target.hitAnimation)
                    target.model->playAnimation("hit", 0.f, 0.f, true);
            }    

            if (manager->hud->owner == &owner && &target)
            {
                bool successChange = true;
                if (manager->hud->unitTooltip)
                    if (manager->hud->unitTooltip->elite && !target.elite)
                        successChange = false;

                if (successChange)
                    manager->hud->unitTooltip = &target;
            }
                
            return value;
        } else
            return 0.f;

    }

    void heal(Manager *manager,
              float value,
              sf::Vector2f position,
              int ownerId,
              Unit* unit)
    {
        if (value > 0.f && 
            unit->hiddenTimer <= 0.f && 
            (unit->invisibilityTimer <= 0.f || (unit->invisibilityTimer > 0.f && unit->player->type == playerType::ptHuman)) &&
            Stats::getAttribute(Stats::AttributeType::atHealthMax, unit->stats) > Stats::getAttribute(Stats::AttributeType::atHealth, unit->stats))
        {
            unit->player->statistics.healthHealed += value; 
            unit->stats->health += value;
            addFloatingText(manager, round(value), position, FloatingTextType::fttHeal, ownerId, value, false, false, true);
        }
    }

    void addFloatingText(Manager *manager,
                         std::string value,
                         sf::Vector2f position,
                         FloatingTextType type,
                         int ownerId,
                         float originalValue,
                         bool critical,
                         bool mustBeUpdated,
                         bool shield,
                         bool bounce)
    {
        bool updateText = false;

        if (mustBeUpdated)
            for (auto floatingTextIndex : manager->floatingTexts)
                if (floatingTextIndex->ownerId == ownerId && floatingTextIndex->type == type && floatingTextIndex->shield == shield)
                {
                    updateText = true;
                    floatingTextIndex->updateValue(originalValue, critical);
                    floatingTextIndex->originalPosition = position;
                    floatingTextIndex->reset();
                }

        if (!updateText)
        {
            FloatingText *floatingText = new FloatingText(value,
                                                          position,
                                                          type,
                                                          ownerId,
                                                          originalValue,
                                                          manager,
                                                          critical, 
                                                          shield,
                                                          false,  
                                                          bounce);
            manager->addFloatingText(*floatingText);
        }
    }

    void addFloatingText(Manager *manager,
                         float value,
                         sf::Vector2f position,
                         FloatingTextType type,
                         int ownerId,
                         float originalValue,
                         bool critical,
                         bool shield,
                         bool bounce)
    {
        addFloatingText(manager,
                        boost::lexical_cast<std::string>(value),
                        position,
                        type,
                        ownerId,
                        originalValue,
                        critical,
                        true,
                        shield,
                        bounce);
    }

    void shareExperience(Manager *manager, int level, int owner)
    {
        for (auto &unitTarget : manager->units)
            if (unitTarget->owner != owner && unitTarget->alive && unitTarget->hero)
                gainExperience(manager, unitTarget, level);
    }

    void gainExperience(Manager *manager, Unit *unit, int value)
    {
        if (Stats::gainExperience(unit->stats, value, manager->globalSettings.levelCap))
        {
            addFloatingText(manager,
                            constant::getField(manager->constantList, "LEVEL-UP", "HUD"),
                            unit->model->getPosition(PositionRegion::prCenter),
                            FloatingTextType::fttPowerUp,
                            unit->owner);

            unit->stats->health += Stats::getAttribute(Stats::AttributeType::atHealthMax, unit->stats) * manager->healthRestorePerLevel;
            unit->stats->energy += Stats::getAttribute(Stats::AttributeType::atEnergyMax, unit->stats) * manager->healthRestorePerLevel;

            manager->playSound("special-effects/level-up");

            SpecialEffect *specialEffect = new SpecialEffect(manager);
            specialEffect->load("special/level-up",
                                unit->model->getPosition(PositionRegion::prDefault));
            specialEffect->model->sprite->setScale(2.f, 2.f);
            specialEffect->limitedTime = true;
            specialEffect->setTarget(unit);
            for (auto &ability : unit->abilities)
                ability->setAttributeUpdate(true);

            manager->addSpecialEffect(*specialEffect);

            if (unit == manager->hud->owner)
                manager->hud->checkSkillTree();
        }

        addFloatingText(manager,
                        value,
                        unit->model->getPosition(PositionRegion::prCenter),
                        FloatingTextType::fttExp,
                        unit->owner,
                        value,
                        false);

        if (unit == manager->hud->owner)
            manager->hud->experienceBar->drawReset();
    }

    void shareGold(Manager *manager, int level, int owner, sf::Vector2f position)
    {
        int goldValue = round(level * manager->goldPerLevel);

        if (!manager->globalSettings.goldDrop)
        {
            bool giveGold = false;
            for (auto& player : manager->players)
                if (owner != player->id && player->type == playerType::ptHuman)
                {
                    player->statistics.totalGoldSum += goldValue;
                    player->gold += goldValue;
                    giveGold = true;
                }

            if (giveGold)
                sfxlib::addPowerUp(manager, "special/gold-coin", "", position, "", 0, 1.f, 1.f, false, true, "+" + boost::lexical_cast<std::string>(goldValue), FloatingTextType::fttGold, owner, goldValue);
        }
        else
        {
            std::vector<int> listValues;
            listValues.clear();

            listValues = MathLib::dissolveValue(manager->goldCoinsValue, goldValue);
            for (auto& valueIndex : listValues)
            {
                Item* item = new Item("items/" + manager->goldCoinsItem.at(valueIndex), position, manager);
                
                item->naturalSpawn = true;
                item->setBounce();
                manager->addItem(*item);
            }
        }
    }
}
