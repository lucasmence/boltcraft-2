#include "buff.hpp"
#include "../manager.hpp"
#include "../combat/damage.hpp"
#include "../library/mathLib.hpp"
#include "../library/sfxLib.hpp"
#include "../library/playerLib.hpp"

Buff::Buff()
{
    this->buffsBlacklist.clear();
    this->buffsWhitelist.clear();
    this->abilityParent = nullptr;
    this->abilitiesData.clear();
    this->specializations.clear();
    this->invisible = 0.f;
    this->invisibleInvulnerability = 0.5f;
    this->damageType = 1;
    this->group = 0;
    this->targetsLimit = 0;
    this->damageInstantPercentageMissingHealth = 0.f;
    this->targetKillCooldownReductionPercentage = 0.f;
    this->knockbackSpeed = 0.f;
    this->tenacity = 0.f;
    this->ignoreTenacity = false;
    this->knockbackMissile = false;
    this->color = sf::Color(255, 255, 255, 255);
    this->colorSfx = sf::Color(255, 255, 255, 255);
    this->stackable = false;
    this->energyRestore = 0.f;
    this->energyRestoreInstant = 0.f;
    this->maximumRange = 0.f;
    this->percentageEnergyRestore = false;
    this->damageInstantPercentageCurrentHealth = 0.f;
    this->shieldValue = 0.f;
    this->enchantInterval = 0.5f;
    this->foodInstant = 0.f;
    this->food = 0.f;
    this->foodEfficiency = 0.f;
    this->abilityEfficiency = 0.f;
    this->executeHealthBelow = 0.f;
    this->executeHealthBelowElite = 0.f;
    this->criticalChanceBonus = 0.f;
    this->resetable = true;
    this->kill = false;
    this->removeDebuff = false;
    this->silence = false;
    this->disarm = false;
    this->disable = false;
    this->airborne = false;
    this->sleep = false;
    this->banish = false;
    this->workAgainstSummonedUnit = true;
    this->useCustomPosition = false;
    this->removeOnDebuff = false;
    this->snare = false;
    this->ghost = false;
    this->updateBuff = false;
    this->useOwnerPosition = false;
    this->taunt = false;
    this->forceTaunt = false;
    this->damageShieldsOnly = false;
    this->textureBeamRepeat = false;
    this->sessionDamage = false;
    this->surpriseAttack = false;
    this->resetWhenStacksFull = false;
    this->removeInvisibility = false;
    this->saturation = false;
    this->groundImmunity = false;
    this->lethalDamage = true;
    this->immunity = "";
    this->armorMagical = 0.f;
    this->armorPhysical = 0.f;
    this->attackDamage = 0.f;
    this->attackSpeed = 0.f;
    this->buffType = BuffType::btBuff;
    this->criticalChance = 0.f;
    this->damage = 0.f;
    this->damageInstant = 0.f;
    this->damageInstantStack = 0.f;
    this->lifesteal = 0.f;
    this->movementSpeed = 0.f;
    this->movementSpeedStack = 0.f;
    this->percentage = 0.f;
    this->percentageDamageInstant = 0.f;
    this->percentageDamage = 0.f;
    this->cooldownReduction = 0.f;
    this->stun = 0.f;
    this->effectRange = 0.f;
    this->scaleSfx = 1.f;
    this->scaleBeamSfx = 1.f;
    this->blindnessRange = 0.f;
    this->animationSpeed = 1.f;
    this->energyCostReduction = 0.f;
    this->attributesScale = 1.f;
    this->efficiencyRange = 0.f;
    this->efficiencyMinValue = 0.f;
    this->adrenalineRestore = 0;
    this->adrenalineRestoreInstant = 0;
    this->goldGain = 0;
    this->specialEffectPointTexture = "";
    this->comboTrigger = "";
    this->adrenalineRestoreWeapon = "";
    this->enchant = EnchantType::etNone;
}
Buff::~Buff()
{
    this->manager->log->append("Destroying buff...");
    for (auto &session : this->sessions)
        this->deactivate(session);
    this->abilityParent = nullptr;
}

std::string Buff::getField(std::string fieldName)
{
    int chargeValue = -1;
    this->getFieldChargeValue(fieldName, chargeValue);

    this->attributeUpdate = true;

    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage", chargeValue), 0, true, this->manager);
    if (fieldName == "damage-currency")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage", chargeValue), 2, true, this->manager);
    if (fieldName == "ability-efficiency")
        return TextLib::floatToString(this->abilityEfficiency, 2);
    if (fieldName == "energy-restore")
        return TextLib::floatToString(this->energyRestore + this->getAttributesValue("energy-restore"), 2); 
    if (fieldName == "energy-restore-instant")
        return TextLib::floatToString(this->energyRestoreInstant + this->getAttributesValue("energy-restore-instant"), 2);
    if (fieldName == "energy-cost-reduction")
        return TextLib::floatToString(this->energyCostReduction + this->getAttributesValue("energy-cost-reduction"), 0);
    if (fieldName == "attributes-scale")
        return TextLib::floatToString(this->attributesScale + this->getAttributesValue("attributes-scale"), 0);
    if (fieldName == "maximum-range")
        return boost::lexical_cast<std::string>(this->maximumRange);
    if (fieldName == "effect-range")
        return boost::lexical_cast<std::string>(this->effectRange);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "stun")
        return TextLib::floatToString(this->stun + this->getAttributesValue("stun", chargeValue), 2);
    if (fieldName == "invisible")
        return TextLib::floatToString(this->invisible + this->getAttributesValue("invisible"), 2);
    if (fieldName == "damage-instant")
        return TextLib::floatToStringDamage(this->damageInstant + this->getAttributesValue("damage-instant"), 0, true, this->manager);
    if (fieldName == "damage-instant-stack")
        return TextLib::floatToStringDamage(this->damageInstantStack + this->getAttributesValue("damage-instant-stack"), 0, true, this->manager);
    if (fieldName == "damage-instant-currency")
        return TextLib::floatToStringDamage(this->damageInstant + this->getAttributesValue("damage-instant"), 2, true, this->manager);
    if (fieldName == "damage-instant-stack-currency")
        return TextLib::floatToStringDamage(this->damageInstantStack + this->getAttributesValue("damage-instant-stack"), 2, true, this->manager);
    if (fieldName == "adrenaline-restore")
        return boost::lexical_cast<std::string>(this->adrenalineRestore);
    if (fieldName == "adrenaline-restore-instant")
        return boost::lexical_cast<std::string>(this->adrenalineRestoreInstant);
    if (fieldName == "lifesteal")
        return TextLib::floatToString(this->lifesteal, 2);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->criticalChance);
    if (fieldName == "movement-speed")
        return TextLib::floatToString(this->movementSpeed + this->getAttributesValue("movement-speed", chargeValue), 0);
    if (fieldName == "movement-speed-stack")
        return TextLib::floatToString(this->movementSpeedStack + this->getAttributesValue("movement-speed-stack", chargeValue), 0);
    if (fieldName == "attack-speed")
        return boost::lexical_cast<std::string>(this->attackSpeed);
    if (fieldName == "attack-damage")
        return boost::lexical_cast<std::string>(this->attackDamage);
    if (fieldName == "armor-physical")
        return TextLib::floatToString(this->armorPhysical + this->getAttributesValue("armor-physical"), 2);
    if (fieldName == "armor-magical")
        return TextLib::floatToString(this->armorMagical + this->getAttributesValue("armor-magical"), 2);
    if (fieldName == "knockback-speed")
        return boost::lexical_cast<std::string>(this->knockbackSpeed + this->getAttributesValue("knockback-speed")) ;
    if (fieldName == "tenacity")
        return boost::lexical_cast<std::string>(this->tenacity);
    if (fieldName == "buff-type")
        return boost::lexical_cast<std::string>(static_cast<int>(this->buffType));
    if (fieldName == "blindness-range")
        return TextLib::floatToString(this->getAttributesValue("blindness-range"), 0);
    if (fieldName == "shield-value")
        return TextLib::floatToString(this->shieldValue + this->getAttributesValue("shield-value"), 0);
    if (fieldName == "food")
        return TextLib::floatToString(this->food, 0.f);
    if (fieldName == "food-instant")
        return TextLib::floatToString(this->foodInstant, 0.f);
    if (fieldName == "food-instant-decimal")
        return TextLib::floatToString(this->foodInstant, 2);
    if (fieldName == "food-efficiency")
        return TextLib::floatToString(this->foodEfficiency, 0.f);
    if (fieldName == "efficiency-min-value")
        return TextLib::floatToString(this->efficiencyMinValue, 0.f);
    if (fieldName == "efficiency-range")
        return TextLib::floatToString(this->efficiencyRange, 0.f);
    if (fieldName == "execute-health-below")
        return TextLib::floatToString(this->executeHealthBelow, 2);
    if (fieldName == "execute-health-below-elite")
        return TextLib::floatToString(this->executeHealthBelowElite, 2);
    if (fieldName == "cooldown-reduction")
        return TextLib::floatToString(this->cooldownReduction, 2);
    if (fieldName == "gold-gain")
        return boost::lexical_cast<std::string>(this->goldGain);
    if (fieldName == "critical-chance-bonus")
        return TextLib::floatToString(this->criticalChanceBonus + this->getAttributesValue("critical-chance-bonus"), 0);

    if (fieldName == "percentage")
    {
        if (this->percentage)
            return "%";
        else
            return "";
    }

    if (fieldName == "damage-instant-percentage-current-health")
        return TextLib::floatToStringDamage(this->damageInstantPercentageCurrentHealth, 2, true, this->manager);
    if (fieldName == "damage-instant-percentage-missing-health")
        return TextLib::floatToStringDamage(this->damageInstantPercentageMissingHealth + this->getAttributesValue("damage-instant-percentage-missing-health"), 2, true, this->manager);
    if (fieldName == "target-kill-cooldown-reduction-percentage")
        return boost::lexical_cast<std::string>(this->targetKillCooldownReductionPercentage);

    if (this->stats.attributes.size() > 0)
        for (auto& attribute : this->stats.attributes)
            if (fieldName == attribute.name)
                return boost::lexical_cast<std::string>(Stats::getAttributeDirect(attribute, &this->stats, false));
            else if (fieldName == attribute.name + "-CAPTION")
                return this->manager->language->getField("ATTRIBUTES", attribute.name);

    return SkillSelectUnit::getField(fieldName);
}

bool Buff::setField(std::string fieldName, Data data)
{
    if (fieldName == "shield-value")
        this->shieldValue = data.asFloat;
    if (fieldName == "damage-instant")
        this->damageInstant = data.asFloat;
    if (fieldName == "energy-restore-instant")
        this->energyRestoreInstant = data.asFloat;

    return SkillSelectUnit::setField(fieldName, data);
}

bool Buff::loadAttributes(json& jsonFile)
{
    this->stats.attributes.clear();

    std::string group = "attributes";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        Stats::Attribute attribute;
        attribute.reset();
        attribute.name = jsonFile[group][fieldIndex].value("name", "");
        attribute.base = jsonFile[group][fieldIndex].value("value", 0.f);
        this->stats.attributes.emplace_back(attribute);
    }

    return Ability::loadAttributes(jsonFile);
}

bool Buff::load(json& jsonFile)
{
    SkillSelectUnit::load(jsonFile);

    this->kill = jsonFile.value("kill", false);
    this->stun = jsonFile.value("stun", 0.f);
    this->invisible = jsonFile.value("invisible", 0.f);
    this->invisibleInvulnerability = jsonFile.value("invisible-invulnerability", 0.5f);
    this->damage = jsonFile.value("damage", 0.f);
    this->energyRestore = jsonFile.value("energy-restore", 0.f);
    this->energyRestoreInstant = jsonFile.value("energy-restore-instant", 0.f);
    this->percentageEnergyRestore = (jsonFile.value("energy-restore-percentage", false));
    this->energyCostReduction = jsonFile.value("energy-cost-reduction", 0.f);
    this->attributesScale = jsonFile.value("attributes-scale", 1.f);
    this->maximumRange = jsonFile.value("maximum-range", 0.f);
    this->effectRange = jsonFile.value("effect-range", 0.f);
    this->damageInstant = jsonFile.value("damage-instant", 0.f);
    this->damageInstantStack = jsonFile.value("damage-instant-stack", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->movementSpeed = jsonFile.value("movement-speed", 0.f);
    this->movementSpeedStack = jsonFile.value("movement-speed-stack", 0.f);
    this->attackSpeed = jsonFile.value("attack-speed", 0.f);
    this->attackDamage = jsonFile.value("attack-damage", 0.f);
    this->armorPhysical = jsonFile.value("armor-physical", 0.f);
    this->armorMagical = jsonFile.value("armor-magical", 0.f);
    this->knockbackSpeed = jsonFile.value("knockback-speed", 0.f);
    this->efficiencyRange = jsonFile.value("efficiency-range", 0.f);
    this->efficiencyMinValue = jsonFile.value("efficiency-min-value", 0.f);
    this->food = jsonFile.value("food", 0.f);
    this->foodInstant = jsonFile.value("food-instant", 0.f);
    this->foodEfficiency = jsonFile.value("food-efficiency", 0.f);
    this->goldGain = jsonFile.value("gold-gain", 0);
    this->abilityEfficiency = jsonFile.value("ability-efficiency", 0.f);
    this->cooldownReduction = jsonFile.value("cooldown-reduction", 0.f);
    this->executeHealthBelow = jsonFile.value("execute-health-below", 0.f);
    this->executeHealthBelowElite = jsonFile.value("execute-health-below-elite", 0.f);
    this->knockbackMissile = (jsonFile.value("knockback-missile", false));
    this->useCustomPosition = (jsonFile.value("use-custom-position", false));
    this->damageShieldsOnly = (jsonFile.value("damage-shields-only", false));
    this->sessionDamage = (jsonFile.value("session-damage", false));
    this->workAgainstSummonedUnit = (jsonFile.value("work-against-summoned-unit", true));
    this->tenacity = jsonFile.value("tenacity", 0.f);
    this->adrenalineRestore = jsonFile.value("adrenaline-restore", 0);
    this->adrenalineRestoreInstant = jsonFile.value("adrenaline-restore-instant", 0);
    this->adrenalineRestoreWeapon = Json::getString(jsonFile.value("adrenaline-restore-weapon", ""));
    this->animationSpeed = jsonFile.value("animation-speed", 1.f);
    this->percentage = (jsonFile.value("percentage", 0) == 1);
    this->percentageDamageInstant = jsonFile.value("damage-instant-percentage", false);
    this->percentageDamage = jsonFile.value("damage-percentage", false);
    this->updateBuff = jsonFile.value("update-buff", false);
    this->damageType = jsonFile.value("damage-type", 1);
    this->damageInstantPercentageCurrentHealth = jsonFile.value("damage-instant-percentage-current-health", 0.f);
    this->damageInstantPercentageMissingHealth = jsonFile.value("damage-instant-percentage-missing-health", 0.f);
    this->targetKillCooldownReductionPercentage = jsonFile.value("target-kill-cooldown-reduction-percentage", 1.f);
    this->ignoreTenacity = jsonFile.value("ignore-tenacity", false);
    this->removeDebuff = jsonFile.value("remove-debuff", false);
    this->silence = jsonFile.value("silence", false);
    this->disarm = jsonFile.value("disarm", false);
    this->disable = jsonFile.value("disable", false);
    this->airborne = jsonFile.value("airborne", false);
    this->sleep = jsonFile.value("sleep", false);
    this->banish = jsonFile.value("banish", false);
    this->invulnerable = jsonFile.value("invulnerable", false);
    this->ethereal = jsonFile.value("ethereal", false);
    this->removeOnDebuff = jsonFile.value("remove-on-debuff", false);
    this->snare = jsonFile.value("snare", false);
    this->ghost = jsonFile.value("ghost", false);
    this->groundImmunity = jsonFile.value("ground-immunity", false);
    this->useOwnerPosition = jsonFile.value("use-owner-position", false);
    this->shieldValue = jsonFile.value("shield-value", 0.f);
    this->scaleSfx = jsonFile.value("scale-sfx", 1.f);
    this->scaleBeamSfx = jsonFile.value("scale-beam-sfx", 1.f);
    this->textureBeamRepeat = jsonFile.value("texture-beam-repeat", false);
    this->lethalDamage = jsonFile.value("lethal-damage", true);
    this->blindnessRange = jsonFile.value("blindness-range", 0.f);
    this->enchantInterval = jsonFile.value("enchant-interval", 0.5f);
    this->leash = jsonFile.value("leash", false);
    this->taunt = jsonFile.value("taunt", false);
    this->saturation = jsonFile.value("saturation", false);
    this->forceTaunt = jsonFile.value("force-taunt", false);
    this->leashRange = jsonFile.value("leash-range", 0.0f);
    this->leashSpeed = jsonFile.value("leash-speed", this->knockbackSpeed);
    this->surpriseAttack = jsonFile.value("surprise-attack", false);
    this->resetWhenStacksFull = jsonFile.value("reset-when-stacks-full", false);
    this->removeInvisibility = jsonFile.value("remove-invisibility", false);
    this->immunity = jsonFile.value("immunity", "");
    this->specialEffectPointTexture = Json::getString(jsonFile.value("special-effect-point-texture", ""));
    this->comboTrigger = Json::getString(jsonFile.value("combo-trigger", ""));
    this->targetsLimit = jsonFile.value("targets-limit", 0);
    this->criticalChanceBonus = jsonFile.value("critical-chance-bonus", 0.f);

    std::string enchantString = jsonFile.value("enchant-type", "");
    if (enchantString == "fear")
        this->enchant = EnchantType::etFear;
    else if (enchantString == "charm")
        this->enchant = EnchantType::etCharm;
    else if (enchantString == "confusion")
        this->enchant = EnchantType::etConfusion;

    if (jsonFile["rgba"].size() == 4)
    {
        this->color = sf::Color(jsonFile["rgba"][0].value("red", 255),
                                jsonFile["rgba"][1].value("green", 255),
                                jsonFile["rgba"][2].value("blue", 255),
                                jsonFile["rgba"][3].value("alpha", 255));
    }

    if (jsonFile["rgba-sfx"].size() == 4)
    {
        this->colorSfx = sf::Color(jsonFile["rgba-sfx"][0].value("red", 0),
                                   jsonFile["rgba-sfx"][1].value("green", 0),
                                   jsonFile["rgba-sfx"][2].value("blue", 0),
                                   jsonFile["rgba-sfx"][3].value("alpha", 0));
    }

    std::string buffType = jsonFile.value("buff-type", "buff");
    if (buffType == "buff")
        this->buffType = BuffType::btBuff;
    else if (buffType == "debuff")
        this->buffType = BuffType::btDebuff;

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities-data"].size(); fieldIndex++)
        this->abilitiesData.push_back(jsonFile["abilities-data"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["blacklist"].size(); fieldIndex++)
        this->buffsBlacklist.push_back(jsonFile["blacklist"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["whitelist"].size(); fieldIndex++)
        this->buffsWhitelist.push_back(jsonFile["whitelist"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["blocklist"].size(); fieldIndex++)
        this->buffsBlock.push_back(jsonFile["blocklist"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["specializations"].size(); fieldIndex++)
        this->specializations.push_back(jsonFile["specializations"][fieldIndex].value("value", ""));

    this->loadAttributes(jsonFile);
    
    return true;
}

bool Buff::generateFog(float range, sf::Color color, Unit* unit)
{
    if (unit != this->manager->hud->owner)
        return false;

    this->manager->generateFog(range, color);
    unit->sightReduced = true;
    return true;
}
bool Buff::removeFog(Unit* unit)
{
    if (unit != this->manager->hud->owner)
        return false;

    this->manager->removeFog();
    unit->sightReduced = false;
    return true;
}

bool Buff::addBuffs(SkillSelectUnitSession* session)
{
    switch (this->buffType)
    {
        case BuffType::btBuff:
        {
            for (auto& ability : session->target->abilities)
                if (this->checkAbilitiesSpecialization(ability->specialization))
                {
                    ability->efficiency += this->abilityEfficiency;
                }

            if (this->movementSpeed + this->getAttributesValue("movement-speed") != 0.f)
            {
                bool useStack = false;
                if (this->movementSpeedStack + this->getAttributesValue("movement-speed-stack") != 0.f)
                    if (this->stackable && this->resetable && this->getStacks(session->target) > 1)
                    {
                        useStack = true;
                        session->movementSpeedValue = this->movementSpeedStack + this->getAttributesValue("movement-speed-stack");
                    }

                if (!useStack)
                    session->movementSpeedValue = this->movementSpeed + this->getAttributesValue("movement-speed");

                session->target->movement->setMovementSpeedBonus(session->target->movement->getMovementSpeedBonus() +
                    session->target->movement->getMovementSpeed() * (session->movementSpeedValue / 100));
            }
                
            if (this->attackSpeed != 0.f)
                session->target->stats->attackSpeedBonus -= (this->attackSpeed / 100);

            if (this->attackDamage != 0.f)
                session->target->stats->attackDamageBonus += (this->attackDamage / 100);

            if (this->armorPhysical + this->getAttributesValue("armor-physical") != 0.f)
                session->armorPhysicalValue = this->armorPhysical + this->getAttributesValue("armor-physical");
            
            session->target->stats->armorPhysicalBonus += session->armorPhysicalValue;

            if (this->armorMagical + this->getAttributesValue("armor-magical") != 0.f)
                session->armorMagicalValue = this->armorMagical + this->getAttributesValue("armor-magical");
            
            session->target->stats->armorMagicalBonus += session->armorMagicalValue;

            if (this->tenacity != 0.f)
                session->target->stats->tenacityBonus += this->tenacity;

            if (this->shieldValue + this->getAttributesValue("shield-value") > 0.f)
            {
                session->maxShieldValue = this->shieldValue + this->getAttributesValue("shield-value");
                session->target->player->statistics.shieldGenerated += this->shieldValue + this->getAttributesValue("shield-value");
                Stats::addOrSetAttribute(Stats::AttributeType::atShieldMax, session->target->stats, session->maxShieldValue);
            } 

            if (this->criticalChanceBonus + this->getAttributesValue("critical-chance-bonus") > 0.f)
            {
                session->criticalChanceBonusValue = this->criticalChanceBonus + this->getAttributesValue("critical-chance-bonus");
                session->target->stats->criticalChance += session->criticalChanceBonusValue;
            }

            session->attributesScale = this->attributesScale + this->getAttributesValue("attributes-scale");

            if (this->stats.attributes.size() > 0)
            {
                Stats::copyAttributes(&this->stats, session->target->stats, false, session->attributesScale);

                for (auto& ability : session->target->abilities)
                    ability->setAttributeUpdate(true);
            }
            break;
        }
        case BuffType::btDebuff:
        {
            for (auto& ability : session->target->abilities)
                if (this->checkAbilitiesSpecialization(ability->specialization))
                {
                    ability->efficiency -= this->abilityEfficiency;
                }

            if (this->movementSpeed + this->getAttributesValue("movement-speed") != 0.f)
            {
                bool useStack = false;
                if (this->movementSpeedStack + this->getAttributesValue("movement-speed-stack") != 0.f)
                    if (this->stackable && this->resetable && this->getStacks(session->target) > 1)
                    {
                        useStack = true;
                        session->movementSpeedValue = this->movementSpeedStack + this->getAttributesValue("movement-speed-stack");
                    }

                if (!useStack)
                    session->movementSpeedValue = this->movementSpeed + this->getAttributesValue("movement-speed");
                session->target->movement->setMovementSpeedBonus(session->target->movement->getMovementSpeedBonus() -
                    session->target->movement->getMovementSpeed() * (session->movementSpeedValue / 100));
            }
                
            if (this->attackSpeed != 0.f)
                session->target->stats->attackSpeedBonus += (this->attackSpeed / 100);

            if (this->attackDamage != 0.f)
                session->target->stats->attackDamageBonus -= (this->attackDamage / 100);

            if (this->armorPhysical + this->getAttributesValue("armor-physical") != 0.f)
                session->armorPhysicalValue = this->armorPhysical + this->getAttributesValue("armor-physical");

            session->target->stats->armorPhysicalBonus -= session->armorPhysicalValue;

            if (this->armorMagical + this->getAttributesValue("armor-magical") != 0.f)
                session->armorMagicalValue = this->armorMagical + this->getAttributesValue("armor-magical");

            session->target->stats->armorMagicalBonus -= session->armorMagicalValue;

            if (this->tenacity != 0.f)
                session->target->stats->tenacityBonus -= this->tenacity;

            session->attributesScale = this->attributesScale + this->getAttributesValue("attributes-scale");

            if (this->stats.attributes.size() > 0)
            {
                Stats::takeAttributes(&this->stats, session->target->stats, false, session->attributesScale);

                for (auto& ability : session->target->abilities)
                    ability->setAttributeUpdate(true);
            }

            break;

        }
    }
    return true;
}

bool Buff::removeBuffs(SkillSelectUnitSession* session)
{
    switch (this->buffType)
    {
        case BuffType::btBuff:
        {
            
            for (auto& ability : session->target->abilities)
            {
                if (session->energyCostReduction > 0.f)
                    if (this->checkAbilitiesData(ability->getName()) && !this->checkAbilitiesAffected(session, ability->getName()))
                        ability->energyCostReduction -= session->energyCostReduction;
                    
                if (this->checkAbilitiesSpecialization(ability->specialization))
                    ability->efficiency -= this->abilityEfficiency;
            } 
                                       
            if (session->movementSpeedValue != 0.f)
                session->target->movement->setMovementSpeedBonus(session->target->movement->getMovementSpeedBonus() -
                                                                    session->target->movement->getMovementSpeed() * (session->movementSpeedValue / 100));
            if (this->attackSpeed != 0.f)
                session->target->stats->attackSpeedBonus += (this->attackSpeed / 100);
            if (this->attackDamage != 0.f)
                session->target->stats->attackDamageBonus -= (this->attackDamage / 100);  
            if (this->tenacity != 0.f)
                session->target->stats->tenacityBonus -= this->tenacity;
            if (session->maxShieldValue > 0.f)
                Stats::addOrSetAttribute(Stats::AttributeType::atShieldMax, session->target->stats, -session->maxShieldValue);
            if (session->criticalChanceBonusValue > 0.f)  
                session->target->stats->criticalChance -= session->criticalChanceBonusValue;

            session->target->stats->armorPhysicalBonus -= session->armorPhysicalValue;
            session->target->stats->armorMagicalBonus -= session->armorMagicalValue;
            session->target->foodEfficiency -= this->foodEfficiency;

            if (this->stats.attributes.size() > 0)
            {
                Stats::takeAttributes(&this->stats, session->target->stats, false, session->attributesScale);
                for (auto& ability : session->target->abilities)
                    ability->setAttributeUpdate(true);
            }
            break;
        }
        case BuffType::btDebuff:
        {

            for (auto& ability : session->target->abilities)
            {
                if (session->energyCostReduction > 0.f)
                    if (this->checkAbilitiesData(ability->getName()) && !this->checkAbilitiesAffected(session, ability->getName()))
                        ability->energyCostIncrease -= session->energyCostReduction;

                if (this->checkAbilitiesSpecialization(ability->specialization))
                    ability->efficiency += this->abilityEfficiency;
            } 

            if (this->targetKillCooldownReductionPercentage > 0.f &&
                !session->target->alive)
                this->cooldownTime += this->cooldownMax * (this->targetKillCooldownReductionPercentage / 100.f);

            if (session->movementSpeedValue != 0.f)
                session->target->movement->setMovementSpeedBonus(session->target->movement->getMovementSpeedBonus() +
                                                                    session->target->movement->getMovementSpeed() * (session->movementSpeedValue / 100));
            if (this->attackSpeed != 0.f)
                session->target->stats->attackSpeedBonus -= (this->attackSpeed / 100);
            if (this->attackDamage != 0.f)
                session->target->stats->attackDamageBonus += (this->attackDamage / 100);
            if (this->tenacity != 0.f)
                session->target->stats->tenacityBonus += this->tenacity;

            session->target->stats->armorPhysicalBonus += session->armorPhysicalValue;
            session->target->stats->armorMagicalBonus += session->armorMagicalValue;
            session->target->foodEfficiency += this->foodEfficiency;

            if (this->stats.attributes.size() > 0)
            {
                Stats::copyAttributes(&this->stats, session->target->stats, false, session->attributesScale);
                for (auto& ability : session->target->abilities)
                    ability->setAttributeUpdate(true);
            }
            break;
        }
    }
    return true;
}

bool Buff::updateSfxStack(SkillSelectUnitSession* session)
{
    if (session->specialEffect || this->stackableSfx || this->specialEffectTexture == "")
        return false;

    for (auto& sessionIndex : session->target->sessions)
        if (sessionIndex->parent->getName() == this->getName() && sessionIndex->specialEffect)
            return false;

    this->generateSfxMain(session);

    return true;
}

bool Buff::generateSfxMain(SkillSelectUnitSession* session)
{
    if (this->specialEffectTexture == "")
        return false;

    SpecialEffect* specialEffect = new SpecialEffect(this->manager);
    specialEffect->load(this->specialEffectTexture, session->target->model->getPosition(PositionRegion::prDefault));
    specialEffect->setTarget(session->target);
    specialEffect->position = this->position;
    specialEffect->model->colorChangeTrigger(this->colorSfx);
    specialEffect->model->sprite->setScale(this->scaleSfx, this->scaleSfx);
    specialEffect->scale = this->scaleSfx;
    specialEffect->mimicTarget = this->polymorph;
    specialEffect->propertyType = SpecialEffectProperty::sepCombat;
    session->specialEffect = specialEffect;
    this->manager->addSpecialEffect(*specialEffect);

    return true;
}

bool Buff::updateBuffs(SkillSelectUnitSession* session)
{
    this->removeBuffs(session);
    this->addBuffs(session);
    return true;
}

bool Buff::removeSession(SkillSelectUnitSession* session)
{
    this->deactivate(session);
    return SkillSelectUnit::removeSession(session);
}

bool Buff::deactivate(SkillSelectUnitSession *session)
{
    if (!session->finished && session->initialized)
    {
        SkillSelectUnit::deactivate(session);

        if (session->target->model->sprite->getColor() != session->target->model->colorOriginal && session->target->model->sprite->getColor() == this->color)
            session->target->model->colorChangeReset();

        if (this->airborne)
            session->target->model->sprite->setOrigin(0.f, 0.f);

        if (this->sleep)
            session->target->breakSleep();

        if (this->blindnessRange > 0.f && this->manager->hud->owner == session->target)
            this->removeFog(session->target);
        else if (this->blindnessRange > 0.f)
            session->target->intelligence->resetRange();
       
        if (this->disable)
            session->target->disabled = false;
        else
        {
            if (this->silence)
                for (auto& abilityIndex : session->target->abilities)
                    if (!abilityIndex->weapon)
                        abilityIndex->blocked = false;

            if (this->disarm)
                for (auto& abilityIndex : session->target->abilities)
                    if (abilityIndex->weapon)
                        abilityIndex->blocked = false;
        }

        if (this->snare)
            session->target->snared = false;

        if (this->ghost)
            session->target->ethereal = false;

        if (this->groundImmunity)
            session->target->terrainImmune = false;

        if (this->ethereal)
            session->target->etherealTimer = -1.f;

        if (this->animationSpeed != 1.f)
            session->target->model->speedValue = 1.f;

        if (this->enchant != EnchantType::etNone)
        {
            session->target->enchanted = false;
            
            session->target->movePoint(session->target->model->getPosition(PositionRegion::prCenter));
            session->target->movement->setMoving(false);
            session->target->movement->clearPathNode();

            this->removeFog(session->target);
        }

        this->removeBuffs(session);

        if (this->motionTrail)
            session->target->resetMotionTrail();

        session->target->sessions.remove(session);

        session->finished = true;
    }

    return true;
}

bool Buff::update(float timer)
{
    SkillSelectUnit::update(timer);
    for (auto &session : this->sessions)
        if (session->active)
        {
            if (session->delay < this->delay)
                continue;

            this->updateAbilitiesAffected(session);

            if (this->useOwnerPosition)
                session->position = this->unit->model->getPosition(PositionRegion::prCenter);

            float knockbackSpeedRuntime = this->knockbackSpeed + this->getAttributesValue("knockback-speed");
            if (this->leash)
                if (this->leashRange < MathLib::getDistance(session->position, session->target->model->getPosition(PositionRegion::prCenter)))
                    knockbackSpeedRuntime = this->leashSpeed;
                else
                    knockbackSpeedRuntime = 0.f;


            if (knockbackSpeedRuntime != 0.f)
            {
                if (this->knockbackMissile)
                {
                    if (session->missile != nullptr)
                        session->target->movement->moveLinearMirror(session->target->model->sprite,
                                                                    session->missile->model->getPosition(PositionRegion::prDefault),
                                                                    knockbackSpeedRuntime,
                                                                    session->missile->movement->getAngle());
                }
                else
                    session->target->knockback(knockbackSpeedRuntime, sf::Vector2f(session->position.x - session->target->model->sprite->getGlobalBounds().width / 2.f,
                                                                                   session->position.y - session->target->model->sprite->getGlobalBounds().height / 2.f));
            }

            if (!session->initialized)
                this->initiate(session);

            if (this->specialEffectTextureLoop != "")
            {
                session->specialEffectLoopCycle += timer;
                if (session->specialEffectLoopCycle >= this->specialEffectTextureLoopCycle)
                {
                    session->specialEffectLoopCycle = 0.f;
                    sf::Vector2f sfxPosition = session->target->model->getPosition(PositionRegion::prCenter);
                    if (this->specialEffectTextureLoopRandom)
                        sfxPosition = MathLib::getPointRandom(sfxPosition, 
                                                             (session->target->model->sprite->getGlobalBounds().width + session->target->model->sprite->getGlobalBounds().height) * 0.25f,
                                                              0.f);
                    sfxlib::add(this->manager,
                                this->specialEffectTextureLoop,
                                "",
                                sfxPosition,
                                "",
                                0.f,
                                1.f,
                                0.f,
                                true,
                                false,
                                nullptr,
                                true,
                                true,
                                true);
                }
            }

            if (this->bleedingCycle > 0.f)
            {
                session->bleedingLoopCycle += timer;
                if (session->bleedingLoopCycle >= this->bleedingCycle)
                {
                    session->bleedingLoopCycle = 0.f;
                    sf::Vector2f sfxPosition = session->target->model->getPosition(PositionRegion::prCenter);
                    sfxPosition = MathLib::getPointRandom(sfxPosition,
                                                          (session->target->model->sprite->getGlobalBounds().width + session->target->model->sprite->getGlobalBounds().height) * 0.25f,
                                                          0.f);
                    sfxlib::add(this->manager,
                                session->target->model->data.textureBlood != "" ? session->target->model->data.textureBlood : constant::getField(this->unit->manager->constantList, "BLOOD-DEFAULT"),
                                "",
                                sfxPosition,
                                "",
                                0.f,
                                1.f,
                                0.f,
                                true,
                                false,
                                nullptr,
                                true,
                                true,
                                true);
                }
            }

            if (this->motionTrail)
                session->target->setMotionTrail();

            if (session->target->model->sprite->getColor() == session->target->model->colorOriginal && this->color != session->target->model->colorOriginal)
                session->target->model->colorChangeTrigger(this->color);

            if (this->airborne)
            {
                if (session->duration < this->durationTime / 2.f)
                    session->target->model->sprite->setOrigin(0.f, session->target->model->sprite->getOrigin().y - 6.f);
                else
                    session->target->model->sprite->setOrigin(0.f, session->target->model->sprite->getOrigin().y + 6.f);
            }

            if (this->blindnessRange > 0.f)
                if (!this->generateFog(this->blindnessRange, sf::Color::Black, session->target))
                    if (this->blindnessRange > 0.f && session->target->intelligence)
                        session->target->intelligence->changeRange(this->blindnessRange);            

            if (this->disable)
                session->target->disabled = true;
            else
            {
                if (this->silence)
                    for (auto& abilityIndex : session->target->abilities)
                        if (!abilityIndex->weapon)
                            abilityIndex->blocked = true;

                if (this->disarm)
                    for (auto& abilityIndex : session->target->abilities)
                        if (abilityIndex->weapon)
                            abilityIndex->blocked = true;
            }
            
            if (this->snare)
            {
                session->target->movement->setMoving(false);
                session->target->snared = true;
            }    

            if (this->ghost)
                session->target->ethereal = true;

            if (this->groundImmunity)
                session->target->terrainImmune = true;

            if (this->animationSpeed != 1.f)
                session->target->model->speedValue = this->animationSpeed;

            switch (this->enchant)
            {
                case (EnchantType::etFear):
                {
                    this->generateFog(0.f, sf::Color(100, 0, 200, 200), session->target);
                    session->target->enchanted = true;
                    float kiteAngle = session->target->movement->calculateAngle(this->unit->model->getPosition(PositionRegion::prDefault), 
                                                                                session->target->model->getPosition(PositionRegion::prDefault));
                    session->target->movePoint(MathLib::getPoint(session->target->model->getPosition(PositionRegion::prDefault), kiteAngle, 255.f));
                    break;
                }

                case (EnchantType::etCharm):
                {
                    this->generateFog(0.f, sf::Color(255, 0, 255, 150), session->target);
                    session->target->enchanted = true;
                    session->target->movePoint(this->unit->model->getPosition(PositionRegion::prCenter));
                    break;
                }

                case (EnchantType::etConfusion):
                {
                    this->generateFog(0.f, sf::Color(255, 255, 0, 150), session->target);
                    
                    session->target->enchanted = true;

                    session->enchantInterval += timer;
                    if (session->enchantInterval >= this->enchantInterval)
                    {
                        session->enchantInterval = 0.f;
                        session->target->movePoint(MathLib::getPoint(session->target->model->getPosition(PositionRegion::prDefault), MathLib::getAngleRandom(), 256.f));
                    }
                        
                    break;
                }
            }

            if (session->durationInterval == 0.f)
            {
                session->durationInterval += timer;

                float energyRestoreValue = this->energyRestore + this->getAttributesValue("energy-restore");

                if (this->percentageEnergyRestore)
                    energyRestoreValue += Stats::getAttribute(Stats::AttributeType::atEnergyMax,
                                                              session->target->stats) *
                                          (this->energyRestore / 100.f);

                float foodValue = this->food * session->target->foodEfficiency;

                switch (this->buffType)
                {
                    case BuffType::btBuff:
                    {
                        if (this->adrenalineRestore > 0 && session->target->inventory)
                            for (auto& itemIndex : session->target->inventory->items)
                            {
                                if (itemIndex == session->target->inventory->items.front() && itemIndex->adrenalineCost > 0 && (itemIndex->getName() == this->adrenalineRestoreWeapon || this->adrenalineRestoreWeapon == ""))
                                {
                                    itemIndex->addAdrenalineValue(itemIndex->ability && itemIndex->ability->cooldownTime >= itemIndex->ability->cooldownMax ? this->adrenalineRestore * (session->target->stats->adrenalineReceived + 1.f) : 0.f);
                                    if (session->target == this->manager->hud->owner)
                                        this->manager->hud->adrenalineBarUpdate(itemIndex->adrenalineValue, itemIndex->adrenalineCost);
                                    
                                }
                                break;
                            }

                        if (energyRestoreValue > 0.f)
                            session->target->stats->energy += energyRestoreValue;

                        session->target->saturation = this->saturation && foodValue > 0.f ? 1.f : session->target->saturation;
                        Stats::addOrSetAttribute(Stats::AttributeType::atFood, session->target->stats, foodValue);

                        if (this->damage > 0.f)
                            Damage::heal(this->manager,
                                        this->damage + this->getAttributesValue("damage"),
                                        session->target->model->getPosition(PositionRegion::prTop),
                                        session->target->getId(),
                                        session->target);

                        session->energyCostReduction = int(this->energyCostReduction + this->getAttributesValue("energy-cost-reduction"));
                        if (session->energyCostReduction > 0.f)
                            for (auto& ability : session->target->abilities)
                                if ((this->checkAbilitiesData(ability->getName()) && this->checkAbilitiesAffected(session, ability->getName())) || this->checkAbilitiesSpecialization(ability->specialization))
                                    ability->energyCostReduction += session->energyCostReduction;
                        break;
                    }
                    case BuffType::btDebuff:
                    {
                        Damage::DamageType damageType =  static_cast<Damage::DamageType>(this->damageType);

                        Stats::addOrSetAttribute(Stats::AttributeType::atFood, session->target->stats, -foodValue);
                        
                        float damageValue = this->damage + this->getAttributesValue("damage");
                        damageValue = this->percentageDamage ? this->damagePercentageValue(session->target, Stats::getAttribute(Stats::AttributeType::atHealthMax, session->target->stats) * (damageValue / 100.f)) : damageValue; 
                        
                        if (damageValue >= Stats::getAttribute(Stats::AttributeType::atHealth, session->target->stats) && ((!this->manager->globalSettings.npcDamageOvertimeLethal && this->unit->player->type != playerType::ptHuman) || !this->lethalDamage))
                        {
                            session->target->stats->health = 1.f;
                            session->duration = 0.f;
                        } else if (damageValue > 0.f)
                            Damage::dealDamage(this->manager,
                                               *session->target,
                                               *this->unit,
                                               damageType,
                                               this->lifesteal,
                                               damageValue,
                                               this->efficiency,
                                               session->target->model->getPosition(PositionRegion::prTop),
                                               this->unit->model->getPosition(PositionRegion::prTop),
                                               session->target->getId(),
                                               this->criticalChance,
                                               false,
                                               this->getName(), 
                                               true,
                                               this->damageShieldsOnly,
                                               this->weaponDamage);

                        if (energyRestoreValue > 0.f)
                            session->target->stats->energy += energyRestoreValue;

                        session->energyCostReduction = this->energyCostReduction + this->getAttributesValue("energy-cost-reduction");
                        if (session->energyCostReduction > 0.f)
                            for (auto& ability : session->target->abilities)
                                if ((this->checkAbilitiesData(ability->getName()) && this->checkAbilitiesAffected(session, ability->getName())) || this->checkAbilitiesSpecialization(ability->specialization))
                                    ability->energyCostIncrease += session->energyCostReduction;

                        break;
                    }
                }

            }

            if (this->shieldValue + this->getAttributesValue("shield-value") > 0.f && Stats::getAttribute(Stats::AttributeType::atShield, session->target->stats) <= 0.f)
                session->duration = 0.f;

            if (this->effectRange > 0.f && this->effectRange < MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), 
                                                                                    session->target->model->getPosition(PositionRegion::prCenter)))
                session->duration = 0.f;

            if (this->sleep && !session->target->sleeping)
                session->duration = 0.f;

            if (!this->checkBuffsBlacklist(session->target) || !this->checkBuffsBlocklist(session->target) || !this->checkBuffsWhitelist(session->target))
                session->duration = 0.f;

            this->updateSfxStack(session);
        }
        else
            this->deactivate(session);

    return true;
}

float Buff::damagePercentageValue(Unit* unit, float value)
{
    if (unit->elite && this->manager->elitePercentageDamageReduction > 0.f)
        value *= 1.f - this->manager->elitePercentageDamageReduction;
    else if (this->manager->tenacityPercentageDamageReduction > 0.f)
        value *= 1.f - (Stats::getAttribute(Stats::AttributeType::atTenacity, unit->stats) / 100.f * this->manager->tenacityPercentageDamageReduction);

    return value;
}

bool Buff::initiate(SkillSelectUnitSession* session)
{
    if (session->initialized || session->delay < this->delay)
        return false;

    SkillSelectUnit::initiate(session);

    float efficiencyValue = 1.f;

    if (this->efficiencyRange > 0.f)
    {
        float currentDistance = MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                     session->target->model->getPosition(PositionRegion::prCenter));
        efficiencyValue = (currentDistance / this->efficiencyRange);

        efficiencyValue = this->efficiencyMinValue > efficiencyValue ? this->efficiencyMinValue : efficiencyValue;
    }

    if ((this->effectRange > 0.f &&
        this->effectRange < MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                 session->target->model->getPosition(PositionRegion::prCenter))) ||
        !this->checkBuffsWhitelist(session->target)) 
    {
        session->initialized = true;
        session->finished = false;
        session->duration = 0.f;
        return true;
    }

    session->duration =  session->duration * efficiencyValue;

    if (this->comboTrigger != "")
        for (auto& abilityIndex : this->unit->abilities)
            if (abilityIndex->keyword == this->comboTrigger)
                if (dynamic_cast<SkillMultiSkill*>(abilityIndex))
                   dynamic_cast<SkillMultiSkill*>(abilityIndex)->addStage(1);

    this->generateSfx(session);

    float tenacityValue = 1.f;

    if (!this->ignoreTenacity)
        tenacityValue = 1.f - (Stats::getAttribute(Stats::AttributeType::atTenacity, session->target->stats) / 100.f);

    if (session->target->model->sprite->getColor() == session->target->model->colorOriginal && this->color != session->target->model->colorOriginal)
        session->target->model->colorChangeTrigger(this->color);

    if (this->taunt && !session->target->intelligence->taunted)
    {
        session->target->intelligence->taunted = this->forceTaunt ? false : session->target->intelligence->taunted;
        session->target->intelligence->lockTarget(*this->unit);
        session->target->intelligence->taunted = true;
    }

    if (this->cooldownReduction != 0.f)
        if (this->cooldownReduction == -1.f)
        {
            for (auto& ability : session->target->abilities)
                if (ability != this)
                    ability->cooldownTime = this->cooldownMax;
        }     
        else if (this->cooldownReduction > 0.f)
            for (auto& ability : session->target->abilities)
                ability->cooldownTime += this->cooldownReduction;

    int currentStacks = this->getStacks(session->target);
        
    float damageValue = 0.f;
    float damageInstantValue = this->damageInstant + this->getAttributesValue("damage-instant") + ((this->damageInstantStack + this->getAttributesValue("damage-instant-stack")) * currentStacks);
    if (this->percentageDamageInstant)
        damageValue += this->damagePercentageValue(session->target, Stats::getAttribute(Stats::AttributeType::atHealthMax, session->target->stats) * (damageInstantValue / 100.f));
    else
        damageValue += damageInstantValue;

    if (this->damageInstantPercentageCurrentHealth > 0.f)
        damageValue += this->damagePercentageValue(session->target, Stats::getAttribute(Stats::AttributeType::atHealth, session->target->stats) * (this->damageInstantPercentageCurrentHealth / 100.f));

    if (this->damageInstantPercentageMissingHealth + this->getAttributesValue("damage-instant-percentage-missing-health") > 0.f)
        damageValue += this->damagePercentageValue(session->target, Stats::getAttribute(Stats::AttributeType::atMissingHealth,session->target->stats) *
        ((this->damageInstantPercentageMissingHealth + this->getAttributesValue("damage-instant-percentage-missing-health")) / 100.f));

    damageValue = damageValue * efficiencyValue;
    float energyRestoreValue = (this->energyRestoreInstant + this->getAttributesValue("energy-restore-instant")) * efficiencyValue;

    if (this->percentageEnergyRestore)
        energyRestoreValue += Stats::getAttribute(Stats::AttributeType::atEnergyMax,
            session->target->stats) *
        ((this->energyRestoreInstant + this->getAttributesValue("energy-restore-instant")) / 100.f);

    if (this->invisible > 0.f)
        session->target->setInvisibility(true, this->invisible + this->getAttributesValue("invisible"), this->invisibleInvulnerability);

    float stunValue = ((this->stun + this->getAttributesValue("stun")) * tenacityValue) * efficiencyValue;
    if (stunValue > 0.f)
        if (stunValue > session->target->pause)
        {
            session->target->stunned = true;
            session->target->pause = stunValue;
        }

    float foodValue = this->foodInstant * session->target->foodEfficiency;

    if (this->adrenalineRestoreInstant > 0 && session->target->inventory)
        for (auto& itemIndex : session->target->inventory->items)
        {
            if (itemIndex == session->target->inventory->items.front() && itemIndex->adrenalineCost > 0 && (itemIndex->getName() == this->adrenalineRestoreWeapon || this->adrenalineRestoreWeapon == ""))
            {
                itemIndex->addAdrenalineValue(itemIndex->ability && itemIndex->ability->cooldownTime >= itemIndex->ability->cooldownMax ? this->adrenalineRestoreInstant * (session->target->stats->adrenalineReceived + 1.f) : 0.f);
                if (session->target == this->manager->hud->owner)
                    this->manager->hud->adrenalineBarUpdate(itemIndex->adrenalineValue, itemIndex->adrenalineCost);
            }
            break;
        }
           

    switch (this->buffType)
    {
        case BuffType::btBuff:
        {
            if (damageValue != 0.f)
                Damage::heal(this->manager,
                    damageValue,
                    session->target->model->getPosition(PositionRegion::prTop),
                    session->target->getId(),
                    session->target);

            if (energyRestoreValue != 0.f)
                session->target->stats->energy += energyRestoreValue;

            session->target->saturation = this->saturation && foodValue > 0.f ? 1.f : session->target->saturation;
            Stats::addOrSetAttribute(Stats::AttributeType::atFood, session->target->stats, foodValue);
            session->target->foodEfficiency += this->foodEfficiency;

            if (this->goldGain > 0)
            {
                playerLib::addGold(this->manager, this->unit->owner, this->goldGain);
                sfxlib::addPowerUp(manager, "special/gold-coin", "hud/sell", this->unit->model->getPosition(PositionRegion::prTop), "", 0, 1.f, 1.f, false, true,
                                  "+" + boost::lexical_cast<std::string>(this->goldGain), FloatingTextType::fttGold, this->unit->owner, this->goldGain);
            }

            break;
        }
        case BuffType::btDebuff:
        {
            Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

            if (damageValue != 0.f)
                Damage::dealDamage(this->manager,
                    *session->target,
                    *this->unit,
                    damageType,
                    this->lifesteal,
                    damageValue,
                    this->efficiency,
                    session->target->model->getPosition(PositionRegion::prTop),
                    this->unit->model->getPosition(PositionRegion::prTop),
                    session->target->getId(),
                    this->criticalChance,
                    false,
                    "",
                    this->sessionDamage,
                    this->damageShieldsOnly,
                    this->weaponDamage);

            if (energyRestoreValue != 0.f)
                session->target->stats->energy -= energyRestoreValue;

            if ((this->executeHealthBelow > 0.f && !session->target->elite && (Stats::getAttribute(Stats::AttributeType::atHealth, session->target->stats) / Stats::getAttribute(Stats::AttributeType::atHealthMax, session->target->stats)) <= this->executeHealthBelow) ||
                (this->executeHealthBelowElite > 0.f && session->target->elite && (Stats::getAttribute(Stats::AttributeType::atHealth, session->target->stats) / Stats::getAttribute(Stats::AttributeType::atHealthMax, session->target->stats)) <= this->executeHealthBelowElite))
                Damage::dealDamage(this->manager,
                                   *session->target,
                                   *this->unit,
                                   Damage::DamageType::dtPure,
                                   this->lifesteal,
                                   (Stats::getAttribute(Stats::AttributeType::atHealth, session->target->stats) + Stats::getAttribute(Stats::AttributeType::atShield, session->target->stats)) * 1.1f,
                                   this->efficiency,
                                   session->target->model->getPosition(PositionRegion::prTop),
                                   this->unit->model->getPosition(PositionRegion::prTop),
                                   session->target->getId(),
                                   this->criticalChance,
                                   false,
                                   "",
                                   this->sessionDamage);                

            Stats::addOrSetAttribute(Stats::AttributeType::atFood, session->target->stats, -foodValue);
            session->target->foodEfficiency -= this->foodEfficiency;

            break;

        }
    }

    this->addBuffs(session);

    if (this->removeInvisibility)
    {
        session->target->invisibilityInvulnerability = 0.f;
        session->target->setInvisibility(false);
    }
        
    if (this->immunity != "")
        for (auto& sessionIndex : session->target->sessions)
            if (sessionIndex != session && sessionIndex->keyword == this->immunity)
                sessionIndex->active = false;                

    if (this->sleep)
        session->target->triggerSleep();

    if (this->banish)
    {
        session->target->hiddenTimer = session->duration;
        session->target->movement->setMoving(false);
        session->target->movement->clearPathNode();
    }  

    if (this->invulnerable)
        session->target->invulnerabilityTimer = session->duration;

    if (this->ethereal)
        session->target->etherealTimer = session->duration;

    session->initialized = true;
    session->finished = false;

    if (this->specialEffectTextureCast != "" &&
        this->specialEffectTextureCastDuration > 0.f)
        this->specialEffect(this->specialEffectTextureCast,
            "",
            session->target->model->getPosition(PositionRegion::prCenter),
            this->specialEffectTextureCastDuration,
            this->specialEffectTextureCastScale);

    if (this->resetWhenStacksFull && currentStacks >= this->stackLimit)
        session->active = false;

    return true;
}

SkillSelectUnitSession* Buff::addSession(Unit *target, bool defaultTargetRules, Missile *missile, sf::Vector2f position)
{
    this->updateAttributes();

    if (this->abilityParent != nullptr)
        this->unit = this->abilityParent->unit;

    if (!this->unit)
        return nullptr;

    if (target->isSegment && !this->segmentOnly)
        return nullptr;

    if (!MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), target->model->getPosition(PositionRegion::prCenter)),
        this->distanceMinimum, this->distance) && this->distance > 0.f)
        return nullptr;

    if (target != nullptr)
        if ((this->targetAlly && !this->targetEnemy && target->owner != this->unit->owner) ||
            (this->targetEnemy && !this->targetAlly && target->owner == this->unit->owner) ||
            (this->eliteOnly && !target->elite) ||
            (this->summonedOnly && !target->summoned) ||
            (this->segmentOnly && !target->isSegment) ||
            (this->surpriseAttack && !target->intelligence->isSurpriseAttack(this->unit)) ||
            (!this->workAgainstSummonedUnit && target->summoned))
            target = nullptr;

    if (this->targetSelf && !this->targetAlly && !this->targetEnemy && target != this->unit)
        target = nullptr;

    if (defaultTargetRules)
    {
        if (this->targetSelf && !this->targetAlly && !this->targetEnemy && target != this->unit)
            target = this->unit;

        if (this->targetAlly && !this->targetSelf && target == this->unit)
            target = nullptr;
    }

    if (target && target->segments.size() > 0 && (this->knockbackSpeed < 0.f || this->airborne))
        target = nullptr;

    if (target == nullptr || !this->unit->alive)
        return nullptr;
    else if (!target->alive)
        return nullptr;

    if (!this->checkBuffsBlacklist(target) || !this->checkBuffsBlocklist(target) || !this->checkBuffsWhitelist(target))
        return nullptr;

    if (this->kill)
    {
        target->stats->health = 0.f;
        return nullptr;
    }

    if (!this->checkStackLimit(target))
    {
        float currentDuration = this->durationTime;
        SkillSelectUnitSession* currentSession = nullptr;
        for (auto &session : this->sessions)
            if (session->target == target && session->duration <= currentDuration)
            {
                currentSession = session;
                currentDuration = session->duration;
            }

        if (currentSession != nullptr)
            currentSession->duration = this->durationTime;

        currentSession = nullptr;
        return nullptr;
    }

    float tenacityValue = 1.f - (Stats::getAttribute(Stats::AttributeType::atTenacity, target->stats) / 100.f);

    switch (this->buffType)
    {
        case BuffType::btBuff:
        {
            if (tenacityValue < 1.f)
                tenacityValue = 1.f;
            break;
        }
    }

    if (this->ignoreTenacity)
        tenacityValue = 1.f;

    float durationValue = (this->durationTime + this->getAttributesValue("duration")) * tenacityValue;
    if (durationValue <= 0.f || tenacityValue <= 0.f)
        return nullptr;
    
    if (durationValue < 0.03f)
        durationValue = 0.03f;

    if (this->resetable)
        for (auto &session : target->sessions)
            if (session->parent->getName() == this->getName() && session->duration < durationValue)
            {
                if (this->updateBuff)
                    this->updateBuffs(session);
                session->duration = durationValue;
                session->reseted = true;
            }           

    if (!this->stackable)
        for (auto &session : target->sessions)
            if (session->parent->getName() == this->getName())
                return session;

    for (auto& session : target->sessions)
        if (typeid(*session->parent) == typeid(Buff))
        {
            if (this->removeOnDebuff && (dynamic_cast<Buff*>(session->parent)->buffType == BuffType::btDebuff))
                return nullptr;

            if (dynamic_cast<Buff*>(session->parent)->buffType == BuffType::btDebuff)
            {
                if (this->removeDebuff || (dynamic_cast<Buff*>(session->parent)->removeOnDebuff && this->buffType == BuffType::btDebuff))
                    session->duration = 0.10f;
            }
            else if (dynamic_cast<Buff*>(session->parent)->buffType == BuffType::btBuff)
                if (dynamic_cast<Buff*>(session->parent)->removeOnDebuff && this->buffType == BuffType::btDebuff)
                    session->duration = 0.10f;
        }  

    if (this->targetsLimit > 0 && this->sessions.size() >= this->targetsLimit && this->sessions.front()->target != target)
    {
        if (this->stackLimit == 1)
        {
            SkillSelectUnitSession* session = this->sessions.front();

            this->sessions.remove(session);

            session->target->sessions.remove(session);
            this->removeSession(session);
        }
        else
        {
            Unit* targetOld = this->sessions.front()->target;

            std::vector<SkillSelectUnitSession*> sessionsOld = {};
            for (auto& sessionIndex : this->sessions)
                if (sessionIndex->target == targetOld)
                    sessionsOld.emplace_back(sessionIndex);

            for (auto& sessionIndex : sessionsOld)
            {
                this->sessions.remove(sessionIndex);

                sessionIndex->target->sessions.remove(sessionIndex);
                this->removeSession(sessionIndex);
            }

            sessionsOld.clear();  
            targetOld = nullptr;
        }
    }

    SkillSelectUnitSession *session = new SkillSelectUnitSession(this);
    session->target = target;
    session->duration = durationValue;
    session->durationMax = durationValue;
    session->active = true;
    session->initialized = false;
    if (this->leash)
    {
        if (missile)
            session->position = missile->model->getPosition(PositionRegion::prCenter);
        else if (this->useCustomPosition && position.x > -1 && position.y > -1)
            session->position = position;            
        else if (this->useCustomPosition) 
            session->position = target->model->getPosition(PositionRegion::prCenter);
        else
            session->position = this->unit->model->getPosition(PositionRegion::prCenter);
    }
    else if (this->useCustomPosition && position.x > -1 && position.y > -1)
        session->position = position;
    else if (this->useCustomPosition)
        session->position = target->model->getPosition(PositionRegion::prCenter);
    else
        session->position = this->unit->model->getPosition(PositionRegion::prCenter);
    session->target->sessions.emplace_back(session);
    this->sessions.emplace_back(session);

    if (this->knockbackMissile)
    {
        session->position = position;
        if (missile != nullptr)
            session->missile = missile;
    }

    session->keyword = this->keywordSession;

    this->generateSfxDelay(session);
    this->initiate(session);

    return session;
}

bool Buff::generateSfxDelay(SkillSelectUnitSession* session)
{
    if (this->delay <= 0.f && this->specialEffectTextureDelay == "")
        return false;

    this->manager->playSound(this->soundNameDelay);

    sfxlib::add(this->manager,
                this->specialEffectTextureDelay,
                "",
                session->target->model->getPosition(PositionRegion::prCenter),
                "",
                0.f,
                1.f,
                this->delay,
                false,
                false,
                session->target,
                true,
                true,
                true, 
                this->positionDelay);

    return true;
}

bool Buff::generateSfx(SkillSelectUnitSession* session)
{
    this->manager->playSound(this->soundName);
    if (this->soundNames.size() > 0)
        this->manager->playSound(this->soundNames[MathLib::getRandomNumberList(this->soundNames.size())]);

    bool useSfx = true;
    if (this->stackable && !this->stackableSfx)
        for (auto& session : session->target->sessions)
            if (session->parent->getName() == this->getName() && session->specialEffect)
            {
                useSfx = false;
                break;
            }

    sfxlib::add(this->manager,
                this->specialEffectPointTexture,
                "",
                session->position,
                "",
                0.f,
                1.f,
                session->duration,
                false,
                false,
                nullptr,
                true,
                true,
                true);

    if (useSfx)
        this->generateSfxMain(session);
    else
        session->specialEffect = nullptr;

    if (this->specialEffectTextureCaster != "")
    {
        SpecialEffect* specialEffect = new SpecialEffect(this->manager);
        specialEffect->load(this->specialEffectTextureCaster, this->unit->model->getPosition(PositionRegion::prDefault));
        specialEffect->setTarget(this->unit);
        specialEffect->position = this->position;
        specialEffect->model->colorChangeTrigger(this->colorSfx);
        specialEffect->model->sprite->setScale(this->scaleSfx, this->scaleSfx);
        specialEffect->scale = this->scaleSfx;
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        session->specialEffectCaster = specialEffect;
        this->manager->addSpecialEffect(*specialEffect);
    }

    if (this->specialEffectTextureLightning != "")
    {
        SpecialEffect* specialEffect = new SpecialEffect(this->manager, false, false);
        specialEffect->load(this->specialEffectTextureLightning, session->target->model->getPosition(PositionRegion::prDefault));
        specialEffect->setTarget(session->target);
        specialEffect->model->texture->setRepeated(this->textureBeamRepeat);
        specialEffect->model->sprite->setTexture(*specialEffect->model->texture);
        specialEffect->position = this->position;
        specialEffect->model->colorChangeTrigger(this->colorSfx);
        specialEffect->model->sprite->setScale(this->scaleBeamSfx, this->scaleBeamSfx);
        specialEffect->scale = this->scaleBeamSfx;
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->textureRepeat = this->textureBeamRepeat;

        specialEffect->isBeam = true;

        if (this->leash && !this->useOwnerPosition)
            specialEffect->positionBegin = session->position;    
        else
            specialEffect->unitBegin = this->unit;
        specialEffect->unitEnd = session->target;

        session->specialEffectLightning = specialEffect;
        this->manager->addSpecialEffect(*specialEffect);
    }

    if (this->motionTrail)
    {
        session->motionTrail = session->target->motionTrail;
        session->target->setMotionTrail();
        session->target->model->motionTrailInitialTimer = 0.f;
    }

    return true;
}

bool Buff::checkAbilitiesData(std::string name)
{
    if (this->abilitiesData.size() <= 0)
        return true;

    for (auto& abilityName : this->abilitiesData)
        if (abilityName == name)
            return true;

    return false;
}

bool Buff::checkAbilitiesSpecialization(std::string name)
{
    if (this->specializations.size() <= 0)
        return false;

    for (auto& specializationName : this->specializations)
        if (specializationName == name)
            return true;

    return false;
}

bool Buff::updateAbilitiesAffected(SkillSelectUnitSession* session)
{
    if (!session->updateAffectedList)
        return false;

    session->updateAffectedList = false;

    std::list<std::string> abilityList;
    abilityList.clear();

    for (auto& abilityName : session->abilitiesAffectedList)
    {
        bool abilityExist = false;
        for (auto& currentAbilityName : session->target->abilities)
            if (abilityName == currentAbilityName->getName())
            {
                abilityExist = true;
                break;
            }

        if (!abilityExist)
            abilityList.emplace_back(abilityName);
            
    }

    for (auto &abilityName : abilityList)
        session->abilitiesAffectedList.remove(abilityName);

    abilityList.clear();

    return true;
}

bool Buff::checkAbilitiesAffected(SkillSelectUnitSession* session, std::string name)
{
    for (auto& abilityName : session->abilitiesAffectedList)
        if (abilityName == name)
            return false;

    session->abilitiesAffectedList.emplace_back(name);

    return true;
}

bool Buff::checkBuffsBlacklist(Unit *unit)
{
    if (this->buffsBlacklist.size() <= 0 || !unit)
        return true;

    if (unit->sessions.size() <= 0)
        return true;

    for (auto& buffName : this->buffsBlacklist)
        for (auto& session : unit->sessions)
            if (session->parent->getName() == buffName)
                return false;

    return true;
}


bool Buff::checkBuffsWhitelist(Unit* unit)
{
    if (this->buffsWhitelist.size() <= 0 || !unit)
        return true;

    if (unit->sessions.size() <= 0)
        return true;

    for (auto& buffName : this->buffsWhitelist)
        for (auto& session : unit->sessions)
            if (session->parent->getName() == buffName)
                return true;

    return false;
}

bool Buff::checkBuffsBlocklist(Unit* unit)
{
    if (!unit)
        return true;

    if (unit->sessions.size() <= 0)
        return true;

    for (auto& session : unit->sessions)
        for (auto& buffName : session->parent->buffsBlock)
            if (this->getName() == buffName)
                return false;

    return true;
}