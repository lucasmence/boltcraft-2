#include "skillAoeTarget.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillAoeTargetSession::SkillAoeTargetSession()
{
    this->group = 0;
    this->collidedUnits = new std::vector<int>;
    this->collidedUnits->clear();
}

SkillAoeTargetSession::~SkillAoeTargetSession()
{
    this->collidedUnits->clear();
    delete this->collidedUnits;
}

SkillAoeTarget::SkillAoeTarget()
{
    this->sessions.clear();
    this->area = 0.f;
    this->castRange = 0.f;
    this->castScale = 0.f;
    this->effectDurationMax = 0.f;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->soundNameActive = "";
    this->soundName = "";
    this->maxTargets = 0;
}

SkillAoeTarget::~SkillAoeTarget()
{
    this->manager->log->append("Destroying skillAoeTarget...");

    for (auto &session : this->sessions)
        delete session;
    this->sessions.clear();
}

std::string SkillAoeTarget::getField(std::string fieldName)
{
    if (fieldName == "area")
        return boost::lexical_cast<std::string>(this->area);
    if (fieldName == "range")
        return boost::lexical_cast<std::string>(this->castRange);
    if (fieldName == "max-targets")
        return boost::lexical_cast<std::string>(this->maxTargets);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);
}


bool SkillAoeTarget::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->castScale = jsonFile.value("scale", 1.f);
    this->effectDurationMax = jsonFile.value("effect-duration", 0.f);
    this->area = jsonFile.value("area", 0.f);
    this->castRange = jsonFile.value("range", 0.f);
    this->soundName = Json::getString(jsonFile.value("sound-name",""));
    this->soundNameActive = Json::getString(jsonFile.value("sound-name-active", ""));
    this->maxTargets = jsonFile.value("max-targets", 0);

    std::string missileName = Json::getString(jsonFile.value("missile",""));

    if (missileName != "")
        this->getMissileData(missileName);

    return true;
}

bool SkillAoeTarget::getMissileData(std::string missileName)
{
    json jsonFile = Json::loadFromFile("data/skills/"+missileName+".json");
    std::string filename = this->filename;
    AbilityActive::load(jsonFile);
    this->missileData = missiles::load(jsonFile);
    this->filename = filename;

    jsonFile.clear();
    return true;
}

bool SkillAoeTarget::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        sf::Vector2f pointPosition = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                            this->positionEnd,
                                                                            this->castRange,
                                                                            true);

        this->specialEffect(this->specialEffectTexture,
                            this->soundName,
                            pointPosition,
                            this->effectDurationMax,
                            this->castScale);

        int group = 0;
        Unit *targetUnit = nullptr;

        SkillAoeTargetSession *session;
        session = new SkillAoeTargetSession;
        this->sessions.emplace_back(session);
        if (this->memoryData != nullptr)
        {
            targetUnit = this->memoryData->target;
            session->collidedUnits->emplace_back(this->memoryData->target->getId());
        }

        int totalUnit = 0;
        for (auto &unit : this->manager->units)
        {
            if (targetUnit != unit && unit->owner != this->unit->owner && unit->alive && !unit->ethereal && unit->hiddenTimer <= 0.f && !unit->invincible &&
                this->unit->movement->getDistance(pointPosition,
                                                  unit->model->getPosition(PositionRegion::prCenter)) <= this->area)
            {
                Missile *missile =  new Missile(this->missileData, pointPosition, this->unit);
                missile->target(unit->model->getPosition(PositionRegion::prCenter), this->missileData.selfAngle);
                missile->data.efficiency = this->efficiency;
                missile->data.weaponDamage = this->weaponDamage;
                missile->energyCost = this->energyCost;
                missile->buffs = this->buffs;
                missile->abilities = this->abilities;
                missile->checkTargetExceptions = true;
                missile->origin = this->getName();
                missile->abilityOwner = this;

                this->manager->addMissile(*missile);

                if (group <= 0)
                {
                    group = missile->getId();
                    session->group = group;
                }

                missile->group = group;
                missile->collidedUnitsGroup = session->collidedUnits;
                totalUnit++;

                if (this->maxTargets > 0 && totalUnit >= this->maxTargets)
                    break;
            }

        }

        if (totalUnit > 0)
            this->manager->playSound(this->soundNameActive);

        this->clearMemoryData();
    }

    std::list<SkillAoeTargetSession*> listSessions;
    listSessions.clear();

    for (auto &session : this->sessions)
    {
        int totalMissiles = 0;

        for (auto &missile : manager->missiles)
            if (missile->group == session->group)
                totalMissiles++;

        if (totalMissiles == 0)
            listSessions.emplace_back(session);
    }

    for (auto& session : listSessions)
    {
        this->sessions.remove(session);
        delete session;
    }

    listSessions.clear();

    return true;
}

bool SkillAoeTarget::updateAttributes(int chargeValue)
{

    AbilityActive::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    missiles::updateAttributes(this->missileData, this->unit->stats);

    return true;
}
