#include "skillAoeDamageOverTime.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillAoeDamageOverTime::SkillAoeDamageOverTime()
{
    this->specialEffect = nullptr;
    this->area = 0.f;
    this->damage = 0.f;
    this->criticalChance = 0.f;
    this->lifesteal = 0.f;
    this->scale = 0.f;
    this->damageType = 1;
    this->specialEffectTexture = "";
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->intervalTime = 0.f;
    this->intervalTimeBuff = 0.f;
    this->intervalTimeMax = 0.5f;
    this->intervalTimeBuffMax = 0.5f;
    this->damageBonusSingleTarget = 0.f;
    this->stopMovement = false;
    this->heal = false;
    this->running = false;

    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
    this->energyCosts.clear();
    this->cooldowns.clear();
}

SkillAoeDamageOverTime::~SkillAoeDamageOverTime()
{
    this->manager->log->append("Destroying skillAoeDamageOverTime...");

    if (this->specialEffect != nullptr)
        this->manager->delSpecialEffect(*this->specialEffect);

    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
    this->energyCosts.clear();
    this->cooldowns.clear();
}

std::string SkillAoeDamageOverTime::getField(std::string fieldName)
{

    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage"), 0, true, this->manager);
    if (fieldName == "damage-bonus-single-target")
        return TextLib::floatToStringDamage(this->damageBonusSingleTarget, 0, true, this->manager);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "lifesteal")
        return boost::lexical_cast<std::string>(this->lifesteal);
    if (fieldName == "area")
        return boost::lexical_cast<std::string>(this->area);
    if (fieldName == "critical-chance")
        return boost::lexical_cast<std::string>(this->criticalChance);
    if (fieldName == "interval-time-damage")
        return boost::lexical_cast<std::string>(this->intervalTimeMax);
    if (fieldName == "interval-time-buff")
        return boost::lexical_cast<std::string>(this->intervalTimeBuffMax);
    if (fieldName == "energy-cost-second")
        return boost::lexical_cast<std::string>(this->energyCosts.at(1));

    return AbilityActive::getField(fieldName);
}

bool SkillAoeDamageOverTime::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->scale = jsonFile.value("scale", 1.f);
    this->damage = jsonFile.value("damage", 0.f);
    this->damageBonusSingleTarget = jsonFile.value("damage-bonus-single-target", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->area = jsonFile.value("area", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->damageType = jsonFile.value("damage-type", 1);
    this->heal = (jsonFile.value("heal", false));
    this->soundName = Json::getString(jsonFile.value("sound-name",""));
    this->intervalTimeMax = jsonFile.value("interval-time-damage", 0.5f);
    this->intervalTimeBuffMax = jsonFile.value("interval-time-buff", 0.5f);

    this->icons.push_back(this->icon);
    this->icons.push_back(Json::getString(jsonFile.value("icon-off", "")));
    this->captions.push_back(this->caption);
    this->captions.push_back(Json::getString(jsonFile.value("caption-off", "")));
    this->descriptions.push_back(this->description);
    this->descriptions.push_back(Json::getString(jsonFile.value("description-off", "")));
    this->cooldowns.push_back(this->cooldownMax);
    this->cooldowns.push_back(jsonFile.value("cooldown-off", 0.f));
    this->energyCosts.push_back(this->energyCost);
    this->energyCosts.push_back(jsonFile.value("energy-cost-second", 0.f));

    return true;
}

bool SkillAoeDamageOverTime::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->running = !this->running;

        if (this->running)
        {
            this->icon = this->icons.at(1);
            this->caption = this->captions.at(1);
            this->description = this->descriptions.at(1);
            this->cooldownMax = this->cooldowns.at(1);
            this->energyCost = 0.f;
            this->updateTooltip = true;

            this->manager->playSound(this->soundName);

            this->specialEffect = nullptr;
            if (this->specialEffectTexture != "")
            {
                this->specialEffect = new SpecialEffect(this->manager);
                this->specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                this->specialEffect->load(this->specialEffectTexture, this->unit->model->getPosition(PositionRegion::prCenter));
                this->specialEffect->setTarget(this->unit);
                this->specialEffect->autoScale = false;
                this->specialEffect->originalScale = this->scale;
                this->specialEffect->behind = true;
                this->manager->addSpecialEffect(*this->specialEffect);
            }
        }
    }

    if (this->active)
        if (this->running)
            this->dealDamage(timer);
        else
        {
            this->icon = this->icons.at(0);
            this->caption = this->captions.at(0);
            this->description = this->descriptions.at(0);
            this->cooldownMax = this->cooldowns.at(0);
            this->energyCost = this->energyCosts.at(0);
            this->updateTooltip = true;

            this->active = false;
            if (this->specialEffect != nullptr)
                this->manager->delSpecialEffect(*this->specialEffect);
            this->specialEffect = nullptr;
        }

    return true;
}

bool SkillAoeDamageOverTime::dealDamage(float timer)
{
    if (this->intervalTime < this->intervalTimeMax)
        this->intervalTime += timer;
    else
        this->intervalTime = 0.f;

    if (this->intervalTimeBuff < this->intervalTimeBuffMax)
        this->intervalTimeBuff += timer;
    else
        this->intervalTimeBuff = 0.f;

    if (this->intervalTime != 0.f && this->intervalTimeBuff != 0.f)
        return false;

    if (this->energyCosts.at(1) > 0.f)
    {
        if (Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats) >= this->energyCosts.at(1) / (1.f / this->intervalTimeMax))
            this->unit->stats->energy -= this->energyCosts.at(1) / (1.f / this->intervalTimeMax);
        else
        {
            this->running = false;
            return false;
        }
    }

    int unitCount = 0;
    Unit *lastUnit = nullptr;

    for (auto &unit : manager->units)
    {
        bool collided = false;

        if (this->specialEffectTexture != "" && this->specialEffect != nullptr)
            collided = this->specialEffect->model->sprite->getGlobalBounds().intersects(unit->model->sprite->getGlobalBounds());
        else
            collided = this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter)) <= this->area;

        if (unit->alive && collided)
        {
            bool unitFound = false;
            if (unit->owner == this->unit->owner && this->heal)
            {
                unitFound = true;

                if (this->intervalTime == 0.f)
                {
                    unitCount++;

                    if (lastUnit == nullptr)
                        lastUnit = unit;

                    Damage::heal(manager,
                                 (this->damage + this->getAttributesValue("damage")) / (1.f / this->intervalTimeMax),
                                 unit->model->getPosition(PositionRegion::prTop),
                                 unit->getId(),
                                 unit);
                }

            }
            else if (unit->owner != this->unit->owner)
            {
                unitFound = true;

                if (this->intervalTime == 0.f)
                {
                    unitCount++;

                    if (lastUnit == nullptr)
                        lastUnit = unit;

                    if (!this->heal)
                    {
                        Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

                        Damage::dealDamage(manager,
                                           *unit,
                                           *this->unit,
                                           damageType,
                                           this->lifesteal,
                                           (this->damage + this->getAttributesValue("damage")) / (1.f / this->intervalTimeMax),
                                           this->efficiency,
                                           unit->model->getPosition(PositionRegion::prTop),
                                           this->unit->model->getPosition(PositionRegion::prTop),
                                           unit->getId(),
                                           this->criticalChance,
                                           false, 
                                           "", 
                                           false, 
                                           false,
                                           this->weaponDamage);
                    }
                }
            }

            if (unitFound && this->intervalTimeBuff == 0.f)
                for (auto &debuffIndex : this->buffs)
                    debuffIndex->addSession(unit);
        }
    }

    if (unitCount == 1 && lastUnit != nullptr && this->damageBonusSingleTarget > 0.f)

        if (lastUnit->owner == this->unit->owner && this->heal)
        {
            Damage::heal(manager,
                         ((this->damage + this->getAttributesValue("damage")) / (1.f / this->intervalTimeMax)) * this->damageBonusSingleTarget,
                         lastUnit->model->getPosition(PositionRegion::prTop),
                         lastUnit->getId(),
                         lastUnit);
        }
        else if (lastUnit->owner != this->unit->owner)
        {
            Damage::DamageType damageType = static_cast<Damage::DamageType>(this->damageType);

            Damage::dealDamage(manager,
                               *lastUnit,
                               *this->unit,
                               damageType,
                               this->lifesteal,
                               ((this->damage + this->getAttributesValue("damage")) / (1.f / this->intervalTimeMax)) * this->damageBonusSingleTarget,
                               this->efficiency,
                               lastUnit->model->getPosition(PositionRegion::prTop),
                               this->unit->model->getPosition(PositionRegion::prTop),
                               lastUnit->getId(),
                               this->criticalChance,
                               false, 
                               "", 
                               false, 
                               false,
                               this->weaponDamage);
        }



    return true;
}
