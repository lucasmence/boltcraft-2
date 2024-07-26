#include "skillAnimateDead.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../library/mathLib.hpp"
#include "../skillpack.hpp"

SkillAnimateDead::SkillAnimateDead()
{
    this->range = 0.f;
    this->duration = 0.f;
    this->scale = 0.f;
    this->attributePercent = 1.f;
    this->damagePercent = 1.f;
    this->armorReduction = 0.f;
    this->energyCostLimit = 0.f;
    this->alreadySummonedRange = 0.f;
    this->distanceSpawn = 0.f;
    this->damagePercent = 1.f;
    this->damagePerSecond = 0.f;
    this->limitCast = 0;
    this->total = 0;
    this->follower = true;
    this->giveRewards = true;
    this->sfxDeath = "";
    this->diesWithSummoner = true;
    this->copyAttributes = true;
    this->decoy = false;
    this->decoyCopyAbilities = false;
    this->applyPassives = true;
    this->move = true;
    this->applyBuffsOldSummoned = false;
    this->graveyardRemove = false;
    this->castList.clear();
}

SkillAnimateDead::~SkillAnimateDead()
{
    this->manager->log->append("Destroying skillAnimateDead...");
}

std::string SkillAnimateDead::getField(std::string fieldName)
{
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

bool SkillAnimateDead::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->duration = jsonFile.value("duration", 0.f);
    this->range = jsonFile.value("range", 0.f);
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->scale = jsonFile.value("scale", 1.f);
    this->distanceSpawn = jsonFile.value("distance-spawn", 0.f);
    this->limitCast = jsonFile.value("limit-cast", 0);
    this->total = jsonFile.value("total", 1);
    this->damagePercent = jsonFile.value("damage-percent", 1.f);
    this->energyCostLimit = jsonFile.value("energy-cost-limit", 0.f);
    this->alreadySummonedRange = jsonFile.value("already-summoned-range", 0.f);
    this->damagePerSecond = jsonFile.value("damage-per-second", 0.f);
    this->follower = jsonFile.value("follower", true);
    this->giveRewards = jsonFile.value("give-rewards", true);
    this->diesWithSummoner = jsonFile.value("dies-with-summoner", true);
    this->copyAttributes = jsonFile.value("copy-attributes", true);
    this->decoy = jsonFile.value("decoy", false);
    this->decoyCopyAbilities = jsonFile.value("decoy-copy-abilities", false);
    this->attributePercent = jsonFile.value("attribute-percent", 1.f);
    this->armorReduction = jsonFile.value("armor-reduction", 0.f);
    this->applyPassives = jsonFile.value("apply-passives", true);
    this->move = jsonFile.value("move", true);
    this->sfxDeath = Json::getString(jsonFile.value("sfx-death", ""));
    this->applyBuffsOldSummoned = jsonFile.value("apply-buffs-old-summoned", false);
    this->graveyardRemove = jsonFile.value("graveyard-remove", false);

    if (jsonFile["rgba"].size() == 4)
        this->rgba = sf::Color(jsonFile["rgba"][0].value("red", 255),
                               jsonFile["rgba"][1].value("green", 255),
                               jsonFile["rgba"][2].value("blue", 255),
                               jsonFile["rgba"][3].value("alpha", 255));
    else
        this->rgba = sf::Color(255, 255, 255, 255);

    return true;
}

bool SkillAnimateDead::update(float timer)
{
    AbilityActive::update(timer);
    
    if (!this->triggered && this->active)
    {
        for (auto& positionCurrent : this->castList)
        {
            std::string unitName = this->manager->worldMap->callFromGraveyard(TextLib::removeFileExtension(this->unit->originFile), this->graveyardRemove);

            if (unitName != "")
            {
                this->manager->playSound(this->soundName);
                this->triggered = true;
                this->active = false;

                sf::Vector2f position = this->unit->movement->getPointDistance(this->positionBegin,
                    positionCurrent,
                    this->range,
                    true);

                for (int index = 0; index < this->total; index++)
                    this->spawnUnit(unitName, index, position);
            }
            else
            {
                this->triggered = true;
                this->active = false;
                this->cooldownTime = this->cooldownMax * 0.5f;
            }        
           
        }
        this->castList.clear();
    }

    return true;
}

bool SkillAnimateDead::cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (AbilityActive::cast(energyMax, positionBegin, positionEnd) || this->subAbility )
    {
        this->castList.emplace_back(positionEnd);
        return true;
    }

    return false;
}

bool SkillAnimateDead::spawnUnit(std::string data, int index, sf::Vector2f position)
{
    if (data == "" || (this->decoy && this->unit->summoned))
        return false;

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
        Unit* firstUnit = nullptr;
        for (auto& unitIndex : this->manager->units)
            if (unitIndex->owner == this->unit->owner && unitIndex->summonedGroupId == this->getName() && unitIndex->summoned)
            {
                if (!firstUnit)
                    firstUnit = unitIndex;

                count++;
                if (count >= this->limitCast && firstUnit)
                {
                    firstUnit->stats->health = 0.f;
                    firstUnit = unitIndex;
                }         
            }
    }

    Unit *unit = new Unit(data,
                          position,
                          this->unit->owner,
                          this->manager);
    this->unit->player->statistics.addCustomField("unitsSummoned", 1);
    unit->giveRewards = (this->giveRewards);
    unit->summoned = true;
    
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
    unit->stats->healthRegeneration = this->damagePerSecond > 0.f ? Stats::getAttribute(Stats::AttributeType::atHealthMax, unit->stats) * -this->damagePerSecond : unit->stats->healthRegeneration;

    if (this->rgba != sf::Color(255, 255, 255, 255))
    {
        unit->model->colorOriginal = this->rgba;
        unit->model->colorChangeReset();
    } 
    
    if (this->decoy)
    {
        Stats::clearAttributes(unit->stats);
        unit->stats->level = this->unit->stats->level;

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
    }  

    if (this->copyAttributes)
        Stats::copyAttributes(this->unit->stats, unit->stats, true, this->attributePercent + this->getAttributesValue("attribute-percent"));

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
    unit->group = this->unit->group;
    unit->intelligence->originalPosition = this->unit->intelligence->originalPosition;
    unit->movement->lastSafePath = this->unit->intelligence->originalPosition;

    if (!this->applyBuffsOldSummoned)
    {
        for (auto& buffIndex : this->buffs)
            buffIndex->addSession(unit, true, nullptr, position);

        if (unit->segments.size() > 0)
            for (auto& segment : unit->segments)
                for (auto& buffIndex : this->buffs)
                    buffIndex->addSession(segment, true, nullptr, position);
    }
        

    if (this->particles.color.a > 0)
        unit->model->generateParticles(PositionRegion::prCenter,
                                        false,
                                        this->particles.color,
                                        this->particles.count,
                                        this->particles.duration,
                                        this->particles.size);

    this->manager->addUnit(*unit);

    return true;
}
