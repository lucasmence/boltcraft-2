#include "ability.hpp"
#include "../library/textLib.hpp"
#include "../library/sfxLib.hpp"
#include "../library/mathLib.hpp"
#include "../library/achievements.hpp"
#include "../manager.hpp"
#include "../unit/unit.hpp"
#include "../passive/passive.hpp"
#include "../passive/passivepack.hpp"

AbilityMemoryData::AbilityMemoryData()
{
    this->target = nullptr;
}

AbilityMemoryData::~AbilityMemoryData()
{
    this->target = nullptr;
}

Ability::Ability()
{
    this->manager = nullptr;
    this->unit = nullptr;

    this->icon = "";
    this->caption = "";
    this->description = "";
    this->iconDefault = "";
    this->captionDefault = "";
    this->descriptionDefault = "";
    this->specialization = "none";
    this->animation = "";
    this->animationWeapon = "";
    this->keyword = "";
    this->animationWeapons = {};
    this->parent = nullptr;
    this->externalCall = false;
    this->memoryData = nullptr;
    this->updateTooltip = false;
    this->permanent = false;
    this->hudPassiveAfter = false;
    this->silentCast = false;
    this->loudCast = false;

    this->available = true;
    this->blocked = false;
    this->useUnit = true;
    this->active = false;
    this->triggered = true;
    this->stopMovement = true;
    this->stageAbility = false;
    this->useBonus = false;
    this->subAbility = false;
    this->attributeUpdate = true;
    this->attributeUpdateLock = false;
    this->triggerCastEvent = true;
    this->updateSubAbilities = false;
    this->castTimeShow = false;
    this->sfxCastBound = true;
    this->achievement = false;
    this->weapon = false;
    this->ignoreWeaponAnimation = false;
    this->saveOnFile = true;

    this->particles.color = sf::Color(255, 255, 255, 0);
    this->particles.count = 6;
    this->particles.duration = 1.f;
    this->particles.size = 25;

    this->hotkey = 1;
    this->stage = 0;
    this->weaponTrigger = {true};

    this->cooldownTime = 0.f;
    this->cooldownMax = 5.f;
    this->cooldownMaxBonus = 0.f;
    this->cooldownMaxDefault = 0.f;
    this->cooldownReduction = 0.f;
    this->castingTime = 0.f;
    this->castingTimeMax = 0.25f;
    this->energyCost = 0.f;
    this->energyCostDefault = 0.f;
    this->loadTimeMax = 0.f;
    this->loadTime = 0.f;
    this->sfxCastingTime = 0.f;
    this->sfxCastedTime = 0.f;
    this->energyCostReduction = 0.f;
    this->energyCostIncrease = 0.f;
    this->cameraShake = 0.f;
    this->cameraShakeDamage = 0.f;
    this->errorSoundTimer = 0.f;
    this->efficiency = 1.f;
    this->limit = -1;

    this->filename = "";
    this->sfxCasting = "";
    this->sfxCasted = "";

    this->attributes.clear();
    this->passives.clear();
    this->dialog.clear();
    this->soundNames.clear();
}

bool Ability::load(json& jsonFile)
{
    this->filename = jsonFile.value("filename", "");
    this->icon = Json::getString(jsonFile.value("icon", ""));
    this->caption = Json::getString(jsonFile.value("caption", ""));
    this->description = Json::getString(jsonFile.value("description", ""));
    this->setName(Json::getString(jsonFile.value("name", "")));
    this->cooldownMax = jsonFile.value("cooldown", 0.f);
    this->energyCost = jsonFile.value("energy-cost", 0.f);
    this->castingTimeMax = jsonFile.value("cast-time", 0.f);
    this->loadTimeMax = jsonFile.value("load-time", 0.f);
    this->cameraShake = jsonFile.value("camera-shake", 0.f);
    this->cameraShakeDamage = jsonFile.value("camera-shake-damage", 0.f);
    this->animation = Json::getString(jsonFile.value("animation", ""));
    this->animationWeapon = Json::getString(jsonFile.value("animation-weapon", ""));
    this->stopMovement = jsonFile.value("stop-movement", true);
    this->triggerCastEvent = jsonFile.value("trigger-cast-event", true);
    this->castTimeShow = jsonFile.value("cast-time-show", false);
    this->sfxCasting = Json::getString(jsonFile.value("sfx-casting", ""));
    this->sfxCasted = Json::getString(jsonFile.value("sfx-casted", ""));
    this->sfxCastingTime = jsonFile.value("sfx-casting-time", 0.f);
    this->sfxCastedTime = jsonFile.value("sfx-casted-time", 0.f);
    this->sfxCastBound = jsonFile.value("sfx-cast-bound", true);
    this->specialization = Json::getString(jsonFile.value("specialization", "none"));
    this->hudPassiveAfter = jsonFile.value("hud-passive-after", false);
    this->achievement = jsonFile.value("achievement", false);
    this->weapon = jsonFile.value("weapon", false);
    this->weaponDamage = jsonFile.value("weapon-damage", false);
    this->silentCast = jsonFile.value("silent-cast", false);
    this->loudCast = !this->silentCast ? jsonFile.value("loud-cast", false) : false;
    this->ignoreWeaponAnimation = jsonFile.value("ignore-weapon-animation", false);
    this->soundNameCast = Json::getString(jsonFile.value("sound-name-cast", ""));
    this->limit = jsonFile.value("limit", -1);
    this->keyword = jsonFile.value("keyword", "");

    this->weaponTrigger.clear();
    for (auto& element : jsonFile["weapon-trigger"])
        this->weaponTrigger.emplace_back(element);

    if (this->weaponTrigger.size() <= 0)
        this->weaponTrigger = { true };

    this->animationWeapons.clear();
    for (auto& element : jsonFile["animation-weapons"])
        this->animationWeapons.emplace_back(element.value("value", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["sound-names"].size(); fieldIndex++)
        this->soundNames.emplace_back(jsonFile["sound-names"][fieldIndex].value("value", ""));

    if (jsonFile["particles"].size() > 0)
    {
        this->particles.color = sf::Color(jsonFile["particles"].value("red", 255),
                                          jsonFile["particles"].value("green", 255),
                                          jsonFile["particles"].value("blue", 255),
                                          jsonFile["particles"].value("alpha", 0));

        this->particles.particleScaleReduction = jsonFile["particles"].value("particle-scale-reduction", 0.02f);
        this->particles.rotation = jsonFile["particles"].value("rotation", 18.f);
        this->particles.speed = jsonFile["particles"].value("speed", 3.f);
        this->particles.particleAlphaReduction = jsonFile["particles"].value("particle-alpha-reduction", 2);
        
        this->particles.count = jsonFile["particles"].value("count", 6);
        this->particles.duration = jsonFile["particles"].value("duration", 1.0f);
        this->particles.size = jsonFile["particles"].value("size", 25.f);
    }
        
    this->cooldownTime = this->cooldownMax;
    this->cooldownMaxDefault = this->cooldownMax;
    this->energyCostDefault = this->energyCost;
    this->iconDefault = this->icon;

    this->loadAttributes(jsonFile);
    this->loadAIAttributes(jsonFile);

    this->loadPassives(jsonFile);
    this->loadDialog(jsonFile);

    this->setAttributeUpdate(true);

    return true;
}

bool Ability::loadPassives(json& jsonFile)
{
    std::string group = "passives";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
        this->passivesName.emplace_back(jsonFile[group][fieldIndex].value("value", ""));

    return true;
}

bool Ability::loadDialog(json& jsonFile)
{
    std::string group = "dialog";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
        this->dialog.emplace_back(jsonFile[group][fieldIndex].value("value", ""));

    return true;
}

bool Ability::updatePassives()
{
    if (this->passivesName.size() <= 0 || !this->manager)
        return false;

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
        passive->unit = this->unit;

    return true;
}

bool Ability::loadAttributes(json& jsonFile)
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
            attributeField.limit = jsonFile[groupAttributes][attributeIndex][groupFields][fieldIndex].value("limit", 0.f);
            attributeField.value = 0.f;

            attribute.fields.emplace_back(attributeField);
        }

        this->attributes.emplace_back(attribute);
    }

    return true;
}

bool Ability::loadAIAttributes(json& jsonFile)
{
    this->aiAttributes.clear();

    std::string groupAttributes = "ai";

    for (int attributeIndex = 0; attributeIndex < jsonFile[groupAttributes].size(); attributeIndex++)
        this->aiAttributes.push_back({ Json::getString(jsonFile[groupAttributes][attributeIndex].value("name", "")), jsonFile[groupAttributes][attributeIndex].value("value", 0.f) });
    
    return true;
}

std::string Ability::getField(std::string fieldName)
{
    if (fieldName == "cooldown")
        return TextLib::floatToString(this->cooldownMax, 2);
    if (fieldName == "energy-cost")
        return TextLib::floatToString(this->getEnergyCost(), 0);
    if (fieldName == "energy-cost-decimal")
        return TextLib::floatToString(this->getEnergyCost(), 2);
    if (fieldName == "efficiency")
        return TextLib::floatToString(this->efficiency, 2);
    if (fieldName == "casting-time")
        return boost::lexical_cast<std::string>(this->castingTimeMax);
    if (fieldName == "specialization")
        return this->specialization;
    if (fieldName == "load-time")
        return TextLib::floatToString(this->loadTimeMax + this->getAttributesValue("load-time"), 2);

    this->setAttributeUpdate(true);

    return "";
}

bool Ability::setField(std::string fieldName, Data data)
{
    if (fieldName == "cooldown")
        this->cooldownMax = data.asFloat;
    if (fieldName == "energy-cost")
        this->energyCost = data.asFloat;
    if (fieldName == "casting-time")
        this->castingTimeMax = data.asFloat;

    return true;
}

bool Ability::setAttributeUpdate(bool value)
{
    this->attributeUpdate = value;
    return true;
}

float Ability::getEnergyCost()
{
    float energyCostValue = this->energyCost - this->energyCostReduction + this->energyCostIncrease + this->getAttributesValue("energy-cost");
    if (energyCostValue < 0.f)
        energyCostValue = 0.f;

    return energyCostValue;
}

bool Ability::getAvailableCastAI()
{
    if (!this->unit->intelligence->active)
        return true;

    return (this->unit->intelligence->energyCostLimit == 0.f || this->unit->intelligence->energyCostLimit >= this->getEnergyCost());
}

bool Ability::update(float timer)
{
    if (timer >= 0.f)
    {
        this->updatePassives();

        if (!this->available && this->energyCostReduction != 0.f)
            this->energyCostReduction = 0.f;

        this->errorSoundTimer = this->errorSoundTimer > 0.f ? this->errorSoundTimer - timer : 0.f;

        if (this->attributeUpdate)
            this->updateAttributes();

        if (this->cooldownTime < this->cooldownMax + this->cooldownMaxBonus)
        {
            this->cooldownTime += timer;

            if (this->unit == this->manager->hud->owner && !this->weapon && this->cooldownTime >= this->cooldownMax + this->cooldownMaxBonus && (std::find(this->unit->abilities.begin(), this->unit->abilities.end(), this) != this->unit->abilities.end()))
            {
                this->manager->playSound("hud/ability-ready");

                for (auto& skillIcon : this->manager->hud->skillIcons)
                    if (skillIcon->ability == this && !skillIcon->sfxBinded)
                    {
                        SpecialEffect* sfx = sfxlib::add(this->manager,
                                                         "interface/hud-flash",
                                                         "",
                                                         skillIcon->icon->getPosition(PositionRegion::prDefault),
                                                         "",
                                                         0.f,
                                                         1.f,
                                                         0.f,
                                                         false,
                                                         false,
                                                         nullptr,
                                                         true,
                                                         true,
                                                         true);

                        sfx->hudCanvas = true;
                        sfx->hudBinded = true;
                        skillIcon->sfxBinded = sfx;
                        
                        break;


                    }

                
            }
                
        }
        if (!this->triggered)
        {
            if (this->castingTime < this->castingTimeMax)
            {
                this->castingTime += timer;
                if (this->castTimeShow)
                    this->loadTime = this->castingTime;
            }

            this->active = (this->castingTime >= this->castingTimeMax && this->unit->alive && (!this->unit->stunned || this->unit->elite || this->subAbility));

            if (this->active && this->triggerCastEvent && !this->weapon)
                this->unit->eventListener(UnitListenerEvent::uleCastSkill, this->unit, 0, this->getEnergyCost(), this->getName());

            if ((this->unit->stunned && !this->unit->elite && !this->subAbility) || !this->unit->alive)
            {
                this->triggered = true;
                this->castingTime = this->castingTimeMax;
            }

            if (this->active)
            {
                if (this->loudCast)
                    this->unit->setInvisibility(false);

                this->manager->shakeCameraSet(this->cameraShake);

                this->createSfx(this->sfxCasted, this->sfxCastedTime);

                if (this->dialog.size() > 4)
                    this->manager->addDialogBox(this->manager->language->getField(this->dialog.at(1), this->dialog.at(2)),
                                                this->manager->language->getDialogBoxText(this->dialog.at(3), this->dialog.at(4)), this->dialog.at(0), "stand");

                if (this->limit > 0)
                    this->limit--;
                if (this->limit == 0)
                    this->available = false;
            }     
        }
    }

    if (this->castTimeShow && this->triggered && this->loadTimeMax + this->getAttributesValue("load-time") > 0.f)
    {
        this->loadTime = 0.f;
        this->loadTimeMax = 0.f;
        if (this->unit->chargingAbility == this)
            this->unit->chargingAbility = nullptr;
    }

    return true;
}

bool Ability::loadLanguage()
{
    this->caption = this->manager->language->getField("SKILLS", this->caption);
    this->description = this->manager->language->getField("SKILLS", this->description);

    if (this->captionDefault == "" && this->descriptionDefault == "")
    {
        this->captionDefault = this->caption;
        this->descriptionDefault = this->description;
    }

    return true;
}

bool Ability::cast(float &energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (!this->available || !this->unit || this->blocked)
        return false;

    bool enabled = true;
    if (this->useUnit)
        enabled = ((this->subAbility || this->unit->pause <= 0.f) && this->unit->alive);

    if (this->achievement)
    {
        this->manager->temporaryContext = this->getName();
        achievements::checkAchievements(this->manager, achievements::achievementType::atAbility);
    }
        
    if ((this->cooldownTime >= this->cooldownMax + this->cooldownMaxBonus) &&
        (energyMax >= this->getEnergyCost() && this->getAvailableCastAI()) && (enabled) && (this->unit->alive))
    {
        if (this->parent != nullptr)
            this-parent->childrenCall(this->getId());

        this->manager->playSound(this->soundNameCast);

        this->cooldownTime = 0;
        this->castingTime = 0;
        this->active = false;
        energyMax -= this->getEnergyCost();

        this->triggered = false;
        this->positionBegin = positionBegin;
        this->positionEnd = positionEnd;

        this->createSfx(this->sfxCasting, this->sfxCastingTime, this->castingTimeMax);

        this->updateAttributes();

        if (this->subAbility)
        {
            this->update(0.01f);
            return true;
        }     

        if (this->castTimeShow)
        {
            this->loadTime = 0.f;
            this->loadTimeMax = this->castingTimeMax;
            this->unit->chargingAbility = this;
        }

        if (this->useUnit)
            this->unit->pause = this->castingTimeMax;

        if (this->stopMovement)
            this->unit->movement->setMoving(false);

        if (!this->ignoreWeaponAnimation)
            this->weaponAnimationCast();

        if (this->unit == this->manager->hud->owner && !this->subAbility )
            this->manager->hud->removeQuickCooldown();

        return true;
    }
    else
    {
        if (this->unit == this->manager->hud->owner && !this->weapon && !this->subAbility && this->errorSoundTimer <= 0.f)
        {
            this->errorSoundTimer = 1.f;
            this->manager->playSound("hud/error-3");
            this->manager->hud->setQuickCooldown(this);
        }
            
        return false;
    }

}

bool Ability::weaponAnimationCast()
{
    if (this->animationWeapons.size() <= 0 && this->animationWeapon == "")
        return false;

    int index = 0;
    for (auto& weaponIndex : this->unit->weapons)
    {
        if (weaponIndex.model && this->weaponTrigger.size() > index && this->weaponTrigger.at(index))
            weaponIndex.model->playAnimation(this->animationWeapons.size() > index ? this->animationWeapons.at(index) : this->animationWeapon, this->unit->movement->getAngle(), 0.01f, true);
        index++;
    }

    return true;
}

bool Ability::updateAttributes(int chargeValue)
{
    if (this->manager->getLoading() || this->unit == nullptr || !this->attributeUpdate)
        return false;

    this->attributeUpdate = false;

    if (this->attributeUpdateLock)
        return false;

    for (auto &attributeUnit : this->unit->stats->attributes)
        for (auto &attribute : this->attributes)
            if (attributeUnit.name == attribute.name)
            {
                attribute.value = Stats::getAttributeDirect(attributeUnit, this->unit->stats);
                if (attribute.name == "CHARGED-POWER" && chargeValue >= 0)
                    attribute.value = chargeValue;
                for (auto& field : attribute.fields)
                {
                    if (field.limit > 0.f && field.limit < field.coefficient * attribute.value)
                        field.value = field.limit;
                    else
                        field.value = field.coefficient * attribute.value;
                }         
            }

    return true;
}

float Ability::getAttributesValue(std::string key, int chargeValue)
{
    float value = 0.f;

    if (chargeValue >= 0)
        this->updateAttributes(chargeValue);

    for (auto &attribute : this->attributes)
        for (auto &field : attribute.fields)
            if (field.key == key)
                value += field.value;

    if (chargeValue >= 0)
        this->updateAttributes(-1);

    return value;
}

float Ability::getAIAttributesValue(std::string key, float defaultName)
{
    for (auto& attribute : this->aiAttributes)
        if (attribute.name == key)
            return attribute.value;

    return defaultName;
}

bool Ability::getFieldChargeValue(std::string& fieldName, int& chargeValue)
{
    chargeValue = -1;
    if (fieldName.find(',') >= 0 && fieldName.find(',') <= fieldName.size())
    {
        std::vector<std::string> parameters = TextLib::getSplit(fieldName, ",");

        if (parameters.size() <= 2)
            if (parameters.at(1) == "full")
                chargeValue = 100;
            else if (parameters.at(1) == "empty")
                chargeValue = 0;

        fieldName = parameters.at(0);
    }        

    return true;
}

bool Ability::createSfx(std::string sfx, float time, float timeDefault)
{
    if (sfx == "")
        return false;

    Unit* unitBound = nullptr;
    if (this->sfxCastBound)
        unitBound = this->unit;

    float duration = time;
    if (time <= 0.f)
        duration = timeDefault;

    SpecialEffect* sfxModel  = sfxlib::add(this->manager,
                                           sfx,
                                           "",
                                           this->unit->model->getPosition(PositionRegion::prCenter),
                                           "",
                                           MathLib::getAngle(this->positionBegin, this->positionEnd),
                                           1.f,
                                           duration,
                                           false,
                                           false,
                                           unitBound,
                                           true,
                                           true, 
                                           true);
    sfxModel->deathAllowed = true;
    sfxModel->checkDeathAnimation();

    return true;
}

bool Ability::childrenCall(const long int id)
{
    this->externalCall = true;
    return true;
}

SpecialEffect* Ability::specialEffect(std::string texture, std::string sound, sf::Vector2f position, float duration, float scaleValue)
{
    SpecialEffect *specialEffect = nullptr;
    if (texture != "")
    {
        specialEffect = new SpecialEffect(this->manager);
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->load(texture, position);
        this->manager->addSpecialEffect(*specialEffect);
        specialEffect->model->sprite->setScale(scaleValue, scaleValue);
        specialEffect->model->moveCenter();
        specialEffect->limitedTime = true;
        specialEffect->timeLimitMax = duration;
    }

    if (sound != "")
        this->manager->playSound(sound);

    return specialEffect;
}

bool Ability::childObjectDestroyed(Object* object)
{
    return true;
}

bool Ability::clearMemoryData()
{
    if (this->memoryData != nullptr)
    {
        delete this->memoryData;
        this->memoryData = nullptr;
    }
    return true;
}

bool Ability::setAttributeUpdateLock(bool value)
{
    this->attributeUpdateLock = value;
    return true;
}

bool Ability::reset()
{
    return true;
}

bool Ability::subAbilitiesAvailable()
{
    return true;
}

float Ability::getRange(float defaultValue)
{
    float value = TextLib::onlyNumbers(this->getField("range"));
    if (value == 0.f)
        value = TextLib::onlyNumbers(this->getField("distance"));
    if (value == 0.f)
        value = defaultValue;
    return value;
}

bool Ability::generateParticles(Unit* target)
{
    if (this->particles.color.a > 0 && target)
        return target->model->generateParticles(PositionRegion::prCenter, 
                                                false, 
                                                this->particles.color,
                                                this->particles.count, 
                                                this->particles.duration, 
                                                this->particles.size,
                                                this->particles.particleAlphaReduction, 
                                                this->particles.particleScaleReduction, 
                                                this->particles.rotation, 
                                                this->particles.speed);

    return false;
}