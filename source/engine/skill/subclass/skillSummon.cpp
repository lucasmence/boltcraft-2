#include "skillSummon.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../skillpack.hpp"

SkillSummon::SkillSummon()
{
    this->props.clear();
    this->range = 0.f;
    this->duration = 0.f;
    this->scale = 0.f;
    this->attributePercent = 1.f;
    this->damagePercent = 1.f;
    this->armorReduction = 0.f;
    this->energyCostLimit = 0.f;
    this->alreadySummonedRange = 0.f;
    this->cooldownCheckUnitAliveMax = 2.f;
    this->cooldownCheckUnitAlive = 0.f;
    this->cooldownDefault = 0.f;
    this->castingTimeDefault = 0.f;
    this->energyCostDefault = 0;
    this->unitName = "";
    this->unitNameSecondary = "";
    this->propData = "";
    this->environmentData = "";
    this->sfxDeath = "";
    this->specialEffectRecastMove = "";
    this->alliance = -1;
    this->diesWithSummoner = true;
    this->copyAttributes = true;
    this->decoy = false;
    this->decoyCopyAbilities = false;
    this->decoyCopyWeapon = false;
    this->applyPassives = true;
    this->move = true;
    this->applyBuffsOldSummoned = false;
    this->tauntEnemies = false;
    this->random = false;
    this->copyHealth = false;
    this->moveOnRecast = false;
    this->unitSpawned = false;
    this->castList.clear();
    this->regions.clear();
    this->units.clear();
}

SkillSummon::~SkillSummon()
{
    this->manager->log->append("Destroying skillSummon...");

    for (auto& propSession : this->props)
    {
        Prop* prop = propSession.prop;
        propSession.prop = nullptr;
        this->manager->delProp(*prop);
    }

    this->props.clear();
}

std::string SkillSummon::getField(std::string fieldName)
{
    if (this->unitName == "" && this->unitData != "")
    {
        this->unitName = this->getUnitName(this->unitData);
        this->unitNameSecondary = this->getUnitName(this->unitDataSecondary);
    }

    if (fieldName == "unit-name")
        return boost::lexical_cast<std::string>(this->unitName);
    if (fieldName == "unit-name-secondary")
        return boost::lexical_cast<std::string>(this->unitNameSecondary);
    if (fieldName == "duration")
        return TextLib::floatToString(this->duration + this->getAttributesValue("duration"), 0);
    if (fieldName == "attribute-percent")
        return TextLib::floatToString(this->attributePercent + this->getAttributesValue("attribute-percent"), 2);
    if (fieldName == "damage-percent")
        return TextLib::floatToStringDamage(this->damagePercent + this->getAttributesValue("damage-percent"), 2, true, this->manager);
    if (fieldName == "energy-cost-limit")
        return TextLib::floatToString(this->energyCostLimit + this->getAttributesValue("energy-cost-limit"), 0);
    if (fieldName == "armor-reduction")
        return TextLib::floatToString(this->armorReduction + this->getAttributesValue("armor-reduction"), 2);
    if (fieldName == "range")
        return boost::lexical_cast<std::string>(this->range);
    if (fieldName == "limit-cast")
        return boost::lexical_cast<std::string>(this->limitCast);
    if (fieldName == "total")
        return boost::lexical_cast<std::string>(this->total);

    return AbilityActive::getField(fieldName);
}

std::string SkillSummon::getUnitName(std::string jsonPath)
{
    if (jsonPath == "")
        return "";

    json jsonFile = Json::loadFromFile("data/"+jsonPath+".json");
    std::string unitNameSuccess = this->manager->language->getField("UNITS", jsonFile.value("caption", ""));
    jsonFile.clear();
    return unitNameSuccess;
}

bool SkillSummon::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->specialEffectRecastMove = Json::getString(jsonFile.value("special-effect-recast-move", ""));

    this->unitData = jsonFile.value("unit", "");
    this->unitDataSecondary = jsonFile.value("unit-secondary", "");
    this->propData = jsonFile.value("prop", "");
    this->environmentData = jsonFile.value("environment", "");
    this->duration = jsonFile.value("duration", 0.f);
    this->range = jsonFile.value("range", 0.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->scale = jsonFile.value("scale", 1.f);
    this->distanceSpawn = jsonFile.value("distance-spawn", 0.f);
    this->limitCast = jsonFile.value("limit-cast", 0);
    this->alliance = jsonFile.value("alliance", -1);
    this->total = jsonFile.value("total", 1);
    this->damagePercent = jsonFile.value("damage-percent", 1.f);
    this->energyCostLimit = jsonFile.value("energy-cost-limit", 0.f);
    this->alreadySummonedRange = jsonFile.value("already-summoned-range", 0.f);
    this->follower = jsonFile.value("follower", true);
    this->giveRewards = jsonFile.value("give-rewards", true);
    this->diesWithSummoner = jsonFile.value("dies-with-summoner", true);
    this->copyAttributes = jsonFile.value("copy-attributes", true);
    this->decoy = jsonFile.value("decoy", false);
    this->decoyCopyAbilities = jsonFile.value("decoy-copy-abilities", false);
    this->decoyCopyWeapon = jsonFile.value("decoy-copy-weapon", false);
    this->attributePercent = jsonFile.value("attribute-percent", 1.f);
    this->armorReduction = jsonFile.value("armor-reduction", 0.f);
    this->shadow = jsonFile.value("shadow", false);
    this->applyPassives = jsonFile.value("apply-passives", true);
    this->move = jsonFile.value("move", true);
    this->tauntEnemies = jsonFile.value("taunt-enemies", false);
    this->copyHealth = jsonFile.value("copy-health", false);
    this->random = jsonFile.value("random", false);
    this->moveOnRecast = jsonFile.value("move-on-recast", false);
    this->sfxDeath = Json::getString(jsonFile.value("sfx-death", ""));
    this->applyBuffsOldSummoned = jsonFile.value("apply-buffs-old-summoned", false);
    this->cooldownDefault = this->cooldownMax;
    this->castingTimeDefault = this->castingTimeMax;
    this->energyCostDefault = this->energyCost;

    for (int fieldIndex = 0; fieldIndex < jsonFile["units"].size(); fieldIndex++)
        this->units.push_back(jsonFile["units"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["regions"].size(); fieldIndex++)
        this->regions.push_back(jsonFile["regions"][fieldIndex].value("value", 0));

    if (jsonFile["rgba"].size() == 4)
        this->rgba = sf::Color(jsonFile["rgba"][0].value("red", 255),
                               jsonFile["rgba"][1].value("green", 255),
                               jsonFile["rgba"][2].value("blue", 255),
                               jsonFile["rgba"][3].value("alpha", 255));
    else
        this->rgba = sf::Color(255, 255, 255, 255);

    return true;
}

bool SkillSummon::update(float timer)
{
    AbilityActive::update(timer);

    if (this->decoy && this->unitData == "" && this->unit)
        this->unitData = this->unit->originFile;

    if (this->moveOnRecast)
    {
        this->cooldownCheckUnitAlive += timer;
        if (this->cooldownCheckUnitAliveMax <= this->cooldownCheckUnitAlive)
        {
            this->cooldownCheckUnitAlive = 0.f;
            bool previousStatus = this->unitSpawned;
            this->unitSpawned = this->checkUnitAlive();
            if (previousStatus != this->unitSpawned)
                if (!this->unitSpawned)
                    this->toggleRecast(false);
                else
                    this->toggleRecast(true);

        }  
    }
    
    if (!this->triggered && this->active)
    {
        for (auto& positionCurrent : this->castList)
        {
            this->triggered = true;
            this->active = false;

            sf::Vector2f position = this->unit->movement->getPointDistance(this->positionBegin,
                                                                           positionCurrent,
                                                                           this->range,
                                                                           true);

            for (int index = 0; index < this->total; index++)
            {
                if (this->random)
                    position = MathLib::getPointRandom(this->positionBegin,
                                                       this->distanceSpawn,
                                                       this->range,
                                                       MathLib::getAngleRandom());
                else
                    position = this->getRegion(index, position);
                this->spawnUnit(this->unitData, index, position);
                this->spawnUnit(this->unitDataSecondary, index + this->total, position);

                for (auto& unitIndex : this->units)
                    this->spawnUnit(unitIndex, index, position);

                this->spawnProp(this->propData, index, position);
                this->spawnEnvironment(this->environmentData, index, position);
            }
        }
        this->castList.clear();
    }

    if (this->props.size() > 0 && this->duration > 0.f)
        for (auto& propSession : this->props)
        {
            propSession.duration += timer;
            
            if (propSession.prop)
                if (!propSession.prop->active)
                {
                    propSession.prop = nullptr;
                    propSession.duration = this->duration;
                    continue;
                }

            if (propSession.duration >= this->duration)
            {
                Prop* prop = propSession.prop;
                propSession.prop = nullptr;

                if (prop)
                    this->manager->delProp(*prop);
            }
        }

    this->props.erase(std::remove_if(this->props.begin(),
                                     this->props.end(),
                                     [](SkillSummonProp& propSession) { return !propSession.prop; }),
                                     this->props.end());

    return true;
}

bool SkillSummon::cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (AbilityActive::cast(energyMax, positionBegin, positionEnd) || this->subAbility )
    {
        this->castList.emplace_back(positionEnd);
        return true;
    }

    return false;
}

bool SkillSummon::spawnEnvironment(std::string data, int index, sf::Vector2f position)
{
    if (data == "")
        return false;

    this->manager->playSound(this->soundName);

    if (this->specialEffectTexture != "")
    {
        SpecialEffect* specialEffect = sfxlib::add(this->manager,
                                                   this->specialEffectTexture,
                                                   "",
                                                   position,
                                                   "",
                                                   0.f,
                                                   this->scale,
                                                   0.f,
                                                   false,
                                                   false,
                                                   nullptr,
                                                   true,
                                                   true,
                                                   true);

        if (this->distanceSpawn != 0.f && specialEffect)
            specialEffect->model->sprite->move(index * (this->distanceSpawn / 2), index * (this->distanceSpawn / 2));
    }

    Environment* environment = new Environment(data, position, this->manager);
    environment->variable = this->getName();
    environment->model->sprite->setPosition(MathLib::getAreaCenter(environment->model->sprite->getGlobalBounds(), -1));

    if (this->particles.color.a > 0)
        environment->model->generateParticles(PositionRegion::prCenter,
                                              false,
                                              this->particles.color,
                                              this->particles.count,
                                              this->particles.duration,
                                              this->particles.size);

    this->manager->addEnvironment(*environment, true);

    return true;
}

bool SkillSummon::spawnProp(std::string data, int index, sf::Vector2f position)
{
    if (data == "")
        return false;

    this->manager->playSound(this->soundName);

    if (this->specialEffectTexture != "")
    {
        SpecialEffect* specialEffect = sfxlib::add(this->manager,
                                                   this->specialEffectTexture,
                                                   "",
                                                   position,
                                                   "",
                                                   0.f,
                                                   this->scale,
                                                   0.f,
                                                   false,
                                                   false,
                                                   nullptr,
                                                   true,
                                                   true,
                                                   true);

        if (this->distanceSpawn != 0.f && specialEffect)
            specialEffect->model->sprite->move(index * (this->distanceSpawn / 2), index * (this->distanceSpawn / 2));
    }
        

    if (this->limitCast > 0 && this->props.size() >= this->limitCast)
    {
        Prop* prop = this->props.front().prop;
        this->props.front().prop = nullptr;
        this->manager->delProp(*prop);

        this->props.erase(std::remove_if(this->props.begin(),
                                         this->props.end(),
                                         [](SkillSummonProp& propSession) { return !propSession.prop; }),
                                         this->props.end());
    }

    Prop* propNew = new Prop(data, position, this->manager);
    propNew->variable = this->getName();
    propNew->model->sprite->setPosition(MathLib::getAreaCenter(propNew->model->sprite->getGlobalBounds(), -1));
    propNew->deathAllowed = true;
    propNew->model->colorChangeTrigger(this->rgba);
    propNew->destructible = true;

    if (this->particles.color.a > 0)
        propNew->model->generateParticles(PositionRegion::prCenter,
                                          false,
                                          this->particles.color,
                                          this->particles.count,
                                          this->particles.duration,
                                          this->particles.size);

    this->manager->addProp(*propNew);

    this->props.emplace_back(SkillSummonProp{propNew, 0.f});

    return true;
}

bool SkillSummon::spawnUnit(std::string data, int index, sf::Vector2f position)
{
    if (data == "" || (this->decoy && this->unit->summoned))
        return false;

    if (this->moveOnRecast && this->unitSpawned)
    {
        this->recastMove();
        return true;
    }

    this->manager->playSound(this->soundName);

    if (this->specialEffectTexture != "")
    {
        SpecialEffect* specialEffect = new SpecialEffect(this->manager);
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->load(this->specialEffectTexture, position);
        this->manager->addSpecialEffect(*specialEffect);
        specialEffect->model->sprite->setScale(this->scale, this->scale);
        specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2, -specialEffect->model->sprite->getGlobalBounds().height / 2);

        if (this->total == 1)
            index = 1;

        if (this->distanceSpawn != 0.f)
            specialEffect->model->sprite->move(index * (this->distanceSpawn / 2), index * (this->distanceSpawn / 2));

        specialEffect->limitedTime = true;
    }

    if (this->alreadySummonedRange > 0.f)
    {
        bool unitSummonedFound = false;
        for (auto& unitIndex : this->manager->units)
            if (unitIndex->player == this->unit->player && unitIndex->originFile == data)
                if (MathLib::getDistance(unitIndex->model->getPosition(PositionRegion::prCenter), position) <= this->alreadySummonedRange)
                {
                    unitSummonedFound = true;
                    if (this->applyBuffsOldSummoned)
                        for (auto& buffIndex : this->buffs)
                            buffIndex->addSession(unitIndex, true, nullptr, unitIndex->model->getPosition(PositionRegion::prCenter));
                    break;
                }

        if (unitSummonedFound)
            return false;
    }

    if (this->limitCast > 0)
    {
        int count = 0;
        Unit* firstUnit = nullptr, *lowerestHealthUnit = nullptr;

        for (auto& unitIndex : this->manager->units)
            if (unitIndex->owner == this->unit->owner && unitIndex->summonedGroupId == this->getName() && unitIndex->summoned)
            {
                if (!firstUnit)
                    firstUnit = unitIndex;

                if (!lowerestHealthUnit || lowerestHealthUnit->stats->health > unitIndex->stats->health)
                    lowerestHealthUnit = unitIndex;

                count++;       
            }

        if (count >= this->limitCast)
        {
            if (this->duration > 0.f && firstUnit)
                firstUnit->stats->health = 0.f;
            else if (this->duration <= 0.f && lowerestHealthUnit)
                lowerestHealthUnit->stats->health = 0.f;
        }

        firstUnit = nullptr;
        lowerestHealthUnit = nullptr;
    }

    Unit *unit = new Unit(data,
                          position,
                          (this->alliance != -1 ? this->alliance : this->unit->owner),
                          this->manager, 
                          false, 
                          !this->decoyCopyWeapon);

    this->unit->player->statistics.addCustomField("unitsSummoned", 1);
    unit->giveRewards = (this->giveRewards);
    unit->summoned = true;

    if (this->unit->weapons.size() > 0 && this->decoyCopyWeapon && this->unit->inventory->items.size() > 0)
    {
        Item* itemWeapon = new Item(this->unit->inventory->items.front()->filename,
                                    unit->model->getPosition(PositionRegion::prDefault),
                                    this->manager);

        itemWeapon->pick(unit->inventory);
        unit->intelligence->intelligenceAbilities.clear();
        unit->intelligence->configureSkillList(0);
    }
    
    if (this->diesWithSummoner)
    {
        unit->summoner = this->unit;
        unit->diesWithSummoner = this->diesWithSummoner;
        unit->summonedGroupId = this->getName();
    }
        
    unit->attributePercent = this->attributePercent + this->getAttributesValue("attribute-percent");
    unit->damagePercent = this->damagePercent + this->getAttributesValue("damage-percent");
    unit->intelligence->energyCostLimit = this->energyCostLimit + this->getAttributesValue("energy-cost-limit");
    unit->stats->armorMagical -= this->armorReduction + this->getAttributesValue("armor-reduction");
    unit->stats->armorPhysical -= this->armorReduction + this->getAttributesValue("armor-reduction");
    unit->applyPassives = this->applyPassives;
    unit->sfxDeath = this->sfxDeath;

    if (this->rgba != sf::Color(255, 255, 255, 255))
    {
        unit->model->colorOriginal = this->rgba;
        unit->model->colorChangeReset();
    } 
    
    if (this->decoy)
    {
        Stats::clearAttributes(unit->stats);
        unit->stats->level = this->unit->stats->level;
        unit->model->silent = true;

        if (this->decoyCopyAbilities)
        {
            unit->deleteAbilities();
            unit->deletePassives();

            unit->clearMissiles();

            int firstIndex = -1;

            for (int index = 0; index < 6; index++)
                for (auto& ability : this->unit->abilities)
                    if (ability->hotkey == index && this != ability)
                    {
                        unit->addAbility(SkillPack::load(ability->filename, this->manager), index);
                        if (firstIndex == -1)
                            firstIndex = index;
                        break;
                    }  

            for (auto& ability : unit->abilities)
                this->manager->addAbility(*ability);

            unit->intelligence->configureSkillList(0);
        }

        if (this->shadow)
        {
            unit->intelligence->active = false;
            unit->intelligence->namedata = "shadow";
            unit->ethereal = true;
            if (unit->shadow)
                delete unit->shadow;
            unit->shadow = nullptr;
        }
    }  

    if (this->copyAttributes)
    {
        float attributePercentValue = this->attributePercent + this->getAttributesValue("attribute-percent");
        Stats::copyAttributes(this->unit->stats, unit->stats, true, attributePercentValue);
        unit->stats->criticalChance += this->unit->stats->criticalChance * attributePercentValue;
    }

    unit->stats->healthMax += this->getAttributesValue("health");
    unit->reset();

    if (this->duration > 0.f)
    {
        unit->temporary = true;
        unit->temporaryTimeMax = this->duration + this->getAttributesValue("duration");
    }

    if (this->follower)
    {
        unit->intelligence->targetFollow = this->unit;
        unit->intelligence->follower = this->follower;
    }
    else if (this->move)
    {
        unit->intelligence->moveAttack = true;
        unit->movePoint(this->positionEnd);
    }

    if (this->tauntEnemies)
        for (auto& unitIndex : this->manager->units)
            if (unitIndex->player != this->unit->player && unitIndex->intelligence->target == this->unit)
            {
                unitIndex->intelligence->taunted = false;
                unitIndex->intelligence->lockTarget(*unit);
                unitIndex->intelligence->taunted = true;
            }

    unit->group = this->unit->group;
    unit->intelligence->originalPosition = this->unit->intelligence->originalPosition;
    unit->movement->lastSafePath = this->unit->intelligence->originalPosition;

    if (!this->applyBuffsOldSummoned)
        for (auto& buffIndex : this->buffs)
            buffIndex->addSession(unit, true, nullptr, position);

    if (this->particles.color.a > 0)
        unit->model->generateParticles(PositionRegion::prCenter,
                                        false,
                                        this->particles.color,
                                        this->particles.count,
                                        this->particles.duration,
                                        this->particles.size);

    if (this->copyHealth)
        unit->stats->health = this->unit->stats->health;

    unit->origin = this->getName();

    this->manager->addUnit(*unit);

    this->unitSpawned = this->moveOnRecast ? true : false;
    this->toggleRecast(true);

    return true;
}

sf::Vector2f SkillSummon::getRegion(int index, sf::Vector2f defaultPosition)
{
    if (this->regions.size() <= 0 || this->regions.size() != this->total || index >= this->regions.size())
        return defaultPosition;

    for (auto& regionIndex : this->manager->portals)
        if (regionIndex->index == this->regions.at(index))
            return sf::Vector2f(regionIndex->regionFloat.left, regionIndex->regionFloat.top);

    return defaultPosition;
}

bool SkillSummon::checkUnitAlive()
{
    if (!this->moveOnRecast)
        return false;

    for (auto& unitIndex : this->manager->units)
        if (unitIndex->player == this->unit->player && unitIndex->originFile == this->unitData && unitIndex->summoned && unitIndex->origin == this->getName())
            {
                return true;
                break;
            }

    return false;
}

bool SkillSummon::toggleRecast(bool value)
{
    if (!this->moveOnRecast)
        return false;

    this->cooldownMax = value ? 1.f : this->cooldownDefault;
    this->energyCost = value ? 0 : this->energyCostDefault;
    this->castingTimeMax = value ? 0.10f : this->castingTimeDefault;
    this->updateTooltip = true;

    return true;
}

bool SkillSummon::recastMove()
{
    if (!this->moveOnRecast || !this->unitSpawned)
        return false;

    bool moved = false;
    int index = 0;

    for (auto& unitIndex : this->manager->units)
        if (unitIndex->player == this->unit->player && unitIndex->originFile == this->unitData)
        {
            unitIndex->intelligence->target = nullptr;
            unitIndex->intelligence->targetDead = true;

            sf::Vector2f finalPosition = this->positionEnd;
            
            if (index > 0)
                finalPosition = MathLib::getPointRandom(this->positionEnd, 96.f, 32.f, 360.f, unitIndex->movement->getAngle());

            if (MathLib::getDistance(unitIndex->model->getPosition(), unit->model->getPosition()) >= 600.f)
            {
                sf::Vector2f positionSpawn = MathLib::getPointRandom(this->unit->model->getPosition(), 96.f, 32.f, 360.f, unitIndex->movement->getAngle());

                unitIndex->model->sprite->setPosition(sf::Vector2f(positionSpawn.x - unitIndex->model->sprite->getGlobalBounds().width * 0.5f, positionSpawn.y - unitIndex->model->sprite->getGlobalBounds().height * 0.5f));
                unitIndex->movement->setMoving(false);
            }
            
            unitIndex->movePoint(finalPosition);

            moved = true;
            index++; 
        }

    if (moved && this->specialEffectRecastMove != "")
        sfxlib::add(this->manager,
                    this->specialEffectRecastMove,
                    "",
                    this->positionEnd,
                    "",
                    0.f,
                    this->scale,
                    0.f,
                    false,
                    false,
                    nullptr,
                    true,
                    true,
                    true);
    return true;
}