#include <iostream>

#include "unit.hpp"
#include "../manager.hpp"
#include "../skill/skillpath.hpp"
#include "../skill/skillpack.hpp"
#include "../passive/passivepack.hpp"
#include "../combat/damage.hpp"
#include "../item/item.hpp"
#include "../library/searchLib.hpp"
#include "../library/mathLib.hpp"
#include "../library/playerLib.hpp"
#include "../library/sfxLib.hpp"

Unit::Unit(std::string filename, sf::Vector2f position, int const owner, Manager *manager, bool const hero, bool const starterItems)
{
    this->manager = manager;

    // The "segments" member (a head unit's tail) is only filled when the unit
    // JSON has a "segments" field. Initialize it so units without segments
    // never read garbage (previously an uninitialized segment.length could
    // make createSegments() spawn an empty-named Unit and crash the game).
    this->segment.length = 0;
    this->segment.unit = "";
    this->segment.damageReduction = 1.f;
    this->segment.position = sf::Vector2f(0.f, 0.f);

    Stats::Stats *stats = new Stats::Stats;
    this->stats = stats;

    Model *model = new Model(this->manager);
    this->model = model;

    Movement *movement = new Movement(this);
    this->movement = movement;
    this->movement->manager = manager;

    Intelligence *intelligence = new Intelligence;
    this->intelligence = intelligence;
    this->intelligence->unit = this;

    this->abilities.clear();
    this->sessions.clear();
    this->passives.clear();
    this->itemDrops.clear();

    Inventory *inventory = new Inventory(this, manager);
    this->inventory = inventory;

    this->label = nullptr;
    this->summoner = nullptr;
    this->movementAbility = nullptr;
    this->alive = true;
    this->removable = false;
    this->deathTriggered = false;
    this->starterItems = starterItems;
    this->pause = 0.f;
    this->setType(1);
    this->owner = owner;
    this->clockTimer = 0.f;
    this->temporary = false;
    this->temporaryTime = 0.f;
    this->temporaryTimeMax = 0.f;
    this->timeInteract = 0.f;
    this->timeInteractLimit = 3.f;
    this->invisibilityTimer = 0.f;
    this->invisibilityInvulnerability = 0.f;
    this->invisible = false;
    this->hiddenTimer = 0.f;
    this->invulnerabilityTimer = 0.f;
    this->etherealTimer = 0.f;
    this->hero = hero;
    this->group = 0;
    this->lastCastedAbility = -1;
    this->passivesLimit = 0;
    this->aggroPriority = 0;
    this->sleepInvulnerability = 0.f;
    this->dustFrequency = 0.7f;
    this->shadowPosition = 0.0f;
    this->dustFrequencyCurrent = 0.f;
    this->dialogPosition = sf::Vector2f(0.f, -10.f);
    this->attributePercent = 1.f;
    this->damagePercent = 1.f;
    this->foodFrequency = 0.f;
    this->foodEfficiency = 1.f;
    this->segmentDistance = 2.f;
    this->segmentSequentialDeathTimer = 0.f;
    this->segmentMarkedToDeath = 0.f;
    this->sightRadiusDefault = 600.f;
    this->saturation = 0.f;
    this->camouflage = 0.f;
    this->segmentTotalDamageCooldown = 0.f;
    this->segmentTotalDamageCooldownMax = 1.f;
    this->sliding = 0.f;
    this->slideCooldown = 0.f;
    this->periodicCheckoutsCooldownMax = 2.f;
    this->periodicCheckoutsCooldown = 0.f;
    this->camouflageDetected = false;
    this->summoned = false;
    this->summonedGroupId = "";
    this->summonedPortal = false;
    this->clash = false;
    this->hideHealthBar = false;
    this->portrait = "";
    this->lastUsedItem = "";
    this->lastPickedItem = "";
    this->animation = "";
    this->textureDust = "";
    this->origin = "";
    this->movePointRegion = sf::Vector2f(0.f, 0.f);
    this->lastMoveDirection = sf::Vector2f(0.f, 0.f);
    this->diesWithSummoner = false;
    this->sightReduced = false;
    this->applyPassives = true;
    this->elite = false;
    this->companion = false;
    this->sfxDeath = "";
    this->filename = "";
    this->itemDropName = "";
    this->weaponName = "";
    this->weaponNameCurrent = "";
    this->weaponNameCurrentSecondary = "";
    this->collisionBounds = sf::FloatRect(0.f, 0.f, 0.f, 0.f);
    this->invincible = false;
    this->hitAnimation = false;
    this->silent = false;
    this->prioritySpawn = false;
    this->foodLowInfo = false;
    this->sfxSlider = nullptr;
    this->skillTree.clear();
    this->skillTreeChoosen.clear();
    this->passiveTree.clear();
    this->passiveTreeChoosen.clear();

    this->weaponSfxDistance = 0.5f;

    sf::Color colorSourceBar(0, 255, 0, 255);
    
    if (owner != 1)
        colorSourceBar = sf::Color(255, 150, 0, 255);

    this->shadow = nullptr;

    this->healthBar = new SourceBar(this->manager, sf::Vector2f(50.f, 5.f), colorSourceBar, sf::Color(200, 200, 255, 255));
    
    this->labelled = false;
    this->general = false;
    this->originFile = filename;
    this->npc = false;
    this->ethereal = false;
    this->title = "";
    this->clockCountValue = 0.f;
    this->clockCountLimit = 0.005f;
    this->channeling = false;
    this->useDialog = false;
    this->stunned = false;
    this->dialog = nullptr;
    this->giveRewards = true;
    this->motionTrail = false;
    this->motionTrailOriginal = false;
    this->fatalDamage = false;
    this->itemDropListGenerated = false;
    this->disabled = false;
    this->snared = false;
    this->enchanted = false;
    this->sleeping = false;
    this->active = true;
    this->isSegment = false;
    this->terrainImmune = false;
    this->chargingAbility = nullptr;
    this->abilityChargeBarBackground = nullptr;
    this->abilityChargeBarPower = nullptr;
    this->sight = new Sight();
    this->light.setIntensity(0.33f);
    this->light.setColor(sf::Color(175, 125, 0, 255));
    this->weaponAbilityPrimary = nullptr;
    this->head = nullptr;
    this->segmentFront = nullptr;
    this->segments.clear();
    this->weapons.clear();
    
    this->player = playerLib::getPlayer(this->manager, this->owner);

    if (hero)
    {
        this->sight->lineLimit = 96;
        this->movement->usePath = false;
    }
        
    this->load(filename, position);
}

Unit::~Unit()
{
    if (!this->manager->globalSettings.deathParticle)
        sfxlib::add(this->manager,
                    "particles/dust-decay",
                    "",
                    this->model->getPosition(PositionRegion::prCenter),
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

    if (this->manager->hud->owner == this && this->manager->useFog)
        this->manager->removeFog();

    this->manager->log->append("Destroying unit...");

    this->alive = false;

    if (this->manager->worldMap->quest.active && !this->summoned && this->manager->hud->owner && this->owner != this->manager->hud->owner->owner)
    {
        this->manager->worldMap->quest.enemiesDefeated++;
        this->manager->worldMap->updateQuest(this->getName());
    } 

    this->manager->worldMap->addGraveyard(this);

    this->manager->log->append("Unit: Clearing dependencies.");
    this->clearSessions();
    this->clearDependencies();

    this->manager->log->append("Unit: Deleting label (if it exists).");
    if (this->labelled)
        delete this->label;
    this->manager->log->append("Unit: Deleting model.");
    delete this->model;

    if (this->shadow)
        delete this->shadow;

    if (this->sfxSlider)
        this->manager->delSpecialEffect(*this->sfxSlider);

    this->manager->log->append("Unit: Deleting bars..");
    delete this->healthBar;
    if (this->abilityChargeBarBackground != nullptr)
        delete this->abilityChargeBarBackground;
    if (this->abilityChargeBarPower != nullptr)
        delete this->abilityChargeBarPower; 
    this->manager->log->append("Unit: Deleting movement.");
    delete this->movement;
    this->manager->log->append("Unit: Deleting stats.");
    delete this->stats;
    this->manager->log->append("Unit: Deleting intelligence");
    delete this->intelligence;
    this->manager->log->append("Unit: Deleting dialog.");
    
    if (this->dialog != nullptr)
        delete this->dialog;
    
    this->manager->log->append("Unit: Deleting inventory.");
    delete this->inventory;

    this->manager->log->append("Unit: Deleting abilities, passives and missiles.");

    for (auto& weaponIndex : this->weapons)
        delete weaponIndex.model;

    this->weapons.clear();

    if (this->sight)
        delete this->sight;
    
    this->clearMissiles();

    this->deleteAbilities();
    this->deletePassives(); 

    this->itemDrops.clear();
    this->setName("none");
    this->manager->log->append("Unit: Finished.");
}

bool Unit::deleteAbilities()
{
    if (this->weaponName != "")
    {
        if (this->weaponNameCurrent != "")
        {
            Ability* ability = this->getAbilityByHotkey(0);

            if (ability != nullptr)
            {
                this->removeAbilityFromList(ability);

                if (ability != this->weaponAbilityPrimary)
                    this->manager->delAbility(*ability);
            }

            ability = nullptr;
        }

        if (this->weaponAbilityPrimary != nullptr)
        {
            this->removeAbilityFromList(this->weaponAbilityPrimary);
            this->manager->delAbility(*this->weaponAbilityPrimary);
        }
   
        this->weaponAbilityPrimary = nullptr; 

        Ability* abilityWeaponSecondary = this->getAbilityByHotkey(8);
        if (abilityWeaponSecondary)
        {
            this->removeAbilityFromList(abilityWeaponSecondary);
            this->manager->delAbility(*abilityWeaponSecondary);

            abilityWeaponSecondary = nullptr;
        }
    }

    if (this->movementAbility)
    {
        this->manager->delAbility(*this->movementAbility);
        this->movementAbility = nullptr;
    }

    for (auto& ability : this->abilities)
        this->manager->delAbility(*ability);

    this->abilities.clear();

    return true;
}

bool Unit::deletePassives()
{
    for (auto& passive : this->passives)
        this->manager->delPassive(*passive);

    this->passives.clear();

    return true;
}

bool Unit::generateItemDropList()
{
    if (this->itemDropListGenerated || this->manager->useMapSave)
        return false;

    this->itemDropListGenerated = true;
    for (auto& itemDrop : this->manager->itemDropList)
        if (this->stats->level >= itemDrop.levelMinimum && this->stats->level <= itemDrop.levelMaximum && MathLib::checkProbabilityPercentage(itemDrop.chance) &&
                (((this->summoned || this->summonedPortal) && (itemDrop.summoned)) || (!this->summoned && !this->summonedPortal)) &&
                playerLib::getPlayer(this->manager, this->owner)->type == playerType::ptCpu && this->giveRewards)
            this->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size()))); 

    if (!this->manager->getLoading())
        for (auto& itemDrop : this->manager->worldMap->itemsDrop)
            if (itemDrop.name == this->getName())
                if (MathLib::checkProbabilityPercentage(itemDrop.chance))
                    this->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));

    return true;
}

bool Unit::clearSessions()
{
    std::list<SkillSelectUnitSession*> listSession;
    listSession.clear();

    for (auto& session : this->sessions)
        listSession.emplace_back(session);     

    for (auto& session : listSession)
    {
        SkillSelectUnitSession* sessionIndex = session;
        this->sessions.remove(session);
        if (sessionIndex->target == this)
            sessionIndex->parent->removeSession(sessionIndex);
    }

    this->sessions.clear();
    listSession.clear();

    return true;
}

bool Unit::clearDependencies()
{
    for (auto& missile : this->manager->missiles)
    {
        if (missile->sfxHomingTarget && missile->unitTarget == this)
            if (missile->sfxHomingTarget->target == this)
            {
                missile->sfxHomingTarget->target = nullptr;
                missile->sfxHomingTarget->useTarget = false;
                missile->sfxHomingTarget->active = false;
                missile->sfxHomingTarget = nullptr;
                
            }

        if (missile->unitTarget == this)
            missile->unitTarget = nullptr;

        if (missile->unitOrbit == this)
            missile->unitOrbit = nullptr;
    }   

    for (auto& unit : this->manager->units)
    {
        if (unit->intelligence->target == this)
        {
            unit->intelligence->target = nullptr;
            unit->intelligence->targetDead = true;
        }

        if (unit != this && unit->summoner == this && unit->diesWithSummoner)
            unit->stats->health = -100.f;
        else if (unit != this && unit->summoner == this)
            unit->summoner = nullptr;
    }

    for (auto& sfx : this->manager->specialEffects)
    {
        if (sfx->isBeam && (sfx->unitBegin == this || sfx->unitEnd == this))
        {
            sfx->timeLimit = sfx->timeLimitMax;
            sfx->active = false;
        }

        if (sfx->target == this)
        {
            sfx->target = nullptr;
            sfx->useTarget = false;
        }
    }

    for (auto& portal : this->manager->portals)
        for (auto& unitDataIndex : portal->unitDataList)
            if (unitDataIndex.unit == this)
            {
                unitDataIndex = UnitData{ nullptr, 0.f };
                break;
            }

    for (auto& sfx : this->manager->specialEffectsBehind)
        if (sfx->target == this)
        {
            sfx->target = nullptr;
            sfx->useTarget = false;
        }

    if (this->manager->hud->unitTooltip == this)
        this->manager->hud->unitTooltip = nullptr;

    this->destroySegments();

    return true;
}

bool Unit::clearAITargets()
{
    for (auto& unit : this->manager->units)
        if (unit->intelligence->target == this)
        {
            unit->intelligence->target = nullptr;
            unit->intelligence->targetDead = true;
        }

    return true;
}

bool Unit::clearMissiles()
{
    std::list<Missile*> listMissile;
    listMissile.clear();

    for (auto& missile : this->manager->missiles)
        if (missile->ownerOriginal == this || missile->owner == this)
            listMissile.emplace_back(missile);

    for (auto& missile : listMissile)
        this->manager->delMissile(*missile);
    listMissile.clear();
        
    return true;
}

bool Unit::clearMissilesAbilityAll(Ability *ability)
{
    if (!ability)
        return false;

    this->clearMissilesAbility(ability);
    for (auto& abilityIndex : dynamic_cast<AbilityActive*>(ability)->abilities)
        this->clearMissilesAbilityAll(abilityIndex);

    return true;
}

bool Unit::clearMissilesAbility(Ability *ability)
{
    if (!ability)
        return false;

    std::list<Missile*> listMissile;
    listMissile.clear();

    for (auto& missile : this->manager->missiles)
        if (missile->abilityOwner == ability)
            listMissile.emplace_back(missile); 

    for (auto& missile : listMissile)
        this->manager->delMissile(*missile);

    listMissile.clear();

    return true;
}

bool Unit::eventListener(UnitListenerEvent eventType, Unit* unitValue, int intValue, float floatValue, std::string source)
{
    if (eventType == UnitListenerEvent::uleNone || this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    PassiveData data{unitValue, intValue, floatValue, source};

    for (auto& passive : this->getPassivesList())
        if (passive->unit == this || (passive->triggerSummonedUnits && passive->unit == this->summoner))
            passive->trigger(eventType, data);

    return true;
}

bool Unit::updateLabel(std::string caption)
{
    if (!this->labelled)
    {
        this->labelled = true;
        sf::Text *label = new sf::Text;
        this->label = label;
        this->label->setFont(*this->manager->font);
        this->label->setCharacterSize(this->manager->fontSizeTiny);
        this->label->setFillColor(sf::Color::White);
        this->label->setPosition(this->model->sprite->getPosition());
    }

    this->label->setString(TextLib::stringToWideString(caption));
    return true;
}

int Unit::getLastAvailableHotkeyAbility(int hotkey)
{
    if (hotkey > -1)
        return hotkey;

    int hotkeyFound = false;
    int hotkeyLastAbility = this->getBiggestHotkeyAbility();

    for (int index = 0; index < hotkeyLastAbility; index++)
    {
        hotkeyFound = false;
        for (auto& ability : this->abilities)
            if (ability->hotkey == index)
            {
                hotkeyFound = true;
                break;
            }
        if (!hotkeyFound)
            return index;
    }

    hotkey = hotkeyLastAbility + 1;
    
    if (hotkey == 0)
        hotkey = 1;

    if (hotkey < 0)
        hotkey = 0;

    if (hotkey > std::stoi(constant::getField(this->manager->constantList, "ABILITIES-LIMIT")))
        hotkey = -1;

    return hotkey;
        
}

bool Unit::addAbility(Ability* ability, int hotkey, bool storage, bool updateHotkey)
{
    int hotkeyValue = this->getLastAvailableHotkeyAbility(hotkey);
    if (ability == nullptr)
        return false;

    bool abilityFound = false;

    for (auto& abilityIndex : this->abilities)
        if (abilityIndex->getName() == ability->getName())
        {
            if (updateHotkey)
                abilityIndex->hotkey = hotkey;

            abilityFound = true;
            break;
        }

    if (this->hero && this->player->storage != nullptr && !storage)
        for (auto& abilityIndex : this->player->storage->listAbilities)
            if (abilityIndex->getName() == ability->getName())
            {
                abilityFound = true;
                break;
            }

    if (abilityFound || hotkeyValue < 0)
    { 
        ability->manager = this->manager;
        return false;
    }

    ability->manager = this->manager;
    ability->hotkey = hotkeyValue;
    ability->unit = this;
    ability->loadLanguage();
    ability->useBonus = (hotkey == 0);
    ability->available = true;
    ability->updateSubAbilities = true;

    this->abilities.push_back(ability);

    return true;
}

bool Unit::addPassive(Passive* passive, bool storage)
{
    if (passive == nullptr || (this->passivesLimit <= this->passives.size() && this->passivesLimit > 0 && this->manager->globalSettings.passivesLimitEnabled))
        return false;

    bool passiveFound = false;

    if (!passive->stackable)
        for (auto& passiveIndex : this->passives)
            if (passiveIndex->getName() == passive->getName())
            {
                passiveFound = true;
                break;
            }

    if (this->hero && this->player->storage != nullptr && !storage)
        for (auto& passiveIndex : this->player->storage->listPassives)
            if (passiveIndex->getName() == passive->getName())
            {
                passiveFound = true;
                break;
            }

    if (passiveFound)
    {
        passive->manager = this->manager;
        return false;
    }

    passive->manager = this->manager;
    passive->unit = this;
    passive->available = true;
    passive->loadLanguage();

    for (auto& abilityIndex : passive->abilities)
    {
        abilityIndex->unit = this;
        abilityIndex->available = true;
        abilityIndex->updateSubAbilities = true;
    }      
    for (auto& buffIndex : passive->buffs)
    {
        buffIndex->unit = this;
        buffIndex->available = true;
        buffIndex->updateSubAbilities = true;
    }

    this->passives.push_back(passive);

    return true;
}

bool Unit::loadPassive(std::string passivename, bool permanent, bool gotThisTurn)
{
    if (passivename == "")
        return false;

    Passive* passive = PassivePack::load(passivename);

    if (passive == nullptr)
        return false;

    passive->permanent = permanent;
    passive->gotThisTurn = gotThisTurn;
    if (this->addPassive(passive))
        this->manager->addPassive(*passive);
    else
        delete passive;

    return true;
}

bool Unit::loadAbility(std::string abilityname, int hotkey, bool permanent, bool updateHotkey)
{
    if (abilityname == "")
        return false;

    Ability* ability = SkillPack::load(abilityname);

    if (ability == nullptr)
        return false;
    ability->permanent = permanent;
    if (this->addAbility(ability, hotkey, false, updateHotkey))
        this->manager->addAbility(*ability);
    else
        delete ability;

    return true;
}

bool Unit::loadMovementAbility(std::string abilityname)
{
    if (abilityname == "")
        return false;

    Ability* ability = SkillPack::load(abilityname);

    if (ability == nullptr)
        return false;
    
    if (this->movementAbility)
    {
        this->manager->delAbility(*this->movementAbility);
        this->movementAbility = nullptr;
    }

    ability->manager = this->manager;
    ability->hotkey = 7;
    ability->unit = this;

    this->movementAbility = ability;
    this->manager->addAbility(*ability);

    return true;
}

bool Unit::loadPassives(json& jsonFile)
{
    std::string group = "passives";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
        this->loadPassive(jsonFile[group][fieldIndex].value("value", ""), jsonFile[group][fieldIndex].value("permanent", true));

    return jsonFile[group].size() > 0;
}

bool Unit::loadAttributes(json& jsonFile)
{
    std::string group = "attributes";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        Stats::Attribute attribute;
        attribute.reset();
        attribute.name = jsonFile[group][fieldIndex].value("name", "");
        attribute.base = jsonFile[group][fieldIndex].value("base", 0.f);
        attribute.bonus = jsonFile[group][fieldIndex].value("bonus", 0.f);
        attribute.valuePerLevel = jsonFile[group][fieldIndex].value("value-per-level", 0.f);
        this->stats->attributes.emplace_back(attribute);
    }
    return true;
}

Ability* Unit::getAbilityByHotkey(int hotkey)
{
    for (auto& ability : this->abilities)
        if (ability->hotkey == hotkey)
            return ability;

    return nullptr;
}

float Unit::getSightRadius()
{
    return this->sightRadiusDefault + this->stats->sightRadius;
}

bool Unit::addWeapon(Item* item)
{
    if (item->weapons.size() <= 0 || item->abilityWeapon == "")
        return false;

    this->removeWeapon();
    this->removeAbilityFromList(this->weaponAbilityPrimary);

    this->clash = false;

    Ability* ability = SkillPack::load(item->abilityWeapon);
    ability->manager = this->manager;
    ability->hotkey = 0; 
    ability->unit = this;
    ability->weapon = true;
    this->addAbility(ability, 0, false, true);
    this->manager->addAbility(*ability);

    if (item->abilityWeaponSecondary != "")
    {
        Ability* abilitySecondary = SkillPack::load(item->abilityWeaponSecondary);
        abilitySecondary->manager = this->manager;
        abilitySecondary->hotkey = 8;
        abilitySecondary->unit = this;
        this->addAbility(abilitySecondary, 8, false, false);
        this->manager->addAbility(*abilitySecondary);
    }

    this->weaponNameCurrent = item->abilityWeapon;
    this->weaponNameCurrentSecondary = item->abilityWeaponSecondary;

    this->weaponSfxDistance = item->weaponSfxDistance;

    for (auto& weaponSfxIndex : item->weapons)
    {
        Model* weaponModel = nullptr;
        if (weaponSfxIndex.sfx != "")
        {
            weaponModel = new Model(this->manager);
            weaponModel->load(weaponSfxIndex.sfx, sf::Vector2f(0.f, 0.f));
            weaponModel->sprite->setOrigin(weaponModel->sprite->getGlobalBounds().width / 2.f,
                                           weaponModel->sprite->getGlobalBounds().height / 2.f);
            weaponModel->sprite->setScale(weaponSfxIndex.sfxScale);
        }
        
        this->weapons.emplace_back(WeaponModel{ weaponModel, weaponSfxIndex.sfxAngle, false, weaponSfxIndex.sfxRotationValue, weaponSfxIndex.sfxFlip, false, this->movement->getAngle()});
    }

    if (this == this->manager->hud->owner)
    {
        this->manager->hud->unloadSkills();
        this->manager->hud->loadSkills(sf::Vector2f(0.f, 0.f));
    }

    return true;
}

bool Unit::updateWeapon()
{

    return true;
}


bool Unit::updateWeaponRotation(float angleInitial)
{

    for (auto& weaponIndex : this->weapons)
    {
        if (!weaponIndex.model)
            return false;

        float weaponAngle = 0.f;

        if (weaponIndex.lock)
            weaponAngle = weaponIndex.angle;
        else
        {
            if (this->manager->hud->owner != this)
                weaponAngle = angleInitial;
            else
                weaponAngle = MathLib::getAngle(this->model->getPosition(PositionRegion::prCenter), this->manager->getMousePosition());
        }

        weaponIndex.model->sprite->setPosition(this->model->getPositionWeapon(weaponAngle + weaponIndex.sfxRotationValue, this->weaponSfxDistance));

        if (weaponIndex.sfxAngle)
            weaponIndex.model->sprite->setRotation(-weaponAngle - weaponIndex.sfxRotationValue);

        if (weaponIndex.sfxFlip.x > 0 || weaponIndex.sfxFlip.y > 0)
        {
            if (weaponAngle > 90.f && weaponAngle < 270.f)
            {
                if (!weaponIndex.fliped)
                {
                    weaponIndex.fliped = true;
                    weaponIndex.model->sprite->setScale(sf::Vector2f(MathLib::alwaysPositive(weaponIndex.model->sprite->getScale().x) * weaponIndex.sfxFlip.x == 1 ? -1.f : 1.f, MathLib::alwaysPositive(weaponIndex.model->sprite->getScale().y) * weaponIndex.sfxFlip.y == 1 ? -1.f : 1.f));
                }
            }
            else
            {
                if (weaponIndex.fliped)
                {
                    weaponIndex.fliped = false;
                    weaponIndex.model->sprite->setScale(sf::Vector2f(MathLib::alwaysPositive(weaponIndex.model->sprite->getScale().x), MathLib::alwaysPositive(weaponIndex.model->sprite->getScale().y)));
                }
            }
        }

        weaponIndex.angle = weaponAngle;

        weaponIndex.model->playAnimation("stand", weaponIndex.angle, 0.01f);
    }

    return true;
}

bool Unit::removeWeapon()
{
    if (this->weaponNameCurrent == "" || !this->alive)
        return false;

    Ability* ability = this->getAbilityByHotkey(0);

    if (ability != nullptr)
    {
        this->clearMissilesAbilityAll(ability);
        this->removeAbilityFromList(ability);
    }

    if (this->weaponAbilityPrimary != nullptr)
        this->abilities.push_back(this->weaponAbilityPrimary);

    if (ability != nullptr && ability != this->weaponAbilityPrimary)
        this->manager->delAbility(*ability);

    this->weaponNameCurrent = "";

    ability = this->getAbilityByHotkey(8);

    if (ability)
    {
        this->clearMissilesAbilityAll(ability);
        this->removeAbilityFromList(ability);

        if (ability != this->weaponAbilityPrimary)
            this->manager->delAbility(*ability);

        this->weaponNameCurrentSecondary = "";

        ability = nullptr;
    }

    for (auto& weaponIndex : this->weapons)
    {
        if (weaponIndex.model)
            delete weaponIndex.model;
    }

    this->weapons.clear();

    if (this == this->manager->hud->owner)
    {
        this->manager->hud->unloadSkills();
        this->manager->hud->loadSkills(sf::Vector2f(0.f, 0.f));
    }

    return true;
}

bool Unit::removeAbilityFromList(Ability* ability)
{
    if (!ability)
        return false;

    std::vector<Ability*> abilitiesList = this->abilities;
    this->abilities.clear();

    for (auto& abilityIndex : abilitiesList)
        if (abilityIndex->hotkey != ability->hotkey)
            this->abilities.push_back(abilityIndex);

    return true;
}

bool Unit::loadStarterItems(json& jsonFile)
{
    if (!this->starterItems)
        return false;

    std::string group = "items-starter";

    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        Item* item = new Item("items/" + jsonFile[group][fieldIndex].value("value", ""),
                              this->model->getPosition(PositionRegion::prDefault),
                              this->manager);

        item->pick(this->inventory);
        item->stack = jsonFile[group][fieldIndex].value("stack", 1);

        this->manager->addItem(*item);
    }

    return jsonFile[group].size() > 0;
}

bool Unit::loadAbilities(json& jsonFile)
{
    int abilityIndex = 0;
    
    if (this->weaponName != "")
    {
        this->loadAbility(this->weaponName, 0, true);
        abilityIndex = 1;
        this->weaponAbilityPrimary = this->abilities.back();
        this->weaponAbilityPrimary->weapon = true;
    }
    
    std::string group = "abilities";

    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
        this->loadAbility(jsonFile[group][fieldIndex].value("value", ""), fieldIndex + abilityIndex, jsonFile[group][fieldIndex].value("permanent", true));

    return jsonFile[group].size() > 0;
}

bool Unit::load(std::string filename, sf::Vector2f position)
{
    json jsonFile = Json::loadFromFile("data/"+filename+".json");

    float movementSpeed = jsonFile.value("movement-speed", 0.f);
    this->movement->setMovementSpeed(movementSpeed / 100);

    this->stats->level = jsonFile.value("level", 1);

    this->filename = SearchLib::getFilename(filename + ".json");
    this->setName(Json::getString(jsonFile.value("name", "unknown-unit")));
    this->model->manager = this->manager;
    this->model->load(Json::getString(jsonFile.value("texture", "")), position);
    this->collisionBounds = sf::FloatRect(this->model->getPosition(PositionRegion::prBottom).x, 
                                          this->model->getPosition(PositionRegion::prCenter).y + this->model->sprite->getGlobalBounds().height * 0.3f,
                                          this->model->sprite->getGlobalBounds().width * 0.5f, this->model->sprite->getGlobalBounds().height * 0.2f);
    if (jsonFile.value("shadow", true))
    {
        this->shadow = new sf::CircleShape(0.f);
        this->shadow->setFillColor(sf::Color(0, 0, 0, 64));
        this->shadow->setRadius(this->model->sprite->getGlobalBounds().width * this->model->data.shadowScale);
        this->shadow->setScale(0.5f, 0.25f);
        
    }        

    this->sightRadiusDefault = jsonFile.value("sight-radius", 600.f);
    this->stats->healthMax = jsonFile.value("health", 10.f);
    this->stats->healthRegeneration = jsonFile.value("health-regeneration", 0.f);
    this->stats->energyMax = jsonFile.value("energy", 0.f);
    this->stats->energyRegeneration = jsonFile.value("energy-regeneration", 0.f);
    this->stats->shieldMax = jsonFile.value("shield", 0.f);
    this->stats->shieldRegeneration = jsonFile.value("shield-regeneration", 0.f);
    this->stats->armorPhysical = jsonFile.value("armor-physical", 0.f);
    this->stats->armorMagical = jsonFile.value("armor-magical", 0.f);
    this->stats->tenacity = jsonFile.value("tenacity", 0.f);
    this->icon = Json::getString(jsonFile.value("icon", ""));
    this->portrait = Json::getString(jsonFile.value("portrait", ""));
    this->weaponName = Json::getString(jsonFile.value("weapon", ""));
    this->npc = jsonFile.value("npc", false);
    this->ethereal = jsonFile.value("ethereal", false);
    this->terrainImmune = jsonFile.value("terrain-immune", false);
    this->title = jsonFile.value("title", "");
    this->caption = this->manager->language->getField("UNITS", jsonFile.value("caption", ""));
    this->model->sprite->setScale(jsonFile.value("scale", 1.f), jsonFile.value("scale", 1.f));
    this->healthBar->barBackground->setSize(sf::Vector2f(this->healthBar->barBackground->getSize().x * jsonFile.value("scale-bar", 1.f), this->healthBar->barBackground->getSize().y));
    this->useDialog = jsonFile.value("dialog", false);
    this->giveRewards = (jsonFile.value("give-rewards", true) && this->owner == 2);
    this->motionTrail = jsonFile.value("motion-trail", false);
    this->invincible = jsonFile.value("invincible", false);
    this->elite = jsonFile.value("elite", false);
    this->silent = jsonFile.value("silent", false);
    this->prioritySpawn = jsonFile.value("priority-spawn", false);
    this->companion = jsonFile.value("companion", false);
    this->hideHealthBar = jsonFile.value("hide-health-bar", false);
    this->motionTrailOriginal = this->motionTrail;
    this->passivesLimit = jsonFile.value("passives-limit", std::stoi(constant::getField(manager->constantList, "PASSIVES-LIMIT")));
    this->textureDust = Json::getString(jsonFile.value("texture-dust", ""));
    this->dustFrequency = jsonFile.value("dust-frequency", 0.f);
    this->shadowPosition = jsonFile.value("shadow-position", 0.f);
    this->dialogPosition = sf::Vector2f(jsonFile.value("dialog-position-x", this->dialogPosition.x), jsonFile.value("dialog-position-y", this->dialogPosition.y));
    this->movement->setAngle(jsonFile.value("rotation", 0));
    this->aggroPriority = jsonFile.value("aggro-priority", 0);
    this->segmentTotalDamageCooldownMax = jsonFile.value("segment-total-damage-cooldown", 1.f);

    if (Json::getString(jsonFile.value("movement-type", "")) == "circular")
    {
        this->movement->movementType = MovementType::mtCircular;
        this->movement->circularProperties.angle = this->movement->getAngle();
        this->movement->circularProperties.initialPosition = this->model->getPosition(PositionRegion::prDefault);
        this->movement->circularProperties.radius = jsonFile.value("movement-circular-radius", 0.f);
        this->movement->circularProperties.speed = jsonFile.value("movement-circular-speed", 0.f);
    }  

    if (jsonFile["segments"].size() >= 3)
    {
        this->segment.length = jsonFile["segments"].value("length", 0);
        this->segment.unit = Json::getString(jsonFile["segments"].value("unit", ""));
        this->segment.damageReduction = jsonFile["segments"].value("damage-reduction", 1.f);
        this->segmentDistance = jsonFile["segments"].value("distance", 2.f);
        this->segmentSequentialDeathTimer = jsonFile["segments"].value("sequential-death-timer", 0.f);
    }

    if (this->useDialog && this->dialog == nullptr)
    {
        Dialog *dialog = new Dialog(this, Json::getString(jsonFile.value("name", "unknown-unit")));
        this->dialog = dialog;
    }

    for (auto& ability : this->abilities)
        this->manager->delAbility(*ability);

    for (auto& passive : this->passives)
        this->manager->delPassive(*passive);

    json jsonFileMode = jsonFile;
    if (this->manager->globalSettings.gameMode != "" && jsonFile["mode-" + this->manager->globalSettings.gameMode].size() > 0)
        jsonFileMode = jsonFile["mode-" + this->manager->globalSettings.gameMode];

    this->loadAttributes(jsonFile);

    this->loadMovementAbility(Json::getString(jsonFile.value("movement-ability", "")));

    if (!this->loadPassives(jsonFileMode)) this->loadPassives(jsonFile);
    if (!this->loadAbilities(jsonFileMode)) this->loadAbilities(jsonFile);
    if (!this->loadStarterItems(jsonFileMode)) this->loadStarterItems(jsonFile);

    this->loadSkillTree(Json::getString(jsonFile.value("skill-tree", "")));
    this->loadPassiveTree(Json::getString(jsonFile.value("passive-tree", "")));

    this->stats->healthPerLevel = jsonFile.value("health-per-level", 0.f);
    this->stats->energyPerLevel = jsonFile.value("energy-per-level", 0.f);
    this->stats->shieldPerLevel = jsonFile.value("shield-per-level", 0.f);
    this->stats->armorPhysicalPerLevel = jsonFile.value("armor-physical-per-level", 0.f);
    this->stats->armorMagicalPerLevel = jsonFile.value("armor-magical-per-level", 0.f);
    this->stats->healthRegenerationPerLevel = jsonFile.value("health-regeneration-per-level", 0.f);
    this->stats->energyRegenerationPerLevel = jsonFile.value("energy-regeneration-per-level", 0.f);
    this->stats->shieldRegenerationPerLevel = jsonFile.value("shield-regeneration-per-level", 0.f);
    this->stats->movementSpeedPerLevel = jsonFile.value("movement-speed-per-level", 0.f);  

    if (playerLib::getPlayer(this->manager, this->owner)->type == playerType::ptHuman && this->manager->globalSettings.useRest)
        this->loadAbility(Json::getString("misc/rest"), 6, true);

    if (!(playerLib::getPlayer(this->manager, this->owner)->type == playerType::ptHuman && this->hero) && Json::getString(jsonFile.value("wanderer", "")) != "")
        this->loadPassive("units/misc/" + Json::getString(jsonFile.value("wanderer", "")), true);
        
    this->stats->health = Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats);
    this->stats->energy = Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->stats);
    this->stats->shield = Stats::getAttribute(Stats::AttributeType::atShieldMax, this->stats);

    std::string intelligenceField = jsonFileMode.value("intelligence", jsonFile.value("intelligence", "none"));

    this->intelligence->load(intelligenceField, this, this->model->getPosition(PositionRegion::prDefault));
    if (this->icon == "") this->icon = "icon/unit/unknown";

    this->movement->dimension.x = this->model->dimensions.width;
    this->movement->dimension.y = this->model->dimensions.height;

    this->hitAnimation = this->model->checkAnimationName("hit"); 

    std::vector<ItemDrop> itemDrops = {};
    for (int index = 0; index < jsonFile["item-drop"].size(); index++)
    {
        ItemDrop itemDrop;
        itemDrop.name = "";
        itemDrop.chance = jsonFile["item-drop"][index].value("chance", 100);
        itemDrop.list.clear();
        for (int dropIndex = 0; dropIndex < jsonFile["item-drop"][index]["drops"].size(); dropIndex++)
            itemDrop.list.emplace_back(jsonFile["item-drop"][index]["drops"][dropIndex].value("value", ""));
        itemDrops.emplace_back(itemDrop);
    }

    for (auto& itemDrop : itemDrops)
        if (MathLib::checkProbabilityPercentage(itemDrop.chance) && playerLib::getPlayer(this->manager, this->owner)->type == playerType::ptCpu && this->giveRewards)
            this->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));

    itemDrops.clear();


    jsonFile.clear();
    jsonFileMode.clear();

    this->createSegments();

    if (this->elite)
        this->setName("boss");

    return true;
}

bool Unit::loadPassiveTree(std::string filename)
{
    if (filename == "")
        return false;

    this->passiveTree.clear();

    json jsonFile = Json::loadFromFile("data/passive-trees/" + filename + ".json");

    std::string group = "list";
    std::string subGroup = "passives";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        std::vector<std::string> skills;
        skills.clear();

        for (int skillIndex = 0; skillIndex < jsonFile[group][fieldIndex][subGroup].size(); skillIndex++)
            skills.emplace_back(jsonFile[group][fieldIndex][subGroup][skillIndex].value("value", ""));

        this->passiveTree.emplace_back(SkillTreeItem{ jsonFile[group][fieldIndex].value("level-required", 0), jsonFile[group][fieldIndex].value("visible", true),  skills });
    }

    jsonFile.clear();
    return true;
}

bool Unit::loadSkillTree(std::string filename)
{
    if (filename == "")
        return false;

    this->skillTree.clear();

    json jsonFile = Json::loadFromFile("data/skill-trees/" + filename + ".json");

    std::string group = "list";
    std::string subGroup = "skills";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        std::vector<std::string> skills;
        skills.clear();

        for (int skillIndex = 0; skillIndex < jsonFile[group][fieldIndex][subGroup].size(); skillIndex++)
            skills.emplace_back(jsonFile[group][fieldIndex][subGroup][skillIndex].value("value", ""));

        this->skillTree.emplace_back(SkillTreeItem{ jsonFile[group][fieldIndex].value("level-required", 0), jsonFile[group][fieldIndex].value("visible", true),  skills });
    }

    jsonFile.clear();
    return true;
}

bool Unit::createSegments()
{
    if (this->segment.length <= 0)
        return false;

    this->segment.position = this->model->getPosition(PositionRegion::prCenter);
    this->model->fixOrigin();

    for (int index = 0; index < this->segment.length; index++)
    {
        sf::Vector2f position = MathLib::getPoint(this->model->getPosition(PositionRegion::prCenter), 
                                                  -this->movement->getAngle(), 
                                                  ((this->model->getDimensions().width + this->model->getDimensions().height) / 2.f) * (index + 1));

        Unit* unit = new Unit(this->segment.unit,
                              position,
                              this->owner,
                              this->manager);
        unit->isSegment = true;
        unit->head = this;
        unit->ethereal = true;
        unit->terrainImmune = true;
        unit->model->fixOrigin();
        
        this->manager->addUnit(*unit);
        this->segments.push_back(unit);

        unit->segment.position = position;
    }
    
    return true;
}

bool Unit::destroySegments()
{
    int index = 0;
    for (auto& unitIndex : this->segments)
    {
        unitIndex->head = nullptr;
        unitIndex->stats->health = this->segmentSequentialDeathTimer > 0.f ? unitIndex->stats->health : 0.f;
        unitIndex->segmentMarkedToDeath = this->segmentSequentialDeathTimer > 0.f ? this->segmentSequentialDeathTimer * index + 1 : 0.f;
        index++;
    }
        
    this->segments.clear();

    return true;
}


bool Unit::updateSegments(float timer)
{
    if (this->segments.size() > 0)
    {
        sf::Vector2f lastPosition = this->segment.position;
        this->segment.position = this->model->getPosition(PositionRegion::prDefault);

        for (auto unitIndex : this->segments)
        { 
            unitIndex->model->fixOrigin();
            sf::Vector2f lastPositionBackup = unitIndex->model->getPosition(PositionRegion::prDefault);
            float angleSegment = MathLib::getAngle(lastPositionBackup, lastPosition);
            lastPosition = MathLib::getPoint(lastPosition, 
                                             MathLib::getAngle(lastPosition, unitIndex->model->getPosition(PositionRegion::prDefault)), 
                                             ((this->model->getDimensions().width + this->model->getDimensions().height) / this->segmentDistance) * (index + 1));
            unitIndex->model->sprite->setPosition(lastPosition);
            lastPosition = unitIndex->segment.position;
            unitIndex->segment.position = lastPositionBackup;
            unitIndex->model->sprite->setRotation(-angleSegment);
        }                   
    }
    return true;
}

bool Unit::kill()
{
    if (this->alive)
    {
        this->fatalDamage = true;
        this->stats->health = 0.f;
        this->alive = false;
        this->channeling = false;
        this->invisibilityTimer = 0.f;
        this->invisibilityInvulnerability = 0.f;
        this->camouflage = 0.f;
        this->hiddenTimer = 0.f;
        this->invulnerabilityTimer = 0.f;
        this->etherealTimer = 0.f;
        this->invisible = false;

        for (auto& itemDropName : this->itemDrops)
        {
            if (itemDropName == "")
                continue;

            Item* item = new Item("items/" + itemDropName,
                                  this->model->getPosition(PositionRegion::prCenter),
                                  this->manager);

            item->setBounce();
            item->naturalSpawn = true;
            this->manager->addItem(*item);
        }
    }

    return true;
}

sf::Vector2f Unit::getMousePosition()
{
    sf::Vector2f position = this->model->getPosition(PositionRegion::prCenter);

    if (this->intelligence->active && this->intelligence->target)
        position = this->intelligence->target->model->getPosition(PositionRegion::prCenter);
    else if (this->hero && this->player->type == playerType::ptHuman)
        position = this->manager->getMousePosition();

    return position;
}

bool Unit::inMousePress(sf::Vector2f position, int button)
{
    if (this->pause > 0.f || this->enchanted || this->sleeping || this->hiddenTimer > 0.f || !this->player->canControl)
        return false;

    if (button == 9 && playerLib::getPlayer(this->manager, this->owner)->control->controlMode == ControlMode::cmDefault && !this->snared)
    {
        this->channeling = false;
        this->movePointControl(position);

        if (this->manager->clickInterval == 0.f)
        {
            SpecialEffect* click = new SpecialEffect(this->manager);
            click->load("interface/click", position);
            click->model->moveCenter();
            click->limitedTime = true;
            this->manager->addSpecialEffect(*click);

            this->manager->clickInterval = click->model->getAnimationTime();
        }
    }

    if (this->getNearestDialog(position))
        return true;

    if (this->disabled)
        return true;

    bool abilityFound = false;
    for (auto& ability : this->abilities)
    {
        if (ability->hotkey == button && !abilityFound && (!this->chargingAbility || this->chargingAbility == ability))
        {
            abilityFound = true;
            this->channeling = false;
            if (ability->cast(this->stats->energy, this->model->getPosition(PositionRegion::prCenter), position))
            {
                this->player->statistics.spellsCast++;
                this->lastCastedAbility = ability->hotkey;
                if (!ability->silentCast)
                    this->setInvisibility(false);
                this->movement->updateAngle(this->model->sprite->getPosition(), position);
                this->model->playAnimation(ability->animation, this->movement->getAngle(), 0.01f);
                this->manager->updateTrigger(0.01f, EventTriggered::etgUnitCastAbility, this->getId());

                if (this->player->control->hotkeyPressed == -1)
                    this->player->control->hotkeyPressed = ability->hotkey;
                if (this->player->control->hotkeyPressedMouse == -1)
                    this->player->control->hotkeyPressedMouse = ability->hotkey;

                this->unitShadowMove(position, button);
            }
        }
    }

    return true;
}

bool Unit::onMousePress(sf::Vector2f position, int button)
{
    return this->inMousePress(position, button);
}

bool Unit::updateJoystickMovement()
{
    if (this->pause > 0.f || !this->hero || this->snared || this->enchanted || this->sleeping)
        return false;

    Control* control = playerLib::getPlayer(this->manager, this->owner)->control;

    if (control->controlMode != ControlMode::cmJoystick)
        return false;

    sf::Vector2f movePoint(0.f, 0.f);
    float distance = 50.f;

    if (control->movementJoystick.up)
        movePoint.y = -distance;
    else if (control->movementJoystick.down)
        movePoint.y = distance;

    if (control->movementJoystick.left)
        movePoint.x = -distance;
    else if (control->movementJoystick.right)
        movePoint.x = distance;

    if (movePoint.x == 0.f && movePoint.y == 0.f)
        return false;

    this->channeling = false;

    this->movePointControl(sf::Vector2f(this->model->getPosition(PositionRegion::prCenter).x + movePoint.x,
                                        this->model->getPosition(PositionRegion::prCenter).y + movePoint.y));

    return true;
}

bool Unit::unitShadowMove(sf::Vector2f position, int key)
{
    if (this->summoned || this->intelligence->namedata == "shadow")
        return false;

    for (auto& unit : this->manager->units)
        if (unit->intelligence->namedata == "shadow" && unit->summoner == this)
            unit->onKeyPress(position, key);

    return true;
}

Ability* Unit::getLastCastedAbility()
{
    for (auto& ability : this->abilities)
        if (ability->hotkey == this->lastCastedAbility)
            return ability;

    return nullptr;
}

std::list<Passive*> Unit::getPassivesList()
{

    std::list<Item*> itemList = {};
    itemList.insert(itemList.end(), this->inventory->items.begin(), this->inventory->items.end());

    if (this->summoner)
        itemList.insert(itemList.end(), this->summoner->inventory->items.begin(), this->summoner->inventory->items.end());

    std::list<Passive*> passiveList = {};
    passiveList.insert(passiveList.end(), this->passives.begin(), this->passives.end());

    if (this->summoner && this->applyPassives)
        passiveList.insert(passiveList.end(), this->summoner->passives.begin(), this->summoner->passives.end());

    for (auto& item : itemList)
        passiveList.insert(passiveList.end(), item->passives.begin(), item->passives.end());

    for (auto& ability : this->abilities)
        if (typeid(*ability) == typeid(SkillMulticast))
        {
            passiveList.insert(passiveList.end(), ability->passives.begin(), ability->passives.end());

            std::vector<Ability*> abilityList = dynamic_cast<SkillMulticast*>(ability)->abilities;

            for (auto& subAbility : abilityList)
                passiveList.insert(passiveList.end(), subAbility->passives.begin(), subAbility->passives.end());
        }     
        else
            passiveList.insert(passiveList.end(), ability->passives.begin(), ability->passives.end());

    for (auto& passive : this->passives)
        passiveList.insert(passiveList.end(), passive->passives.begin(), passive->passives.end());

    return passiveList;
}

bool Unit::inKeyPress(sf::Vector2f position, int key)
{
    if (this->pause <= 0.f && !this->disabled && !this->enchanted && !this->sleeping && this->hiddenTimer <= 0.f && this->player->canControl)
    {
        bool abilityFound = false;

        std::vector<Ability*> listAbilities = {};
        if (this->movementAbility) 
            listAbilities.emplace_back(this->movementAbility);
        listAbilities.insert(listAbilities.end(), this->abilities.begin(), this->abilities.end());

        for (auto& ability : listAbilities)
        {
            if (ability->hotkey == key && !abilityFound && (!this->chargingAbility || this->chargingAbility == ability))
            {
                abilityFound = true;
                this->channeling = false;
                if (ability->cast(this->stats->energy, this->model->getPosition(PositionRegion::prCenter), position))
                {
                    this->player->statistics.spellsCast++;
                    this->lastCastedAbility = ability->hotkey;
                    this->setInvisibility(false);
                    this->model->playAnimation(ability->animation, this->movement->getAngle(), 0.01f);
                    this->manager->updateTrigger(0.01f, EventTriggered::etgUnitCastAbility, this->getId());
                    if (this->player->control->hotkeyPressed == -1)
                        this->player->control->hotkeyPressed = ability->hotkey;

                    this->unitShadowMove(position, key);
                }

                break;
            }
        }

        if (!abilityFound)
        {
            std::list<Item*> itemMemory;
            itemMemory.clear();

            for (auto& item : this->inventory->items)
                if (item->useAbility)
                    if (item->ability->hotkey == key && item->adrenalineCost <= item->adrenalineValue && !abilityFound)
                    {
                        abilityFound = true;
                        this->channeling = false;
                        if (item->ability->cast(this->stats->energy, this->model->getPosition(PositionRegion::prCenter), position))
                        {
                            item->adrenalineValue = 0;
                            this->player->statistics.itemsUsed++;
                            this->lastUsedItem = item->getName();
                            this->setInvisibility(false);
                            this->movement->updateAngle(this->model->sprite->getPosition(), position);
                            std::string animation = "attack";
                            if (item->ability->animation != "")
                                animation = item->ability->animation;
                            this->model->playAnimation(animation, this->movement->getAngle(), 0.01f, this->getId());
                            this->manager->updateTrigger(0.01f, EventTriggered::etgUnitUseItem, this->getId());
                            itemMemory.push_back(item);
                            if (this->player->control->hotkeyPressed == -1)
                                this->player->control->hotkeyPressed = item->ability->hotkey;
                        }
                        break;
                    }

            for (auto& item : itemMemory)
                item->checkItemAbility();
        }

    }
    return true;
}

bool Unit::onKeyPress(sf::Vector2f position, int key)
{
    return this->inKeyPress(position, key);
}

bool Unit::updateCollision()
{
    this->collisionBounds = sf::FloatRect(this->model->getPosition(PositionRegion::prDefault).x + this->collisionBounds.width * 0.5f,
                                          this->model->getPosition(PositionRegion::prCenter).y + this->model->sprite->getGlobalBounds().height * 0.3f,
                                          this->collisionBounds.width, this->collisionBounds.height);
    return true;
}

bool Unit::updateFood(float timer)
{
    if (!this->manager->globalSettings.food || this->manager->currentGameEvent != CurrentGameEvent::cgeStage || this->manager->checkDialogBox())
        return false;

    if (this->hero)
        this->saturation = this->saturation > 0.f ? this->saturation - timer : 0.f;

    if (this->saturation > 0.f)
        return false;

    this->foodFrequency += timer;

    if (this->foodFrequency < 1.f)
        return false;
    else
        this->foodFrequency = 0.f;

    if (Stats::getAttribute(Stats::AttributeType::atFood, this->stats) > 0.f)
    {
        this->stats->regenerationEnabled = true;
        Stats::addOrSetAttribute(Stats::AttributeType::atFood, this->stats, -this->manager->foodConsumptionPerSecond * this->foodEfficiency);
    }    
    else
    { 
        this->stats->regenerationEnabled = false;
        if (this->manager->starvationHealthMaxLimit < 1.f && Stats::getAttribute(Stats::AttributeType::atHealth, this->stats) > Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats) * this->manager->starvationHealthMaxLimit)
            Stats::addOrSetAttribute(Stats::AttributeType::atHealth, this->stats, -(Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats) * this->manager->starvationDamagePerSecond));
    }
        
    return true;
}

bool Unit::updateDust(float timer) 
{
    if ((this->textureDust == "" && !this->manager->globalSettings.deathParticle) || this->dustFrequency <= 0.f)
        return false;

    this->dustFrequencyCurrent += timer;

    if (this->dustFrequencyCurrent >= this->dustFrequency)
    {
        this->dustFrequencyCurrent = 0.f;

        if (this->manager->globalSettings.deathParticle)
            this->model->generateParticles(PositionRegion::prBottom, false, sf::Color(MathLib::getRandomNumber(75, 100), MathLib::getRandomNumber(75, 100), 0, MathLib::getRandomNumber(100, 150)), 5, 2.0f, 30.f);
        if (this->textureDust != "")
        {
            SpecialEffect* sfx = sfxlib::add(this->manager,
                                             this->textureDust,
                                             "",
                                             this->model->getPosition(PositionRegion::prBottom),
                                             "stand",
                                             0.f,
                                             this->model->sprite->getScale().x,
                                             0.f,
                                             true);

            if (sfx == nullptr)
                return false;

            sfx->limitedTime = true;
            sfx->model->fixOrigin();
            sfx->model->sprite->setRotation(-this->movement->getAngle());
        }
        
    }

    return true;
}

bool Unit::updateBuffs()
{
    for (auto& session : this->sessions)
        session->updateAffectedList = true;

    return true;
}

bool Unit::updateChargedSkill()
{
     if (!this->chargingAbility || this->manager->hud->owner == this)
        return false;
    if (this->chargingAbility->loadTimeMax <= 0.f)
        return false;

    if (!this->abilityChargeBarBackground)
    {
        this->abilityChargeBarBackground = new sf::RectangleShape(sf::Vector2f(this->model->sprite->getGlobalBounds().width, 6.f));
        this->abilityChargeBarBackground->setFillColor(sf::Color(50, 50, 100, 185));
    }

    if (!this->abilityChargeBarPower)
    {
        this->abilityChargeBarPower = new sf::RectangleShape(sf::Vector2f(this->model->sprite->getGlobalBounds().width, 6.f));
        this->abilityChargeBarPower->setFillColor(sf::Color(255, 0, 0, 255));
    }

    this->abilityChargeBarPower->setSize(sf::Vector2f(this->chargingAbility->loadTime / this->chargingAbility->loadTimeMax * this->abilityChargeBarBackground->getSize().x, 
                                                      this->abilityChargeBarPower->getSize().y));

    return true;
}

bool Unit::update(float timer)
{
    if (timer >= 0.f)
    {
        
        if (this->manager->currentGameEvent == CurrentGameEvent::cgeCinematic)
            this->pause += timer;

        this->timeInteract += timer;
        if (this->timeInteractLimit < this->timeInteract)
            this->timeInteract = timeInteractLimit;

        if (this->periodicCheckoutsCooldown >= this->periodicCheckoutsCooldownMax)
            this->periodicCheckouts(timer);
        else
            this->periodicCheckoutsCooldown += timer;
 
        this->clockCountValue = 0.f;
        this->movement->pathBlockCooldown = this->movement->pathBlockCooldown > 0.f ? this->movement->pathBlockCooldown - timer : 0.f;
        this->movement->pathfindingCooldown = this->movement->pathfindingCooldown > 0.f ? this->movement->pathfindingCooldown - timer : 0.f;

        bool forcedAnimation = false;
        if (this->animation == "")
            this->animation = "stand";
        std::string animationName = this->animation;
        if (this->alive)
        {                     
            if (this == this->manager->hud->owner)
            {
                this->manager->hud->foodIcon->sprite->setColor(sf::Color(255,255,255,255));

                if (this->hiddenTimer > 0.f)
                    this->manager->generateFog(0.f, sf::Color(150, 0, 255, 200));
                else if (this->sleeping)
                    this->manager->generateFog(100.f);
                else if (this->stats->health <= (Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats) * 0.25f) && !this->sightReduced)
                    this->manager->generateFog(0.f, sf::Color(255, 0, 0, 101));
                else if (this->manager->globalSettings.food && this->stats->food <= (Stats::getAttribute(Stats::AttributeType::atFoodMax, this->stats) * 0.15f) && !this->sightReduced)
                {
                    this->manager->hud->foodIcon->sprite->setColor(sf::Color(255, 50, 50, 255));
                    this->manager->generateFog(0.f, sf::Color(150, 75, 0, 160));
                    
                    if (!this->foodLowInfo)
                        Damage::addFloatingText(this->manager,
                                                constant::getField(this->manager->constantList, "FOOD-LOW-INFO", "HUD"),
                                                this->model->getPosition(PositionRegion::prCenter),
                                                FloatingTextType::fttDialog,
                                                this->owner);  

                    this->foodLowInfo = true;
                }             
                else
                {
                    this->foodLowInfo = false;

                    if (this->manager->candleFog)
                        if (this->manager->candleFog->getAreaColor() == sf::Color(255, 0, 0, 101) || this->manager->candleFog->getAreaColor() == sf::Color(150, 75, 0, 160))
                            this->manager->removeFog();
                }     
            }

            if (this->isSegment)
            {
                this->segmentTotalDamageCooldown = this->segmentTotalDamageCooldown > 0.f ? this->segmentTotalDamageCooldown - timer : 0.f;
                
                if (!this->head && this->segmentMarkedToDeath > 0.f)
                {
                    this->segmentMarkedToDeath -= timer;
                    this->stats->health = this->segmentMarkedToDeath <= 0.f ? 0.f : this->stats->health;
                }     
            }

            if (this->sleepInvulnerability > 0.f)
                this->sleepInvulnerability -= timer;

            this->active = this->hiddenTimer <= 0.f && !this->sleeping && this->pause <= 0.f && !this->disabled;
            if (!this->active && this->chargingAbility && !this->chargingAbility->castTimeShow)
            {
                this->chargingAbility->active = false;
                this->chargingAbility->reset();
                this->player->control->hotkeyPressed = -1;
                this->chargingAbility = nullptr;
            }

            this->updateChargedSkill();

            this->fatalDamage = false;
            this->generateItemDropList();
            this->updateJoystickMovement();

            if (this->stats->shield > 0.f && this->stats->shieldMax <= 0.f)
                this->stats->shield = 0.f;

            if (!this->labelled && this->title != "")
                this->updateLabel(this->title); 

            if (this->temporary && this->temporaryTimeMax > 0.f && this->manager->currentGameEvent == CurrentGameEvent::cgeStage)
            {
                this->temporaryTime += timer;
                if (temporaryTime >= temporaryTimeMax)
                    this->stats->health = 0.f;

            }
            
            this->healthBar->update(timer, sf::Vector2f(this->model->sprite->getPosition().x, this->model->sprite->getPosition().y - 10.f), 
                                    Stats::getAttribute(Stats::AttributeType::atHealth, this->stats), 
                                    Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats), 
                                    Stats::getAttribute(Stats::AttributeType::atShield, this->stats));

            if (this->healthBar->barBackground->getSize().x < this->model->sprite->getGlobalBounds().width)
                this->healthBar->barBackground->setSize(sf::Vector2f(this->model->sprite->getGlobalBounds().width, this->healthBar->barBackground->getSize().y));

            if (this->labelled)
                if (this->npc)
                    this->label->setPosition(sf::Vector2f(this->model->sprite->getPosition().x +
                        this->model->getDimensions().width / 2.f -
                        this->label->getGlobalBounds().width / 2.f,
                        this->model->sprite->getPosition().y - 10.f));
                else
                    this->label->setPosition(sf::Vector2f(this->healthBar->barBackground->getPosition().x +
                        this->healthBar->barBackground->getGlobalBounds().width / 2.f -
                        this->label->getGlobalBounds().width / 2.f,
                        this->healthBar->barBackground->getPosition().y - 20.f));


            if (this->movement->getMoving())
                animationName = "walk";
            if (this->chargingAbility)
                if (this->chargingAbility->animation != "" && this->chargingAbility->animation != "none")
                    animationName = this->chargingAbility->animation;

            if (this->pause <= 0.f)
            {
                this->stunned = false;
    
                sf::Vector2f initialPosition = this->model->getPosition(PositionRegion::prDefault);
             
                this->movement->moveLoop(this->model->sprite);

                if (this->movement->getMoving())
                    this->updateSegments(timer);

                if (this->camouflage > 0.f)
                {
                    this->camouflage -= timer;

                    if (this->camouflageDetected)
                        this->camouflageDetected = this->camouflage > 0.f;
                }
    
                this->clockTimer += timer;
                if (this->clockTimer >= 1.f && this->stats->regenerationEnabled)
                {
                    this->stats->health += Stats::getAttribute(Stats::AttributeType::atHealthRegeneration, this->stats);
                    this->stats->energy += Stats::getAttribute(Stats::AttributeType::atEnergyRegeneration, this->stats);
                    if (Stats::getAttribute(Stats::AttributeType::atShieldMax, this->stats) > 0.f)
                    {
                        this->stats->shield += Stats::getAttribute(Stats::AttributeType::atShieldRegeneration, this->stats);
                        Stats::updateShield(this->stats);
                    }
                        
                    this->clockTimer = 0.f;
                }
                if (this->hero)
                {
                    this->player->statistics.distanceTravelled += ((this->movement->getMovementSpeedTotal() / 100.f) / timer);
                    
                    if (this->manager->globalSettings.fog)
                        this->light.setPosition(this->model->getPosition(PositionRegion::prCenter));
                }
                    
            }
            else
                this->pause -= timer;

            this->updateWeaponRotation(this->movement->getAngleUnit());  

            this->updateInvisibility(timer);

            if (this->stats->health > Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats))
                this->stats->health = Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats);

            if (this->stats->energy > Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->stats))
                this->stats->energy = Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->stats);

            if (this->stats->health <= 0.f)
                this->kill();

            if (!this->hero)
            {
                this->intelligence->update(*manager, timer);
                if (this->intelligence->moveAttack)
                    this->seekEnemies();
            }
            else 
            {
                this->updateFood(timer);
                this->intelligence->active = false;
                bool stillSliding = this->sliding > 0.f;
                this->sliding = this->sliding > 0.f ? this->sliding - timer : 0.f;
                this->slideCooldown = this->sliding <= 0.f && stillSliding ? this->manager->slideCooldown : (this->slideCooldown > 0.f ? this->slideCooldown - timer : 0.f);
                this->stunned = this->sliding <= 0.f && stillSliding ? false : this->stunned;
            }
                

            this->checkDialogInteraction();

            if (animationName == "walk")
                this->updateDust(timer);  
        }
        else
        {
            
            if (this->sfxDeath == "")
            {
                animationName = "death";
                forcedAnimation = true;
                this->model->playAnimation(animationName, this->movement->getAngle(), timer, forcedAnimation);
            }
            else
                sfxlib::add(this->manager,
                            this->sfxDeath,
                            "",
                            this->model->getPosition(PositionRegion::prCenter),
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

            if (this->model->checkAnimationName("death") && this->sfxDeath == "")
                this->removable = (this->model->currentAnimation->finished);
            else
                this->removable = true;     

            if (!this->deathTriggered)
            {
                if (this->manager->globalSettings.deathParticle)
                {
                    if (this->model->colorCurrent.a <= 0)
                        this->model->colorChangeTrigger(sf::Color(255, 255, 255, 255));

                    this->model->generateParticles();
                }

                this->clearSessions();
                this->clearMissiles();
                this->clearDependencies();
                this->deathTriggered = true;
                if (this->giveRewards)
                {
                    Damage::shareExperience(this->manager, this->stats->level, this->owner);
                    Damage::shareGold(this->manager, this->stats->level, this->owner, this->model->getPosition(PositionRegion::prCenter));
                }
            }
        }

        this->model->data.motionTrail = (this->motionTrail && this->hiddenTimer == 0.f);
        this->model->playAnimation(animationName, this->movement->getAngleUnit(), timer, forcedAnimation);

        if (this->shadow)
            this->shadow->setPosition(sf::Vector2f(this->model->getPosition(PositionRegion::prDefault).x + this->model->sprite->getGlobalBounds().height * (0.22f + this->shadowPosition),
                                                   this->model->getPosition(PositionRegion::prDefault).y + this->model->sprite->getGlobalBounds().height * 0.8f));
    }
    return true;
}

bool Unit::setSegment(bool value)
{
    this->isSegment = value;
    
    if (this->isSegment)
    {
        this->ethereal = true;
        this->terrainImmune = true;
    }

    return true;
}

bool Unit::movePoint(sf::Vector2f position, float speedFactor)
{
    if (this->pause <= 0.f && !this->snared)
    {
        this->movement->setPoint(this->model->sprite, position, speedFactor);
        if (this->movement->movementType == MovementType::mtCircular)
            this->movement->circularProperties.initialPosition = MathLib::getPoint(this->movement->circularProperties.initialPosition, this->movement->getAngle(), this->movement->getMovementSpeed());     
    }
        
    return true;
}

bool Unit::movePointControl(sf::Vector2f position)
{
    this->movement->setPoint(this->model->sprite, position);
    if (this->movement->movementType == MovementType::mtCircular)
        this->movement->circularProperties.initialPosition = MathLib::getPoint(this->movement->circularProperties.initialPosition, this->movement->getAngle(), this->movement->getMovementSpeed());
        
    return true;
}

bool Unit::reset()
{
    this->stats->health = Stats::getAttribute(Stats::AttributeType::atHealthMax, this->stats);
    this->stats->energy = Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->stats);
    this->stats->food = Stats::getAttribute(Stats::AttributeType::atFoodMax, this->stats);
    
    for (auto &ability : this->abilities)
        ability->cooldownTime = ability->cooldownMax;

    for (auto &item : this->inventory->items)
        if (item->ability)
            item->ability->cooldownTime = item->ability->cooldownMax;

    return true;
}

bool Unit::setMotionTrail()
{
    this->motionTrail = true;
    this->model->motionTrailInitialTimer = 0.f;
    return true;
}

bool Unit::resetMotionTrail()
{
    this->motionTrail = this->motionTrailOriginal;
    return true;
}

bool Unit::breakSleep()
{
    if (this->sleepInvulnerability > 0.f || !this->sleeping)
        return false;

    this->sleeping = false;
    if (this == this->manager->hud->owner)
        this->manager->removeFog();

    return true;
}

bool Unit::triggerSleep()
{
    if (this->sleeping)
        return false;

    this->sleepInvulnerability = 0.5f;
    this->sleeping = true;
    this->movement->setMoving(false);
    this->movement->clearPathNode();

    return true;
}

bool Unit::eventAttacked(Unit &unit)
{
    this->channeling = false;
    this->breakSleep();

    if (!this->hero)
        this->intelligence->lockTarget(unit);

    for (auto &unitIndex : manager->units)
    {
        float minRange = this->intelligence->minRange;
        if (unitIndex->intelligence->targetFollow == this)
            minRange = unitIndex->intelligence->maxRange;

        if (unitIndex->getId() != this->getId() && this->owner == unitIndex->owner &&
            !unitIndex->hero && unitIndex->alive &&
            (!unitIndex->intelligence->triggered || unitIndex->intelligence->targetFollow == this) &&
            this->movement->getDistance(this->model->getPosition(PositionRegion::prCenter),
                                       unitIndex->model->getPosition(PositionRegion::prCenter)) <= minRange)
            {
                bool targetSighted = unitIndex->sight->targetSighted(this, unitIndex->model->getPosition(PositionRegion::prSight));
                if (targetSighted)
                    unitIndex->intelligence->lockTarget(unit);
            }
            
    }

    return true;
}

bool Unit::seekEnemies()
{
    if (!this->intelligence->triggered && this->intelligence->active)
    {
        bool unitFound = false;
        for (auto &unitIndex : manager->units)
            if (unitIndex->hiddenTimer <= 0.f && !unitIndex->invisible && unitIndex->getId() != this->getId() && this->owner != unitIndex->owner && unitIndex->alive &&
                this->movement->getDistance(this->model->getPosition(PositionRegion::prCenter),
                                            unitIndex->model->getPosition(PositionRegion::prCenter)) <= this->intelligence->minRange &&
                !unitFound)
            {
                unitFound = true;
                this->intelligence->lockTarget(*unitIndex);
            }
    }

    return true;
}

bool Unit::interact()
{
    if (this->timeInteract >= this->timeInteractLimit && !this->summoned)
    {
        this->timeInteract = 0.f;
        bool unitFound = false;
        for (auto &unitIndex : manager->units)
            if (unitIndex->getId() != this->getId() && unitIndex->npc && unitIndex->alive && unitIndex->useDialog &&
                this->movement->getDistance(this->model->getPosition(PositionRegion::prCenter),
                                            unitIndex->model->getPosition(PositionRegion::prCenter)) <= 150.f &&
                !unitFound)
            {
                unitFound = true;
                unitIndex->dialog->showMessage("INTERACT", -1);
            }
    }
    return true;
}

bool Unit::checkPassives(std::string name)
{
    for (auto& passiveIndex : this->passives)
        if (passiveIndex->getName() == name)
            return true;

    for (auto& passiveIndex : this->player->storage->listPassives)
        if (passiveIndex->getName() == name)
            return true;

    return false;
}

bool Unit::checkDialogInteraction()
{
    return false; //disabled

    if (this->useDialog && !this->summoned)
    {
        if (this->dialog->encounter)
        {
            bool unitFound = false;
            for (auto &unitIndex : manager->units)
                if (unitIndex->getId() != this->getId() && unitIndex->hero && unitIndex->alive &&
                    this->movement->getDistance(this->model->getPosition(PositionRegion::prCenter),
                                                unitIndex->model->getPosition(PositionRegion::prCenter)) <= 150.f &&
                    !unitFound)
                {
                    unitFound = true;
                    this->dialog->showMessage("INTERACT", -1);
                }
        }
    }

    return true;
}

bool Unit::updateInvisibility(float timer)
{
    this->checkInvisibility();
    if (this->invisible)
    {
        this->invisibilityTimer -= timer;
        this->invisibilityInvulnerability -= timer;

        sf::Color currentColor = this->model->sprite->getColor();
        float transparency = 150.f;
        if (currentColor.a < 255)
            transparency = currentColor.a;
        this->model->colorChangeTrigger(sf::Color(currentColor.r, currentColor.g, currentColor.b, transparency));
        
        this->healthBar->setTransparency(128);

        if (this->labelled)
            this->label->setColor(sf::Color(255,255,255,150));
        
        for (auto& weaponIndex : this->weapons)
        {
            if (weaponIndex.model)
                weaponIndex.model->colorChangeTrigger(sf::Color(currentColor.r, currentColor.g, currentColor.b, transparency));
        }

        if (this->invisibilityTimer <= 0.f)
        {
            this->invisibilityTimer = 0.f;
            this->model->colorChangeReset();
            for (auto& weaponIndex : this->weapons)
            {
                if (weaponIndex.model)
                    weaponIndex.model->colorChangeReset();
            }
        }
        else if (this->camouflage > 0.f && !this->camouflageDetected)
        {
            for (auto& unitIndex : this->manager->units)
                if (this != unitIndex && unitIndex->player != this->player && MathLib::getDistance(unitIndex->model->getPosition(PositionRegion::prCenter), this->model->getPosition(PositionRegion::prCenter)) <= 150.f && unitIndex->camouflage > 0.f)
                {
                    this->camouflageDetected = true;
                    unitIndex->camouflageDetected = true;
                    break;
                }
        }

        if (this->invisibilityInvulnerability < 0.f)
            this->invisibilityInvulnerability = 0.f;
    }
    else
    {
        sf::Color currentColor = this->model->sprite->getColor();
        this->model->colorChangeTrigger(sf::Color(currentColor.r, currentColor.g, currentColor.b, currentColor.a));
        this->healthBar->setTransparency(255);
        if (this->labelled)
            this->label->setColor(sf::Color(255,255,255,255));
    }

    if (this->hiddenTimer != 0.f)
    {
        if (this->hiddenTimer > 0.f)
            this->hiddenTimer -= timer;
        else if (this->hiddenTimer < 0.f)
        {
            if (this == this->manager->hud->owner)
                this->manager->removeFog();
            this->hiddenTimer = 0.f;
        }       
    }

    if (this->invincible)
    {
        this->invulnerabilityTimer = 1.f;
        this->etherealTimer = 1.f;
    }
        
    if (this->etherealTimer != 0.f)
    {
        if (this->etherealTimer > 0.f)
            this->etherealTimer -= timer;
        else if (this->etherealTimer < 0.f)
            this->etherealTimer = 0.f;
    } 

    if (this->invulnerabilityTimer != 0.f)
    {
        if (this->invulnerabilityTimer > 0.f)
            this->invulnerabilityTimer -= timer;
        else if (this->invulnerabilityTimer < 0.f)
        {
            if (this == this->manager->hud->owner)
                this->manager->removeFog();
            this->invulnerabilityTimer = 0.f;
        }
    }

    return true;
}

bool Unit::checkInvisibility()
{
    this->invisible = (this->invisibilityTimer > 0.f || this->invisibilityInvulnerability > 0.f);
    return this->invisible;
}

bool Unit::setInvisibility(bool enabled, float value, float valueInvulnerability)
{
    switch (enabled)
    {
        case true:
        {
            if (value > 0.f)
            {
                if (value > this->invisibilityTimer)
                    {
                        this->invisibilityTimer = value;

                        if (value > 1.f)
                            this->invisibilityInvulnerability = valueInvulnerability;
                        else
                            this->invisibilityInvulnerability = value;
                    }
            }

            break;
        }
        case false:
        {
            if (this->invisibilityInvulnerability <= 0.f)
            {
                this->invisibilityTimer = 0.f;
                this->model->colorChangeReset();

                for (auto& weaponIndex : this->weapons)
                {
                    if (weaponIndex.model)
                        weaponIndex.model->colorChangeReset();
                }
            }
                
            break;
        }
    }

    return this->checkInvisibility();
}

bool Unit::disableInvisibility()
{
    this->invisibilityInvulnerability = 0.f;
    this->invisibilityTimer = 0.f;
    this->model->colorChangeReset();
    for (auto& weaponIndex : this->weapons)
    {
        if (weaponIndex.model)
            weaponIndex.model->colorChangeReset();
    }
    return this->checkInvisibility();
}

sf::Vector2f Unit::knockback(float speed, sf::Vector2f anglePoint)
{
    if (speed != 0.f)
    {
        sf::Vector2f position = this->movement->getPointDistance(anglePoint,
                                                                 this->model->getPosition(PositionRegion::prDefault),
                                                                 this->movement->getDistance(anglePoint, this->model->getPosition(PositionRegion::prDefault)) + (speed / 100.f),
                                                                 false);

        this->model->sprite->setPosition(position);
    }

    return this->model->getPosition(PositionRegion::prCenter);
}

int Unit::getBiggestHotkeyAbility()
{
    int hotkey = 0;
    for (auto& ability : this->abilities)
        if (ability->hotkey > hotkey)
            hotkey = ability->hotkey;

    return hotkey;
}

bool Unit::getNearestDialog(sf::Vector2f position)
{
    for (auto &unit : this->manager->units)
        if (unit->dialog != nullptr)
            if (unit->alive && unit != this && unit->useDialog && unit->model->sprite->getGlobalBounds().contains(position) &&
                MathLib::getDistance(this->model->sprite->getPosition(), unit->model->sprite->getPosition()) <= 150.f)
            {
                unit->dialog->showMessage("INTERACT", -1, true);
                return true;
            }     

    return false;
}

bool Unit::periodicCheckouts(float timer)
{
    this->periodicCheckoutsCooldown = 0.f;

    if (this->summoner && this->attributePercent > 0.f)
    {
        Stats::clearBonusAttributes(this->stats);
        Stats::copyAttributes(this->summoner->stats, this->stats, true, this->attributePercent);
        this->stats->criticalChance += this->summoner->stats->criticalChance * this->attributePercent;
        for (auto& ability : this->abilities)
        {
            ability->attributeUpdate = true;
            ability->updateAttributes();
        }
            
        for (auto& passive : this->passives)
        {
            passive->attributeUpdate = true;
            passive->updateAttributes();
        }
            
    }

    return true;
}