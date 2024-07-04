#include "skillConeDamage.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../library/sfxLib.hpp"
#include "../../combat/damage.hpp"
#include <math.h>
#define M_PI 3.14159265358979323846

SkillConeDamageSession::SkillConeDamageSession()
{
    this->group = 0;
    this->collidedUnits.clear();
}

SkillConeDamageSession::~SkillConeDamageSession()
{
    
}

SkillConeDamage::SkillConeDamage()
{
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->range = 0.f;
    this->angleInitial = 0.f;
    this->stopMovement = false;
    this->damageOnce = true;
    this->sessions.clear();
    this->buffExceptList.clear();
    this->texture = "";
}

SkillConeDamage::~SkillConeDamage()
{
    this->manager->log->append("Destroying skillConeDamage...");

    this->buffExceptList.clear();

    for (auto& session : this->sessions)
    {
        session->collidedUnits.clear();
        delete session;
    }
        
    this->sessions.clear();
}

std::string SkillConeDamage::getField(std::string fieldName)
{
    if (fieldName == "missiles")
        return boost::lexical_cast<std::string>(this->missiles);
    if (fieldName == "angle")
        return boost::lexical_cast<std::string>(this->angle);
    if (fieldName == "depth")
        return boost::lexical_cast<std::string>(this->depth);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);
}

bool SkillConeDamage::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    this->damageOnce = (jsonFile.value("damage-once",true));
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->texture = Json::getString(jsonFile.value("texture", ""));
    this->missiles = jsonFile.value("missiles", 1);
    this->angle = jsonFile.value("angle", 0.f);
    this->angleInitial = jsonFile.value("angle-initial", 0.f);
    this->depth = jsonFile.value("depth", 0.f);
    this->range = jsonFile.value("range", 0.f);
    this->casterAngle = (jsonFile.value("caster-angle", false));

    if (jsonFile["buff-except-list"].size() > 0)
    {
        this->buffExceptList.clear();

        for (int fieldIndex = 0; fieldIndex < jsonFile["buff-except-list"].size(); fieldIndex++)
            this->buffExceptList.push_back(jsonFile["buff-except-list"][fieldIndex].value("value", ""));
    }

    return true;
}

bool SkillConeDamage::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->manager->playSound(this->soundName);
        this->triggered = true;

        float rangeCone = (this->angle * (this->missiles / 2)) *- 1;

        sf::Vector2f pointPosition = this->unit->movement->getPointDistance(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                            this->positionEnd,
                                                                            this->range,
                                                                            true);

        this->positionEnd = this->unit->movement->getPointDistance(pointPosition, this->positionEnd, this->depth, false);

        sfxlib::add(this->manager,
                    this->texture,
                    "",
                    pointPosition,
                    "",
                    0.f,
                    1.f,
                    0.f,
                    false,
                    false,
                    nullptr,
                    true,
                    true,
                    true,
                    "",
                    true);

        SkillConeDamageSession *session = nullptr;
        if (this->damageOnce)
        {
            session = new SkillConeDamageSession;
            this->sessions.emplace_back(session);
        }

        int group = 0;

        for (int index = 0; index < this->missiles; index++)
        {
            float angleNewValue = 0.f;
            if (this->casterAngle)
                angleNewValue = (this->unit->movement->calculateAngle(this->unit->model->getPosition(PositionRegion::prCenter), pointPosition) + rangeCone) * -1;
            else
                angleNewValue = (this->unit->movement->calculateAngle(pointPosition, this->positionEnd) + rangeCone) * -1;

            angleNewValue += this->angleInitial;

            sf::Vector2f angleNew = sf::Vector2f(pointPosition.x + (this->depth * std::cos(angleNewValue * M_PI / 180)),
                                                 pointPosition.y + (this->depth * std::sin(angleNewValue * M_PI / 180)));

            Missile *missile =  new Missile(this->missileData, pointPosition, this->unit);
            missile->target(sf::Vector2f(angleNew.x,
                                         angleNew.y), true);
            missile->data.efficiency = this->efficiency;
            missile->data.weaponDamage = this->weaponDamage;
            missile->buffs = this->buffs;
            missile->buffExceptList = this->buffExceptList;
            missile->abilities = this->abilities;
            missile->origin = this->getName();
            missile->finalPositionAbility = this->positionEnd;
            missile->abilityOwner = this;

            manager->addMissile(*missile);

            if (this->damageOnce)
            {
                if (group <= 0)
                {
                    group = missile->getId();
                    session->group = group;
                }

                missile->group = group;
                missile->collidedUnitsGroup = &session->collidedUnits;

            }

            rangeCone += this->angle;
        }

        this->active = false;
    }

    std::list<SkillConeDamageSession*> sessionList;
    sessionList.clear();

    for (auto &session : this->sessions)
    {
        int totalMissiles = 0;

        for (auto &missile : manager->missiles)
            if (missile->group == session->group)
                totalMissiles++;

        if (totalMissiles == 0)
            sessionList.emplace_back(session);
    }

    for (auto& session : sessionList)
    {
        this->sessions.remove(session);
        delete session;
    }

    sessionList.clear();

    /*fazer uma funcao global usando tipagem auto
    colocar como true para remover da lista d eobj ou nao, ou verifica se ja eh um obj
    para objetos desse porte verificar de criar o tipo enabled (pode ser feito no obj) para o remove/erase em massa*/
    return true;
}

bool SkillConeDamage::updateAttributes(int chargeValue)
{
    
    AbilityActive::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    missiles::updateAttributes(this->missileData, this->unit->stats);

    return true;
}
