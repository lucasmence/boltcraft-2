#include "skillSpellSteal.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/MathLib.hpp"
#include "../../library/missileLib.hpp"
#include "../skillpack.hpp"

SkillSpellSteal::SkillSpellSteal()
{
    this->ability = nullptr;
    this->duration = 0.f;
    this->range = 0.f;
    this->durationMax = 60.f;
    this->originalScale = 1.f;
    this->delay = 0.f;
    this->minimumEnergy = 0.f;
    this->eliteScaleReduction = 0.f;
    this->limitCast = 0;
    this->castTimes = 0;
    this->soundName = "";
    this->iconActive = "";
    this->iconDefault = "";
    this->targetName = "";
    this->targetProjectile = false;
    this->stealWeaponAbility = false;
    this->copyTooltip = false;
}

SkillSpellSteal::~SkillSpellSteal()
{
    this->manager->log->append("Destroying skillSpellSteal...");

    if (this->ability)
        delete this->ability;
}

std::string SkillSpellSteal::getField(std::string fieldName)
{
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 0);
    if (fieldName == "original-scale")
        return TextLib::floatToString(this->originalScale + this->getAttributesValue("original-scale"), 2);
    if (fieldName == "elite-scale-reduction")
        return TextLib::floatToString(this->eliteScaleReduction + this->getAttributesValue("elite-scale-reduction"), 2);
    if (fieldName == "target-name")
        return this->targetName != "" ? this->manager->language->getField("UNITS", this->targetName) : this->manager->language->getField("HUD", "NONE");

    return AbilityActive::getField(fieldName);
}


bool SkillSpellSteal::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->durationMax = jsonFile.value("duration", 60.f);
    this->range = jsonFile.value("range", 0.f);
    this->originalScale = jsonFile.value("original-scale", 1.f);
    this->eliteScaleReduction = jsonFile.value("elite-original-reduction", 0.f);
    this->limitCast = jsonFile.value("limit-cast", 0);
    this->delay = jsonFile.value("delay", 0.f);
    this->minimumEnergy = jsonFile.value("minimum-energy", 0.f);
    this->soundName = jsonFile.value("sound-name", "");
    this->iconActive = jsonFile.value("icon-active", "");
    this->targetProjectile = jsonFile.value("target-projectile", false);
    this->stealWeaponAbility = jsonFile.value("steal-weapon-ability", false);
    this->copyTooltip = jsonFile.value("copy-tooltip", false);

    this->missileData = missiles::load(jsonFile);
    this->missileData.casterPositionSpawn = false;
    this->missileData.range = 1.f;
    this->missileData.returnToCaster = true;
    this->missileData.singleTarget = false;
    this->missileData.wave = true;
    this->missileData.center = true;

    return true;
}

bool SkillSpellSteal::update(float timer)
{
    AbilityActive::update(timer);

    if (this->ability)
        this->ability->update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        if (!this->ability)
        {
            Unit* unit = this->getUnit(this->positionEnd);

            if (unit)
            {
                if (!this->addAbility(unit))
                    this->cancelCast();
            }
            else
                this->cancelCast();
        }
        else
        {
            this->castTimes++;
            ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
        }
    }

    if (this->duration < this->durationMax + this->getAttributesValue("duration") && this->ability)
        this->duration += timer;
    else if (this->duration >= this->durationMax + this->getAttributesValue("duration") && this->ability)
        this->removeAbility();

    if (this->castTimes >= this->limitCast && this->limitCast > 0 && this->ability)
        this->duration = this->durationMax + this->getAttributesValue("duration");

    return true;
}

bool SkillSpellSteal::cancelCast()
{
    this->active = false;
    this->cooldownTime = this->cooldownMax - this->delay;
    this->unit->stats->energy += this->energyCost;

    Damage::addFloatingText(this->manager,
                            constant::getField(this->manager->constantList, "SPELL-STEAL-FAILED", "HUD"),
                            this->unit->model->getPosition(PositionRegion::prCenter),
                            FloatingTextType::fttDialog,
                            this->unit->owner);     

    return true;
}

Unit* SkillSpellSteal::getUnit(sf::Vector2f position)
{
    for (auto& unit : this->manager->units)
        if (unit->alive &&
            unit != this->unit &&
            unit->model->sprite->getGlobalBounds().contains(this->positionEnd.x, this->positionEnd.y) &&
            MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                             unit->model->getPosition(PositionRegion::prCenter)),
                             0.f, this->range))
            return unit;

    return nullptr;
}

bool SkillSpellSteal::updateMissileAttributeList(missiles::MissileData& missileData, float originalScaleValue, Unit* unit)
{
    for (auto& subAttribute : missileData.attributes)
    {
        subAttribute.damage *= originalScaleValue;
        subAttribute.damageCap *= originalScaleValue;
        subAttribute.damageBoomerang *= originalScaleValue;
        subAttribute.damageBoomerangCap *= originalScaleValue;
        subAttribute.criticalChance *= originalScaleValue;
        subAttribute.criticalChanceCap *= originalScaleValue;
        subAttribute.speed *= originalScaleValue;
        subAttribute.speedCap *= originalScaleValue;
        subAttribute.range *= originalScaleValue;
        subAttribute.rangeCap *= originalScaleValue;
        subAttribute.scale *= originalScaleValue;
        subAttribute.scaleCap *= originalScaleValue;
        subAttribute.attributesValue *= originalScaleValue;
        subAttribute.attributesUse *= originalScaleValue;
    }

    missiles::updateAttributes(missileData, unit->stats);

    missileData.updateAttributeLock = true;

    return true;
}

bool SkillSpellSteal::addAbility(Unit* unit)
{
    if (!unit)
        return false;

    Ability* lastAbility = unit->getLastCastedAbility();
    
    if (!lastAbility)
        return false;

    if (lastAbility->getEnergyCost() < this->minimumEnergy && this->minimumEnergy > 0.f)
        return false;

    if (lastAbility->getName() == this->getName() || (!this->stealWeaponAbility && lastAbility->weapon))
        return false;

    for (auto& abilityIndex : this->unit->abilities)
        if (abilityIndex->getName() == lastAbility->getName())
            return false;

    this->ability = SkillPack::load(lastAbility->filename, this->manager);
   
    if (!this->ability)
        return false;

    this->ability->unit = this->unit;
    this->ability->hotkey = this->hotkey;

    float originalScaleValue = this->originalScale + this->getAttributesValue("original-scale") - (unit->elite ? this->eliteScaleReduction + this->getAttributesValue("elite-scale-reduction") : 0.f);
       
    if (originalScaleValue > 0.f)
    {
        for (auto& attribute : lastAbility->attributes)
            for (auto& subAttribute : this->ability->attributes)
                if (attribute.name == subAttribute.name)
                    for (auto& field : attribute.fields)
                        for (auto& subField : subAttribute.fields)
                            subField.limit = field.value * originalScaleValue;

        if (originalScaleValue != 1.f)
        {
            this->ability->update(0.f);

            std::vector<missiles::MissileAttribute> attributesList;
            attributesList.clear();
            attributesList.insert(attributesList.end(), this->ability->missileData.attributes.begin(), this->ability->missileData.attributes.end());

            this->updateMissileAttributeList(this->ability->missileData, originalScaleValue, unit);

            for (auto& passive : this->ability->passives)
                for (auto abilityIndex : passive->abilities)
                    this->updateMissileAttributeList(abilityIndex->missileData, originalScaleValue, unit);

            if (dynamic_cast<AbilityActive*>(this->ability) != 0)
            {
                AbilityActive* abilityActive = dynamic_cast<AbilityActive*>(this->ability);
                for (auto abilityIndex : abilityActive->abilities)
                    this->updateMissileAttributeList(abilityIndex->missileData, originalScaleValue, unit);
            }      
        }     
        this->ability->setAttributeUpdateLock(true);
    }
 
    this->icon = this->iconActive != "" ? this->iconActive : this->ability->icon;
    
    if (this->copyTooltip)
    {
        this->caption = this->ability->caption;
        this->description = this->ability->description;
        this->energyCost = this->ability->energyCost;
        this->cooldownMax = this->ability->cooldownMax;
    }
   
    this->cooldownTime = this->cooldownMax - this->delay;
    this->duration = 0.f;
    this->castTimes = 0;

    this->updateTooltip = true;

    this->manager->playSound(this->soundName);

    if (this->targetProjectile)
        this->missileData.texture = unit->model->filename;
        
    if (this->missileData.texture != "")
    {
        Missile* missile = new Missile(this->missileData, unit->model->getPosition(PositionRegion::prCenter), this->unit);
        if (this->targetProjectile)
            missile->deathAnimation = false;
        missile->returnToCasterActive = true;
        missile->target(this->unit->model->getPosition(PositionRegion::prCenter), this->missileData.selfAngle);
        missile->data.efficiency = this->efficiency;
        missile->data.weaponDamage = this->weaponDamage;
        missile->origin = this->getName();
        missile->abilityOwner = this;
        this->manager->addMissile(*missile);
    }

    this->targetName = unit->caption;

    return true;
}

bool SkillSpellSteal::removeAbility()
{
    if (!this->ability || this->cooldownMax > this->cooldownTime)
        return false;

    if ((this->ability->castingTimeMax > 0.f && this->ability->castingTime < this->castingTimeMax) || this->ability == this->unit->chargingAbility || this->ability->active)
        return false;

    this->cooldownTime = 0.f;

    for (auto& missile : this->manager->missiles)
        if (missile->origin == this->ability->getName() && missile->ownerOriginal == this->unit)
            return false;

    this->ability->available = false;

    delete this->ability;
    this->ability = nullptr;

    this->icon = this->iconDefault;
    this->cooldownMax = this->cooldownMaxDefault;
    this->energyCost = this->energyCostDefault;
    this->description = this->descriptionDefault;
    this->caption = this->captionDefault;
    this->updateTooltip = true;
    this->targetName = "";

    return true;
}

