#include "skillStackableCast.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillStackableCast::SkillStackableCast()
{
    this->buffName = "";
    this->stacks.clear();
}

SkillStackableCast::~SkillStackableCast()
{
    this->manager->log->append("Destroying skillStackableCast...");
}

std::string SkillStackableCast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}

bool SkillStackableCast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->buffName = Json::getString(jsonFile.value("buff-name", ""));

    for (int fieldIndex = 0; fieldIndex < jsonFile["stacks"].size(); fieldIndex++)
        this->stacks.push_back(jsonFile["stacks"][fieldIndex].value("value", 0));

    return true;
}

bool SkillStackableCast::update(float timer)
{
    AbilityActive::update(timer);

    if (!this->triggered && this->active && this->abilities.size() > 0 && this->stacks.size() == this->abilities.size())
    {
        this->triggered = true;
        this->active = false;
        
        Ability* abilitySelected = this->abilities.front();
        int stackValue = 0;

        for (auto& session : this->unit->sessions)
            if (session->parent->getName() == buffName)
                if (stackValue > 1 || (session->duration < session->durationMax || session->reseted))
                    stackValue++;

        int index = MathLib::getQueueOrder(this->stacks, stackValue);

        abilitySelected = this->abilities.at(index);

        abilitySelected->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
        if (abilitySelected->animationWeapon != "")
            for (auto& weaponIndex : this->unit->weapons)
                if (weaponIndex.model)
                    weaponIndex.model->playAnimation(abilitySelected->animationWeapon, this->unit->movement->getAngle(), 0.01f, true);
    }

    return true;
}
