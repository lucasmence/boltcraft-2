#include "skillWeapon.hpp"
#include "../skillpack.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../library/sfxLib.hpp"
#include "../../external/SimpleCollisionDetection/Collision.h"

SkillWeapon::SkillWeapon()
{
    this->soundName = "";
    this->soundNameClash = "";
    this->sfxClash = "";
    this->durationMax = 0.2f;
    this->duration = 0.f;
    this->unitGroup.clear();
    this->triggerAbilityOnCast = false;
    this->collideAll = false;
    this->animationCast = false;
    this->clash = false;
    this->clashed = false;
    this->damage = 0.f;
    this->damageType = 0;
    this->lifesteal = 0.f;
    this->criticalChance = 0.f;

    this->particlesCast.color = sf::Color(255, 255, 255, 0);
    this->particlesCast.count = 6;
    this->particlesCast.duration = 1.f;
    this->particlesCast.size = 25;

    this->buffsNameClash.clear();
    this->buffsClash.clear();
}

SkillWeapon::~SkillWeapon()
{
    this->manager->log->append("Destroying skillWeapon...");

    this->buffsNameClash.clear();
    for (auto &debuffIndex : this->buffsClash)
        this->manager->delAbility(*debuffIndex);
    this->buffsClash.clear();
}

std::string SkillWeapon::getField(std::string fieldName)
{
    if (fieldName == "damage")
        return TextLib::floatToStringDamage(this->damage + this->getAttributesValue("damage"), 0, true, this->manager);
    if (fieldName == "damage-type")
        return TextLib::getDamageType(this->damageType, this->manager->language);
    if (fieldName == "lifesteal")
        return TextLib::floatToString(this->lifesteal + this->getAttributesValue("lifesteal"), 2);
    if (fieldName == "critical-chance")
        return TextLib::floatToString(this->criticalChance + this->getAttributesValue("critical-chance"), 0);

    return AbilityActive::getField(fieldName);
}

bool SkillWeapon::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->soundNameClash = Json::getString(jsonFile.value("sound-name-clash", ""));
    this->sfxClash = Json::getString(jsonFile.value("sfx-clash", ""));
    this->durationMax = jsonFile.value("duration", 0.2f);
    this->triggerAbilityOnCast = jsonFile.value("trigger-ability-on-cast", false);
    this->collideAll = jsonFile.value("collide-all", false);
    this->animationCast = jsonFile.value("animation-cast", false);
    this->clash = jsonFile.value("clash", false);
    this->damage = jsonFile.value("damage", 0.f);
    this->lifesteal = jsonFile.value("lifesteal", 0.f);
    this->criticalChance = jsonFile.value("critical-chance", 0.f);
    this->damageType = jsonFile.value("damage-type", 1);
    this->weapon = jsonFile.value("weapon", true);
    this->weaponDamage = jsonFile.value("weapon-damage", true);

    if (jsonFile["particles-cast"].size() > 0)
    {
        this->particlesCast.color = sf::Color(jsonFile["particles-cast"].value("red", 255),
                                              jsonFile["particles-cast"].value("green", 255),
                                              jsonFile["particles-cast"].value("blue", 255),
                                              jsonFile["particles-cast"].value("alpha", 0));
        
        this->particlesCast.count = jsonFile["particles-cast"].value("count", 6);
        this->particlesCast.duration = jsonFile["particles-cast"].value("duration", 1.0f);
        this->particlesCast.size = jsonFile["particles-cast"].value("size", 25.f);
    }

    for (int fieldIndex = 0; fieldIndex < jsonFile["buff-clash"].size(); fieldIndex++)
        this->buffsNameClash.push_back(jsonFile["buff-clash"][fieldIndex].value("value", ""));

    return true;
}

bool SkillWeapon::update(float timer)
{
    AbilityActive::update(timer);

    if (this->active)
    {      
        std::vector<bool> weaponLock = {};

        for (auto& weaponIndex : this->unit->weapons)
            if (weaponIndex.model && weaponIndex.lock)
                weaponLock.emplace_back(weaponIndex.lock);

        if (!this->triggered && this->unit->weapons.size() > 0 && weaponLock.size() <= 0)
        { 
            this->unit->clash = this->clash;
            this->clashed = false;
            this->updateBuffsClash();

            if (this->animationCast)
                this->weaponAnimationCast();

            this->triggered = true;
            this->unitGroup.clear();

            this->manager->playSound(this->soundName);
            this->duration = this->durationMax;
            this->available = false;

            int index = 0;
            for (auto& weaponIndex : this->unit->weapons)
            {
                if (weaponIndex.model)
                {
                    weaponIndex.lock = this->weaponTrigger.size() > index && this->weaponTrigger.at(index) ? true : weaponIndex.lock;

                    weaponIndex.model->generateParticles(PositionRegion::prDefault,
                                                          false,
                                                          this->particlesCast.color,
                                                          this->particlesCast.count,
                                                          this->particlesCast.duration,
                                                          this->particlesCast.size);

                }
                index++;
            }                  

            if (this->triggerAbilityOnCast)
                for (auto& ability : this->abilities)
                    ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
        }  

        this->dealDamage(timer);

        this->duration -= timer;
        this->active = this->duration > 0.f;

        if (!this->active)
        {
            this->clashed = false;
            int index = 0;
            for (auto& weaponIndex : this->unit->weapons)
            {
                if (weaponIndex.model)
                    weaponIndex.lock = this->weaponTrigger.size() > index && this->weaponTrigger.at(index) ? false : weaponIndex.lock;
                index++;
            }
            this->available = true;
        }          
    }

    return true;
}

bool SkillWeapon::dealDamage(float timer)
{
    std::vector<Model*> weapons = {};
    int index = 0;
    for (auto& weaponIndex : this->unit->weapons)
    {
        if (weaponIndex.model && (this->collideAll || (this->weaponTrigger.size() > index && this->weaponTrigger.at(index))))
            weapons.emplace_back(weaponIndex.model);

        index++;
    }

    if (weapons.size() <= 0)
        return false;

    for (auto& unit : this->manager->units)
    {  
        if (unit->alive && unit->invulnerabilityTimer <= 0.f && unit->owner != this->unit->owner)
        {
            bool targetFound = false;
            for (auto* weapon : weapons)
            {
                if (this->clash && !this->clashed && this->checkTargetClashes(weapon, unit))
                    this->generateClash(weapon, unit);
                if (Collision::PixelPerfectTestModel(*weapon, *unit->model))
                {
                    targetFound = true;
                    break;
                }    
            }

            if (targetFound)
            {
                bool collided = true;

                if (collided)
                    for (auto& idIndex : this->unitGroup)
                        if (unit->getId() == idIndex)
                        {
                            collided = false;
                            break;
                        }

                if (collided)
                {
                    this->unitGroup.push_back(unit->getId());

                    this->generateParticles(unit);
                    this->manager->shakeCameraSet(this->cameraShakeDamage);

                    Damage::dealDamage(this->manager,
                                       *unit,
                                       *this->unit,
                                       static_cast<Damage::DamageType>(this->damageType),
                                       this->lifesteal + this->getAttributesValue("lifesteal"),
                                       this->damage + this->getAttributesValue("damage"),
                                       this->efficiency,
                                       unit->model->getPosition(PositionRegion::prTop),
                                       this->unit->model->getPosition(PositionRegion::prTop),
                                       unit->getId(),
                                       this->criticalChance + this->getAttributesValue("critical-chance"),
                                       false, 
                                       "", 
                                       false, 
                                       false,
                                       this->weaponDamage);

                    for (auto& debuffIndex : this->buffs)
                        debuffIndex->addSession(unit);
                }
            }
        }         
    }

    return true;
}

bool SkillWeapon::checkTargetClashes(Model* weapon, Unit* target)
{
    for (auto& weaponIndex : this->unit->weapons)
        if (weaponIndex.model && target->clash)
            for (auto& weaponTargetIndex : target->weapons) 
                if (weaponTargetIndex.model && weaponTargetIndex.lock && Collision::PixelPerfectTestModel(*weaponIndex.model, *weaponTargetIndex.model))
                    return true;

    return false;
}

bool SkillWeapon::generateClash(Model* weapon, Unit* target)
{
    this->clashed = true;
    this->manager->playSound(this->soundNameClash);

    sf::Vector2f positionCenter = MathLib::getPoint(this->unit->model->getPosition(PositionRegion::prCenter), 
                                                    MathLib::getAngle(this->unit->model->getPosition(PositionRegion::prCenter), target->model->getPosition(PositionRegion::prCenter)),
                                                    MathLib::getDistance(this->unit->model->getPosition(PositionRegion::prCenter), target->model->getPosition(PositionRegion::prCenter)) * 0.5f);

    if (this->sfxClash != "")
        sfxlib::add(this->manager,
                    this->sfxClash,
                    "",
                    positionCenter,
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

    for (auto& debuffIndex : this->buffsClash)
        debuffIndex->addSession(target, true, nullptr, this->unit->model->getPosition(PositionRegion::prCenter));

    return true;
}

bool SkillWeapon::updateBuffsClash()
{
    if (this->buffsNameClash.size() > 0 && this->buffsClash.size() <= 0)
        for (auto& debuffNameIndex : this->buffsNameClash)
        {
            Buff* debuffIndex = (Buff*)SkillPack::load(debuffNameIndex);
            this->buffsClash.push_back(debuffIndex);

            Ability* ability;
            ability = debuffIndex;

            debuffIndex->manager = this->manager;
            debuffIndex->hotkey = this->hotkey;
            debuffIndex->unit = this->unit;
            debuffIndex->abilityParent = this;
            debuffIndex->triggerCastEvent = false;

            this->manager->addAbility(*ability);
        }
    return true;
}