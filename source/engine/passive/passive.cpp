#include "passive.hpp"
#include "../manager.hpp"
#include "../skill/skillpack.hpp"
#include "../library/sfxlib.hpp"
#include "../library/mathLib.hpp"
#include "../unit/unit.hpp"
#include "passivepack.hpp"

Passive::Passive()
{
    this->data.unitValue = nullptr;
    this->data.intValue = 0;
    this->data.floatValue = 0.f;

    this->manager = nullptr;
    this->unit = nullptr;
    this->specialEffectTriggerReady = nullptr;
    this->modelSfx = nullptr;

    this->caption = "";
    this->description = "";
    this->filename = "";
    this->sfx = "";
    this->sfxPosition = "ground";
    this->sfxMissiles = "";
    this->unitSummon = "";
    this->source = "";

    this->updateTooltip = false;
    this->active = false;
    this->triggered = true;
    this->attributeUpdate = true;
    this->available = true;
    this->withoutTakeDamage = false;
    this->permanent = false;
    this->triggerSummonedUnits = true;
    this->sfxBehind = false;
    this->sfxCastPosition = false;
    this->subPassiveExtraFields = false;
    this->hidden = false;
    this->stackable = false;
    this->gotThisTurn = false;

    this->cooldownTime = 0.f;
    this->cooldownMax = 0.f;
    this->cooldownTriggerTime = 0.f;
    this->cooldownTriggerTimeMax = 5.f;
    this->rangeCheckCycleTimeMax = 0.f;
    this->rangeCheckCycleTime = 0.f;
    this->rangeCheckEnemy = 0.f;
    this->autoCast = false;
    this->triggerCount = 1;
    this->triggerCountCurrent = 0;
    this->buffsStack = 0;

    this->attributes.clear();
    this->events.clear();
    this->buffsName.clear();
    this->buffs.clear();
    this->abilitiesName.clear();
    this->abilities.clear();
    this->abilitiesEvent.clear();
    this->passives.clear();
    this->passivesName.clear();
    this->buffsBlacklistEvent.clear();
    this->buffsWhitelistEvent.clear();

    this->specialEffectTriggerReadyTexture = "";
}

bool Passive::destroyAbilities()
{
    if (this->specialEffectTriggerReady != nullptr)
        this->specialEffectTriggerReady->active = false;

    if (this->modelSfx)
        this->modelSfx->active = false;

    this->buffsName.clear();
    for (auto& debuffIndex : this->buffs)
        this->manager->delAbility(*debuffIndex);
    this->buffs.clear();

    this->abilitiesName.clear();
    for (auto& ability : this->abilities)
        this->manager->delAbility(*ability);
    this->abilities.clear();

    for (auto& passive : this->passives)
        this->manager->delPassive(*passive);
    this->passives.clear();

    return true;
}

bool Passive::load(json& jsonFile)
{
    this->icon = Json::getString(jsonFile.value("icon", ""));
    this->caption = Json::getString(jsonFile.value("caption", ""));
    this->description = Json::getString(jsonFile.value("description", ""));
    this->filename = Json::getString(jsonFile.value("filename", ""));
    this->unitSummon = Json::getString(jsonFile.value("unit-summon", ""));
    this->setName(Json::getString(jsonFile.value("name", "")));
    this->specialEffectTriggerReadyTexture = Json::getString(jsonFile.value("special-effect-trigger-ready-texture", ""));
    this->rangeCheckCycleTimeMax = jsonFile.value("range-check-cycle", 0.f);
    this->rangeCheckEnemy = jsonFile.value("range-check-enemy", 0.f);
    this->autoCast = jsonFile.value("auto-cast", false);
    this->cooldownMax = jsonFile.value("cooldown", 0.f);
    this->cooldownTime = jsonFile.value("cooldown-initial", this->cooldownMax);
    this->cooldownTriggerTimeMax = jsonFile.value("cooldown-triger", 5.f);
    this->triggerCount = jsonFile.value("trigger-count", 1);
    this->sfx = Json::getString(jsonFile.value("sfx", ""));
    this->sfxCast = Json::getString(jsonFile.value("sfx-cast", ""));
    this->sfxPosition = Json::getString(jsonFile.value("sfx-position", "ground"));
    this->sfxMissiles = Json::getString(jsonFile.value("sfx-missiles", ""));
    this->sfxBehind = jsonFile.value("sfx-behind", false);
    this->sfxCastPosition = jsonFile.value("sfx-cast-position", false);
    this->buffsStack = jsonFile.value("buffs-stack", 0);
    this->removeWhitelistBuff = jsonFile.value("remove-whitelist-buff", false);
    this->subPassiveExtraFields = jsonFile.value("sub-passive-extra-fields", false);
    this->hidden = jsonFile.value("hidden", false);
    this->stackable = jsonFile.value("stackable", false);
    this->source = Json::getString(jsonFile.value("source", ""));

    if (jsonFile.value("cooldown-random", false))
        this->cooldownMax = MathLib::getRandomNumber(this->cooldownMax / 2.f, this->cooldownMax);
    
    this->loadAttributes(jsonFile);
    this->loadEvents(jsonFile);

    for (int fieldIndex = 0; fieldIndex < jsonFile["abilities-event"].size(); fieldIndex++)
        this->abilitiesEvent.push_back(jsonFile["abilities-event"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["passives"].size(); fieldIndex++)
        this->passivesName.push_back(jsonFile["passives"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["buffs-blacklist"].size(); fieldIndex++)
        this->buffsBlacklistEvent.push_back(jsonFile["buffs-blacklist"][fieldIndex].value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["buffs-whitelist"].size(); fieldIndex++)
        this->buffsWhitelistEvent.push_back(jsonFile["buffs-whitelist"][fieldIndex].value("value", ""));

    this->triggerSummonedUnits = jsonFile.value("trigger-summoned-units", this->triggerSummonedUnits);

    return true;
}

bool Passive::loadEvents(json& jsonFile)
{
    std::string group = "events";

    if (jsonFile[group].size() <= 0)
        return false;

    if (jsonFile[group].value("cast-skill", false))
        this->events.push_back(UnitListenerEvent::uleCastSkill);

    if (jsonFile[group].value("get-item", false))
        this->events.push_back(UnitListenerEvent::uleGetItem);

    if (jsonFile[group].value("take-damage", false))
        this->events.push_back(UnitListenerEvent::uleTakeDamage);        

    if (jsonFile[group].value("deal-damage", false))
    {
        this->events.push_back(UnitListenerEvent::uleDealDamage);
        this->events.push_back(UnitListenerEvent::uleDealDamageCritical);

        if (jsonFile[group].value("deal-damage-session", false))
            this->events.push_back(UnitListenerEvent::uleDealDamageSession);
    }   
    else if (jsonFile[group].value("deal-damage-critical", false))
        this->events.push_back(UnitListenerEvent::uleDealDamageCritical);

    if (jsonFile[group].value("without-take-damage", false))
    {
        this->events.push_back(UnitListenerEvent::uleWithoutTakeDamage);
        this->withoutTakeDamage = true;
    }

    if (jsonFile[group].value("kill-unit", false))
        this->events.push_back(UnitListenerEvent::uleKillUnit);
    if (jsonFile[group].value("kill-unit-summoned", false))
        this->events.push_back(UnitListenerEvent::uleKillUnitSummoned);
    if (jsonFile[group].value("fatal-damage", false))
        this->events.push_back(UnitListenerEvent::uleFatalDamage);
    if (jsonFile[group].value("stand", false))
        this->events.push_back(UnitListenerEvent::uleStand);
    if (jsonFile[group].value("use-consumible", false))
        this->events.push_back(UnitListenerEvent::uleUseConsumible);
    if (jsonFile[group].value("use-potion", false))
        this->events.push_back(UnitListenerEvent::uleUsePotion);

    if (jsonFile[group].value("range-check-enemy", 0.f) > 0.f)
    {
        this->events.push_back(UnitListenerEvent::uleEnemyRange);
        this->rangeCheckEnemy = jsonFile[group].value("range-check-enemy", 0.f);
    }

    this->triggerSummonedUnits = true;
    for (auto& eventIndex : this->events)
        if (eventIndex == UnitListenerEvent::uleCastSkill || eventIndex == UnitListenerEvent::uleEnemyRange || eventIndex == UnitListenerEvent::uleFatalDamage ||
            eventIndex == UnitListenerEvent::uleWithoutTakeDamage || eventIndex == UnitListenerEvent::uleTakeDamage)
        {
            this->triggerSummonedUnits = false;
            break;
        }
    
    return true;
}

bool Passive::loadAttributes(json& jsonFile)
{
    this->attributes.clear();

    std::string groupAttributes = "attributes";
    std::string groupFields = "fields";

    for (int attributeIndex = 0; attributeIndex < jsonFile[groupAttributes].size(); attributeIndex++)
    {
        AbilityAttribute attribute;

        attribute.name = Json::getString(jsonFile[groupAttributes][attributeIndex].value("name", ""));
        attribute.value = 0.f;
        attribute.fields.clear();

        for (int fieldIndex = 0; fieldIndex < jsonFile[groupAttributes][attributeIndex][groupFields].size(); fieldIndex++)
        {
            AbilityAttributeField attributeField;

            attributeField.key = Json::getString(
                                 jsonFile[groupAttributes][attributeIndex][groupFields][fieldIndex].value("key", ""));
            attributeField.coefficient = jsonFile[groupAttributes][attributeIndex][groupFields][fieldIndex].value("coefficient", 0.f);
            attributeField.value = jsonFile[groupAttributes][attributeIndex][groupFields][fieldIndex].value("value", 0.f);

            attribute.fields.emplace_back(attributeField);
        }

        this->attributes.emplace_back(attribute);
    }

    return true;
}

std::string Passive::getField(std::string fieldName)
{
    if (fieldName == "trigger-count-current")
        return boost::lexical_cast<std::string>(this->triggerCountCurrent);
    if (fieldName == "trigger-count")
        return boost::lexical_cast<std::string>(this->triggerCount);
    if (fieldName == "cooldown")
        return TextLib::floatToString(this->cooldownMax, 2);
    if (fieldName == "cooldown-trigger")
        return TextLib::floatToString(this->cooldownTriggerTimeMax, 2);
    if (fieldName == "range-check-cycle")
        return TextLib::floatToString(this->rangeCheckCycleTimeMax, 2);
    if (fieldName == "range-check-enemy")
        return TextLib::floatToString(this->rangeCheckEnemy, 2);
    if (fieldName == "data-int-value")
        return boost::lexical_cast<std::string>(this->data.intValue);
    if (fieldName == "data-float-value")
        return TextLib::floatToString(this->data.floatValue, 2);
    if (fieldName == "buffs-stack")
        return boost::lexical_cast<std::string>(this->buffsStack);

    if (this->attributes.size() > 0)
        for (auto& attribute : this->attributes)
        {
            if (fieldName == attribute.name + "-VALUE")
                return boost::lexical_cast<std::string>(attribute.value);
            else if (fieldName == attribute.name + "-CAPTION")
                return this->manager->language->getField("ATTRIBUTES", attribute.name);
        }      

    return "";
}

bool Passive::setAttributeUpdate(bool value)
{
    this->attributeUpdate = value;
    return true;
}

bool Passive::updateAbilities()
{
    if (this->abilitiesName.size() > 0 && this->abilities.size() <= 0)
        for (auto& abilityName : this->abilitiesName)
        {
            Ability* ability;
            ability = SkillPack::load(abilityName);
            ability->manager = this->manager;
            ability->unit = this->unit;
            ability->subAbility = true;
            ability->available = (this->unit != nullptr);
            ability->triggerCastEvent = false;
            this->abilities.push_back(ability);
            this->manager->addAbility(*ability);
        }

    if (this->buffsName.size() > 0 && this->buffs.size() <= 0)
        for (auto& debuffNameIndex : this->buffsName)
        {
            Buff* debuffIndex = (Buff*)SkillPack::load(debuffNameIndex);
            this->buffs.push_back(debuffIndex);

            Ability* ability;
            ability = debuffIndex;

            debuffIndex->manager = this->manager;
            debuffIndex->unit = this->unit;
            debuffIndex->available = (this->unit != nullptr);
            debuffIndex->triggerCastEvent = false;

            this->manager->addAbility(*ability);
        }

    for (auto& ability : this->abilities)
    {
        ability->unit = this->unit;
        ability->updatePassives();
        ability->subAbilitiesAvailable();
    }
        

    for (auto& buff : this->buffs)
    {
        buff->unit = this->unit;
        buff->updatePassives();
    }     

    return true;
}

bool Passive::updatePassives()
{
    if (this->passivesName.size() <= 0 || !this->manager)
        return false;

    for (auto& passive : this->passives)
        passive->unit = this->unit;

    if (this->passives.size() <= 0)
        for (auto& name : this->passivesName)
        {
            Passive* passive = PassivePack::load(name);

            if (passive == nullptr)
                continue;

            passive->manager = this->manager;
            passive->unit = this->unit;
            passive->available = true;
            passive->loadLanguage();

            this->passives.push_back(passive);
            this->manager->addPassive(*passive);
        }

    for (auto& passive : this->passives)
    {
        passive->unit = this->unit;
        passive->updateAbilities();
        passive->updatePassives();
    }   

    return true;
}

bool Passive::update(float timer)
{
    if (timer >= 0.f)
    {
        this->updatePassives();

        this->updateAbilities();

        if (this->attributeUpdate)
            this->updateAttributes();

        if (this->available)
        {
            if (!this->modelSfx && this->unit)
            {
                this->modelSfx = sfxlib::add(this->manager,
                                            this->sfx,
                                            "",
                                            this->unit->model->getPosition(PositionRegion::prCenter),
                                            "",
                                            0.f,
                                            1.f,
                                            0.f,
                                            this->sfxBehind,
                                            false,
                                            this->unit,
                                            false,
                                            true,
                                            true,
                                            this->sfxPosition);

                if (this->modelSfx)
                {
                    this->modelSfx->model->fixOrigin();
                    this->modelSfx->region = SpecialEffectRegion::serCenterOrigin;
                }                       
            }     

        }
        else if (this->modelSfx)
        {
            this->modelSfx->active = false;
            this->modelSfx = nullptr;
        }
            
        if (this->unit == nullptr || !this->available)
            return false;

        if (this->cooldownTime < this->cooldownMax)
            this->cooldownTime += timer;
        else if (this->triggerCountCurrent + 1 == this->triggerCount && this->specialEffectTriggerReady == nullptr && this->specialEffectTriggerReadyTexture != "")
            this->specialEffectTriggerReady = sfxlib::add(this->manager, 
                                                          this->specialEffectTriggerReadyTexture, 
                                                          "", 
                                                          this->unit->model->getPosition(PositionRegion::prCenter), 
                                                          "", 
                                                          0.f, 
                                                          1.f, 
                                                          0.f, 
                                                          false, 
                                                          false, 
                                                          this->unit,
                                                          false);

        if (this->triggerCountCurrent < this->triggerCount && this->triggerCountCurrent > 0)
            this->cooldownTriggerTime += timer;
        if (this->cooldownTriggerTime >= this->cooldownTriggerTimeMax)
        {
            this->cooldownTriggerTime = 0.f;
            this->triggerCountCurrent = 0;
            if (this->specialEffectTriggerReady != nullptr)
                this->specialEffectTriggerReady->active = false;
            this->specialEffectTriggerReady = nullptr;
        }

        if (!this->triggered)
        {
            this->active = (this->unit->alive && !this->unit->stunned);

            if (this->unit->stunned || !this->unit->alive)
                this->triggered = true;
        }
        
        this->active = (this->withoutTakeDamage && !this->active && this->cooldownTime >= this->cooldownMax && this->unit->alive && this->available);
        this->checkRangeEvent(timer);

        if (this->autoCast && this->cooldownTime >= this->cooldownMax)
            this->trigger(UnitListenerEvent::uleStand, PassiveData{this->unit, 0, 0 });
    }

    return true;
}

bool Passive::checkRangeEvent(float timer)
{
    if (this->rangeCheckEnemy <= 0.f || this->rangeCheckCycleTimeMax <= 0.f || this->cooldownTime < this->cooldownMax || this->unit == nullptr)
        return false;

    this->rangeCheckCycleTime += timer;
    if (this->rangeCheckCycleTime < this->rangeCheckCycleTimeMax)
        return false;

    this->rangeCheckCycleTime = 0.f;

    for (auto& unitIndex : this->manager->units)
        if (unitIndex->alive && unitIndex->owner != this->unit->owner)
        {
            float distance = this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                               unitIndex->model->getPosition(PositionRegion::prCenter));

            if (distance <= this->rangeCheckEnemy)
                return this->trigger(UnitListenerEvent::uleEnemyRange, PassiveData{unitIndex, 0, distance});
        }

    return true;
}

bool Passive::loadLanguage()
{
    this->caption = this->manager->language->getField("PASSIVES", this->caption);
    this->description = this->manager->language->getField("PASSIVES", this->description) == this->description ? "" : this->manager->language->getField("PASSIVES", this->description);
    
    return true;
}

bool Passive::checkRangeTrigger()
{
    float distance = this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                       this->data.unitValue->model->getPosition(PositionRegion::prCenter));

    return (distance <= this->rangeCheckEnemy);
}

bool Passive::checkEvent(UnitListenerEvent event)
{
    if (this->rangeCheckEnemy > 0.f && this->data.unitValue)
        if (!this->checkRangeTrigger())
            return false;

    for (auto& eventIndex : this->events)
        if (event == eventIndex)
        {
            if (event == UnitListenerEvent::uleCastSkill)
                return (this->checkAbilitiesEventData(this->data.source) && this->checkBuffsWhitelist() && this->checkBuffsBlacklist());
            
            return this->checkBuffsWhitelist() && this->checkBuffsBlacklist();
        }
            

    if (event == UnitListenerEvent::uleTakeDamage && this->withoutTakeDamage)
        {
            this->cooldownTime = 0.f;
            this->active = false;
            return false;
        }

    return false;
}
bool Passive::actionRemoveWhitelistBuff()
{
    if (!this->removeWhitelistBuff || !this->data.unitValue || this->buffsWhitelistEvent.size() <= 0)
        return false;

    std::list<SkillSelectUnitSession*> listSession;

    for (auto& buffName : this->buffsWhitelistEvent)
    {

        for (auto& session : this->data.unitValue->sessions)
            if (session->parent->getName() == buffName)
                listSession.emplace_back(session);

        for (auto& session : listSession)
        {
            SkillSelectUnitSession* sessionIndex = session;
            sessionIndex->parent->removeSession(sessionIndex);
        }

        listSession.clear();
    }
    return true;
}

bool Passive::trigger(UnitListenerEvent event, PassiveData data)
{
    this->data = data;

    if (!this->available || this->unit == nullptr)
        return false;

    if (!this->checkEvent(event))
        return false;

    if ((this->cooldownTime >= this->cooldownMax) && (this->unit->alive))
    {
        this->cooldownTriggerTime = 0.f;
        this->triggerCountCurrent++;
        
        if (this->triggerCountCurrent < this->triggerCount)
            return false;

        if (this->source != this->data.source && this->source != "")
            return false;

        this->triggerCountCurrent = 0;
        this->cooldownTime = 0.f;
        this->active = false;
        this->triggered = false;

        if (this->specialEffectTriggerReady != nullptr && this->triggerCount > 1)
        {
            this->specialEffectTriggerReady->active = false;
            this->specialEffectTriggerReady = nullptr;
        }           

        this->updateAttributes();
        this->actionRemoveWhitelistBuff();

        Unit* unitPosition = this->unit;
        if (this->sfxCastPosition)
            unitPosition = nullptr;

        sfxlib::add(this->manager,
                    this->sfxCast,
                    "",
                    this->unit->model->getPosition(PositionRegion::prCenter),
                    "",
                    0.f,
                    1.f,
                    0.f,
                    this->sfxBehind,
                    false,
                    unitPosition,
                    true,
                    true,
                    true,
                    this->sfxPosition);

        if (this->unitSummon != "")
        {
            Unit* unitSummoned = new Unit(this->unitSummon,
                                          this->unit->model->getPosition(PositionRegion::prCenter),
                                          this->unit->owner,
                                          this->manager);

            this->manager->addUnit(*unitSummoned);
        }

        return true;
    }
    else
        return false;
}

bool Passive::updateAttributes()
{
    if (this->unit == nullptr)
    {
        this->attributeUpdate = false;
        return false;
    }

    if (this->manager->getLoading())
        return false;

    for (auto &attributeUnit : this->unit->stats->attributes)
        for (auto &attribute : this->attributes)
            if (attributeUnit.name == attribute.name)
            {
                attribute.value = Stats::getAttributeDirect(attributeUnit, this->unit->stats);
                for (auto &field : attribute.fields)
                    field.value = field.coefficient * attribute.value;
            }

    this->attributeUpdate = false;
    return true;
}

float Passive::getAttributesValue(std::string key, std::string attributeName)
{
    float value = 0.f;
    for (auto &attribute : this->attributes)
        if (attributeName == "" || attributeName == attribute.name)
            for (auto& field : attribute.fields)
                if (field.key == key)
                    value += field.value;
          
    return value;
}

bool Passive::checkBuffsWhitelist()
{
    if (this->buffsWhitelistEvent.size() <= 0 || !this->data.unitValue)
        return true;

    for (auto& buffName : this->buffsWhitelistEvent)
    {
        int stack = 0;

       for (auto& session : this->data.unitValue->sessions)
            if (session->parent->getName() == buffName)
            {
                if (this->buffsStack > 1 || (session->duration < session->durationMax || session->reseted))
                    stack++;
                else
                    return (session->duration < session->durationMax || session->reseted);
            }    

        if (stack >= this->buffsStack && stack > 0)
            return true;                
    }        

    return false;
}

bool Passive::checkBuffsBlacklist()
{
    if (this->buffsBlacklistEvent.size() <= 0 || !this->data.unitValue)
        return true;

    if (this->data.unitValue->sessions.size() <= 0)
        return true;

    for (auto& buffName : this->buffsBlacklistEvent)
        for (auto& session : this->data.unitValue->sessions)
            if (session->parent->getName() == buffName)
                return false; 

    return true;
}

bool Passive::checkAbilitiesEventData(std::string name)
{
    if (this->abilitiesEvent.size() <= 0)
        return true;

    for (auto& abilityName : this->abilitiesEvent)
        if (abilityName == name)
            return true;

    return false;
}