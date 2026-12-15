#include "skillSelectUnit.hpp"
#include "../manager.hpp"
#include "../unit/unit.hpp"
#include "../movement/movement.hpp"
#include "../combat/damage.hpp"
#include "../library/mathLib.hpp"

SkillSelectUnitSession::SkillSelectUnitSession(SkillSelectUnit *parent)
{
    this->parent = parent;
    this->duration = 0.f;
    this->durationMax = 0.f;
    this->durationInterval = 0.f;
    this->maxShieldValue = 0.f;
    this->enchantInterval = 0.f;
    this->armorPhysicalValue = 0.f;
    this->armorMagicalValue = 0.f;
    this->energyCostReduction = 0.f;
    this->attributesScale = 0.f;
    this->specialEffectLoopCycle = 0.f;
    this->particlesFrequency = 0.f;
    this->bleedingLoopCycle = 0.f;
    this->criticalChanceBonusValue = 0.f;
    this->movementSpeedValue = 0.f;
    this->delay = 0.f;
    this->active = false;
    this->initialized = false;
    this->finished = false;
    this->reseted = false;
    this->updateAffectedList = false;
    this->specialEffect = nullptr;
    this->specialEffectLightning = nullptr;
    this->specialEffectCaster = nullptr;
    this->target = nullptr;
    this->motionTrail = false;
    this->position = sf::Vector2f(0.f, 0.f);
    this->missile = nullptr;
    this->keyword = "";
    this->color = sf::Color(0.f, 0.f, 0.f, 0.f);
    this->abilitiesAffectedList.clear();
}

SkillSelectUnitSession::~SkillSelectUnitSession()
{
    if (this->specialEffect != nullptr)
        this->specialEffect->active = false;
    if (this->specialEffectLightning != nullptr)
        this->specialEffectLightning->active = false;
    if (this->specialEffectCaster != nullptr)
        this->specialEffectCaster->active = false;
}

SkillSelectUnit::SkillSelectUnit()
{
    this->buffsBlock.clear();
    this->duration = 0.f;
    this->castingTimeMax = 0.f;
    this->distanceUserEnd = 0.f;
    this->sessions.clear();
    this->specialEffectTextureCast = "";
    this->specialEffectTextureLightning = "";
    this->specialEffectTextureCaster = "";
    this->specialEffectTexture = "";
    this->specialEffectTextureDelay = "";
    this->soundNameDelay = "";
    this->specialEffectTextureCastDuration = 0.f;
    this->specialEffectTextureCastScale = 1.f;
    this->particlesFrequency = 0.f;
    this->bleedingCycle = 0.f;
    this->unit = nullptr;
    this->position = "ground";
    this->positionDelay = "ground";
    this->keywordSession = "";
    this->motionTrail = false;
    this->stackable = false;
    this->stackableSfx = true;
    this->resetable = true;
    this->silentStack = false;
    this->eliteOnly = false;
    this->summonedOnly = false;
    this->segmentOnly = false;
    this->polymorph = false;
    this->stackLimit = 0;
    this->delay = 0.f;
    this->particlesCast.color = sf::Color(255, 255, 255, 0);
    this->particlesCast.count = 6;
    this->particlesCast.duration = 1.f;
    this->particlesCast.size = 25;
}

SkillSelectUnit::~SkillSelectUnit()
{
    this->manager->log->append("Destroying skillSelectUnit...");

    std::list<SkillSelectUnitSession*> listSession;
    listSession.clear();

    for (auto& session : this->sessions)
        listSession.emplace_back(session);

    for (auto& session : listSession)
    {
        SkillSelectUnitSession* sessionIndex = session;
        this->sessions.remove(session);
        sessionIndex->target->sessions.remove(sessionIndex);
        this->removeSession(sessionIndex);
    }

    this->sessions.clear();
    listSession.clear();

    if (this->passives.size() > 0)
        for (auto& passive : this->passives)
            this->manager->delPassive(*passive);
    this->passives.clear();
}

std::string SkillSelectUnit::getField(std::string fieldName)
{
    int chargeValue = -1;
    this->getFieldChargeValue(fieldName, chargeValue);

    if (fieldName == "distance")
        return boost::lexical_cast<std::string>(this->distance);
    if (fieldName == "distance-minimum")
        return boost::lexical_cast<std::string>(this->distanceMinimum);
    if (fieldName == "stack-limit")
        return boost::lexical_cast<std::string>(this->stackLimit);
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationTime + this->getAttributesValue("duration", chargeValue), 2);
    if (fieldName == "delay")
        return TextLib::floatToString(this->delay, 2);

    return Ability::getField(fieldName);
}

bool SkillSelectUnit::setField(std::string fieldName, Data data)
{
    if (fieldName == "distance")
        this->distance = data.asFloat;
    if (fieldName == "duration")
        this->duration = data.asFloat;

    return Ability::setField(fieldName, data);
}

bool SkillSelectUnit::load(json& jsonFile)
{
    Ability::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value ("sound-name", ""));
    this->soundNameDelay = Json::getString(jsonFile.value("sound-name-delay", ""));
    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));
    this->specialEffectTextureLoop = Json::getString(jsonFile.value("special-effect-texture-loop", ""));
    this->specialEffectTextureCast = Json::getString(jsonFile.value("special-effect-texture-cast", ""));
    this->specialEffectTextureDelay = Json::getString(jsonFile.value("special-effect-texture-delay", ""));
    this->specialEffectTextureCastDuration = jsonFile.value("special-effect-texture-cast-duration", 0.f);
    this->specialEffectTextureCastScale = jsonFile.value("special-effect-texture-cast-scale", 1.f);
    this->durationTime = jsonFile.value("duration", 0.f);
    this->targetSelf = jsonFile.value("target-self", true);
    this->targetAlly = jsonFile.value("target-ally", true);
    this->targetEnemy = jsonFile.value("target-enemy", true);
    this->motionTrail = jsonFile.value("motion-trail", false);
    this->silentStack = jsonFile.value("silent-stack", false);
    this->stackable = jsonFile.value("stackable", false);
    this->eliteOnly = jsonFile.value("elite-only", false);
    this->summonedOnly = jsonFile.value("summoned-only", false);
    this->segmentOnly = jsonFile.value("segment-only", false);
    this->stackableSfx = jsonFile.value("stackable-sfx", true);
    this->resetable = jsonFile.value("resetable", true);
    this->polymorph = jsonFile.value("polymorph", false);
    this->stackLimit = jsonFile.value("stack-limit", 0);
    this->distance = jsonFile.value("distance", 100.f);
    this->distanceMinimum = jsonFile.value("distance-minimum", 0.f);
    this->distanceUserEnd = jsonFile.value("distance-user-end", 0.f);
    this->particlesFrequency = jsonFile.value("particles-frequency", 0.0f);
    this->specialEffectTextureLoopCycle = jsonFile.value("special-effect-texture-loop-cycle", 1.f);
    this->bleedingCycle = jsonFile.value("bleeding-cycle", 0.f);
    this->delay = jsonFile.value("delay", 0.f);
    this->position = Json::getString(jsonFile.value("position", "ground"));
    this->positionDelay = Json::getString(jsonFile.value("position-delay", "ground"));
    this->captionStatus = Json::getString(jsonFile.value("caption-status", ""));
    this->descriptionStatus = Json::getString(jsonFile.value("description-status", ""));
    this->keywordSession = jsonFile.value("keyword-session", "");
    this->specialEffectTextureLightning = Json::getString(jsonFile.value("special-effect-texture-lightning", ""));
    this->specialEffectTextureCaster = Json::getString(jsonFile.value("special-effect-texture-caster", ""));
    this->specialEffectTextureLoopRandom = jsonFile.value("special-effect-texture-loop-random", false);

    if (jsonFile["particles-cast"].size() > 0)
    {
        this->particles.color = sf::Color(jsonFile["particles-cast"].value("red", 255),
                                          jsonFile["particles-cast"].value("green", 255),
                                          jsonFile["particles-cast"].value("blue", 255),
                                          jsonFile["particles-cast"].value("alpha", 0));
        
        this->particles.count = jsonFile["particles-cast"].value("count", 6);
        this->particles.duration = jsonFile["particles-cast"].value("duration", 1.0f);
        this->particles.size = jsonFile["particles-cast"].value("size", 25.f);
    }

    return true;
}

bool SkillSelectUnit::loadLanguage()
{
    this->captionStatus = this->manager->language->getField("STATUS", this->captionStatus);
    this->descriptionStatus = this->manager->language->getField("STATUS", this->descriptionStatus);

    return Ability::loadLanguage();
}

bool SkillSelectUnit::update(float timer)
{
    Ability::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        bool unitFound = false;

        Unit *target = nullptr;

        if (this->targetSelf && !this->targetAlly && !this->targetEnemy)
        {
            target = this->unit;
            unitFound = true;
        }
        else
            for (auto& unit : manager->units)
                if (!unitFound && unit->alive &&
                    unit->model->sprite->getGlobalBounds().contains(this->positionEnd.x, this->positionEnd.y) &&
                    MathLib::between(this->unit->movement->getDistance(this->unit->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter)), 
                                     this->distanceMinimum, this->distance))
                {
                    if (this->targetSelf && !unitFound)
                        unitFound = (this->unit->getId() == unit->getId());
                    if (this->targetAlly && !unitFound)
                        unitFound = (this->unit->owner == unit->owner);
                    if (this->targetEnemy && !unitFound)
                        unitFound = (this->unit->owner != unit->owner);

                    if (unitFound)
                    {
                        target = unit;
                        break;
                    }
                        
                }

        if (unitFound)
        {
            this->addSession(target);
        }
        else
        {
            this->unit->stats->energy += this->energyCost;
            this->cooldownTime = this->cooldownMax;
        }

        this->duration = this->durationTime;
    }


    std::list<SkillSelectUnitSession*> listSession;
    listSession.clear();

    for (auto& session : this->sessions)
    {
        if (this->sessions.size() == 0) break;
        if (session->active && !session->finished)
        {
            if (session->delay < this->delay)
            {
                session->delay += timer;
                continue;
            }

            if (this->distanceUserEnd > 0.f)
                if (MathLib::getDistance(session->target->model->getPosition(PositionRegion::prCenter), this->unit->model->getPosition(PositionRegion::prCenter)) <= this->distanceUserEnd)
                    session->duration = 0.f;

            if (this->particlesFrequency > 0.f)
            {
                session->particlesFrequency += timer;
                if (session->particlesFrequency >= this->particlesFrequency)
                {
                    session->particlesFrequency = 0.f;
                    this->generateParticles(session->target);
                }
            }

            session->duration -= timer;
            session->durationInterval += timer;
            if (session->durationInterval >= 1.f)
                session->durationInterval = 0.f;
            if (session->duration <= 0.f || !session->target->alive || !this->unit->alive)
                session->active = false;
        }
        else
            listSession.emplace_back(session);
            
    } 

    for (auto& session : listSession)
        this->removeSession(session);

    listSession.clear();

    return true;
}

SkillSelectUnitSession* SkillSelectUnit::addSession(Unit *target,
                                                    bool defaultTargetRules,
                                                    Missile *missile,
                                                    sf::Vector2f position)
{
    this->updateAttributes();

    if (this->soundName != "")
        this->manager->playSound(this->soundName);
    else if (this->soundNames.size() > 0)
        this->manager->playSound(this->soundNames[MathLib::getRandomNumberList(this->soundNames.size())]);

    if (this->specialEffectTextureCast != "" &&
        this->specialEffectTextureCastDuration > 0.f)
        this->specialEffect(this->specialEffectTextureCast,
                            "",
                            target->model->getPosition(PositionRegion::prCenter),
                            this->specialEffectTextureCastDuration,
                            this->specialEffectTextureCastScale);

    SkillSelectUnitSession *session = new SkillSelectUnitSession(this);
    session->target = target;
    session->duration = this->durationTime + this->getAttributesValue("duration");
    session->active = true;
    session->initialized = false;
    this->sessions.emplace_back(session);
    session->target->sessions.emplace_back(session);

    if (this->specialEffectTexture != "")
    {
        SpecialEffect *specialEffect = new SpecialEffect(this->manager);
        specialEffect->load(this->specialEffectTexture, session->target->model->getPosition(PositionRegion::prDefault));
        specialEffect->setTarget(session->target);
        specialEffect->position = this->position;
        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
        specialEffect->mimicTarget = this->polymorph;
        session->specialEffect = specialEffect;

        this->manager->addSpecialEffect(*specialEffect);
    }

    return session;
}

bool SkillSelectUnit::removeSession(SkillSelectUnitSession *session)
{
    SpecialEffect *specialEffectTemp = nullptr;
    SpecialEffect* specialEffectLightningTemp = nullptr;
    SpecialEffect* specialEffectCasterTemp = nullptr;
    if (session->specialEffect != nullptr)
    {
        session->specialEffect->active = false;
        specialEffectTemp = session->specialEffect;
        session->specialEffect = nullptr;
    }

    if (session->specialEffectLightning != nullptr)
    {
        session->specialEffectLightning->active = false;
        specialEffectLightningTemp = session->specialEffectLightning;
        session->specialEffectLightning = nullptr;
    }

    if (session->specialEffectCaster != nullptr)
    {
        session->specialEffectCaster->active = false;
        specialEffectCasterTemp = session->specialEffectCaster;
        session->specialEffectCaster = nullptr;
    }

    this->deactivate(session);

    session->target->sessions.erase(std::remove_if(session->target->sessions.begin(),
                                                   session->target->sessions.end(),
                                                   [](SkillSelectUnitSession* sessionTemp) {return sessionTemp->finished; }),
                                                   session->target->sessions.end());
    this->sessions.remove(session);

    if (specialEffectLightningTemp != nullptr)
        this->manager->delSpecialEffect(*specialEffectLightningTemp);

    if (specialEffectCasterTemp != nullptr)
        this->manager->delSpecialEffect(*specialEffectCasterTemp);

    if (specialEffectTemp != nullptr)
        this->manager->delSpecialEffect(*specialEffectTemp);
    
    for (auto& statusIcon : this->manager->hud->statusIcons)
        if (statusIcon->session == session)
            statusIcon->type = StatusType::stNone;

    delete session;
    return true;
}

bool SkillSelectUnit::deactivate(SkillSelectUnitSession* session)
{
    return true;
}

bool SkillSelectUnit::initiate(SkillSelectUnitSession* session)
{
    if (session->target)
        session->target->model->generateParticles(PositionRegion::prCenter,
                                                  false,
                                                  this->particles.color,
                                                  this->particles.count,
                                                  this->particles.duration,
                                                  this->particles.size);
    return true;
}

bool SkillSelectUnit::removeAllSessions()
{
    std::vector<SkillSelectUnitSession*> sessionsList = {};
    
    for (auto& session : this->sessions)
        sessionsList.emplace_back(session);

    for (auto& session : sessionsList)
        this->removeSession(session);

    sessionsList.clear();

    return true;
}

bool SkillSelectUnit::deactivateAllSessions()
{
    for (auto& session : this->sessions)
        session->duration = 0.f;

    return true;
}

bool SkillSelectUnit::checkStackLimit(Unit* target)
{
    if (this->stackLimit <= 0)
        return true;

    int stack = 0;
    for (auto& session : target->sessions)
        if (session->parent->getName() == this->getName())
            stack++;

    return (stack < this->stackLimit);
}

int SkillSelectUnit::getStacks(Unit* target)
{
    int stack = 0;
    for (auto& session : target->sessions)
        if (session->parent->getName() == this->getName())
            stack++;

    return stack;
}
