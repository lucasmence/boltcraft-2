#include "skillLinearBoomerang.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"
#include "../skillpack.hpp"

SkillLinearBoomerang::SkillLinearBoomerang()
{
    this->buffsNameSecond.clear();
    this->buffsSecond.clear();
    this->damageSecond = 0.f;
}

SkillLinearBoomerang::~SkillLinearBoomerang()
{
    this->manager->log->append("Destroying skillLinearBoomerang...");

    this->buffsNameSecond.clear();
    for (auto &debuffIndex : this->buffsSecond)
        this->manager->delAbility(*debuffIndex);
    this->buffsSecond.clear();
}

std::string SkillLinearBoomerang::getField(std::string fieldName)
{
    return SkillLinear::getField(fieldName);
}

bool SkillLinearBoomerang::load(json& jsonFile)
{
    SkillLinear::load(jsonFile);
    this->childrenActivation = true;

    for (int fieldIndex = 0; fieldIndex < jsonFile["debuff-second"].size(); fieldIndex++)
        this->buffsNameSecond.push_back(jsonFile["debuff-second"][fieldIndex].value("value", ""));

    return true;
}

bool SkillLinearBoomerang::update(float timer)
{
    SkillLinear::update(timer);

    if (this->triggered && this->active)
        if (!this->missile->data.boomerang)
        {
            this->active = false;
            this->missile->data.boomerang = true;

            if (this->buffsNameSecond.size() > 0 && this->buffsSecond.size() <= 0)
                for (auto &debuffNameIndex : this->buffsNameSecond)
                {
                    Buff *debuffIndex = (Buff*)SkillPack::load(debuffNameIndex);
                    this->buffsSecond.push_back(debuffIndex);

                    Ability *ability;
                    ability = debuffIndex;

                    debuffIndex->manager = this->manager;
                    debuffIndex->hotkey = this->hotkey;
                    debuffIndex->unit = this->unit;

                    this->manager->addAbility(*ability);
                }

            this->missile->buffsBoomerang = this->buffsSecond;
        }

    return true;
}

bool SkillLinearBoomerang::setAttributeUpdateLock(bool value)
{
    SkillLinear::setAttributeUpdateLock(value);

    for (auto& buff : this->buffsSecond)
        buff->setAttributeUpdateLock(value);

    return true;
}

bool SkillLinearBoomerang::updateAttributes(int chargeValue)
{
    SkillLinear::updateAttributes(chargeValue);

    if (!this->unit)
        return false;

    for (auto& buff : this->buffsSecond)
        buff->updateAttributes();

    return true;
}

