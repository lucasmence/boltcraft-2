#include "skillConsecutiveCast.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillConsecutiveCast::SkillConsecutiveCast()
{
    this->consecutiveSkills = {};
    this->consecutiveSkill = -1;
    this->delayValue = 0.f;
    this->angleCast = 0.f;
    this->silence = false;
}

SkillConsecutiveCast::~SkillConsecutiveCast()
{
    this->manager->log->append("Destroying skillConsecutiveCast...");

}

std::string SkillConsecutiveCast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}


bool SkillConsecutiveCast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->silence = jsonFile.value("silence", false);

    for (int fieldIndex = 0; fieldIndex < jsonFile["consecutive-skills"].size(); fieldIndex++)
        this->consecutiveSkills.push_back(ConsecutiveSkill{ 
                                                            jsonFile["consecutive-skills"][fieldIndex].value("value", 0),
                                                            jsonFile["consecutive-skills"][fieldIndex].value("delay", 0.f)
                                                            });
    return true;
}

bool SkillConsecutiveCast::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->consecutiveSkill = 0;
        this->angleCast = this->unit->movement->calculateAngle(this->positionBegin, this->positionEnd);  
        this->castSkill();
    }

    if (this->active)
    {
        if (this->silence)
            this->unit->chargingAbility = this;

        this->delayValue -= timer;
        if (this->delayValue <= 0.f)
            this->castSkill();

        if (!this->active)
        {
            this->clear();

            if (this->silence && this->unit->chargingAbility == this)
                this->unit->chargingAbility = nullptr;
        }       
    }

    return true;
}

bool SkillConsecutiveCast::castSkill()
{
    this->delayValue = this->consecutiveSkills.at(this->consecutiveSkill).delay;

    this->animationWeapon = this->abilities.at(this->consecutiveSkills.at(this->consecutiveSkill).skillOrder)->animationWeapon;
    this->animationWeapons = this->abilities.at(this->consecutiveSkills.at(this->consecutiveSkill).skillOrder)->animationWeapons;
    this->weaponTrigger = this->abilities.at(this->consecutiveSkills.at(this->consecutiveSkill).skillOrder)->weaponTrigger;

    this->positionEnd = MathLib::getPoint(this->positionBegin, this->angleCast, 64.f);

    this->weaponAnimationCast();

    this->abilities.at(this->consecutiveSkills.at(this->consecutiveSkill).skillOrder)->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
    this->unit->model->playAnimation(this->abilities.at(this->consecutiveSkills.at(this->consecutiveSkill).skillOrder)->animation, this->unit->movement->getAngle(), 0.01f);
    
    this->consecutiveSkill = this->consecutiveSkills.size() > this->consecutiveSkill + 1 ? this->consecutiveSkill + 1 : -1;
    
    this->active = this->consecutiveSkill != -1;
    return true;
}

bool SkillConsecutiveCast::clear()
{
    this->animationWeapon = "";
    this->animationWeapons = {};
    this->weaponTrigger = {};

    return true;
}