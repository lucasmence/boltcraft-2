#include "skillRandomCast.hpp"
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillRandomCast::SkillRandomCast()
{
    this->labels.clear();
}

SkillRandomCast::~SkillRandomCast()
{
    this->manager->log->append("Destroying skillRandomCast...");

}

std::string SkillRandomCast::getField(std::string fieldName)
{
    return AbilityActive::getField(fieldName);
}


bool SkillRandomCast::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    for (int fieldIndex = 0; fieldIndex < jsonFile["labels"].size(); fieldIndex++)
        this->labels.push_back(jsonFile["labels"][fieldIndex].value("value", ""));

    return true;
}

bool SkillRandomCast::update(float timer)
{
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;
        if (this->abilities.size() > 0)
        {
            int randomValue = MathLib::getRandomNumber(0, this->abilities.size() - 1);
            this->abilities.at(randomValue)->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);
            if (this->labels.size() == this->abilities.size())
            {
                FloatingText* floatingText = new FloatingText(this->manager->language->getField("SKILLS", this->labels.at(randomValue)),
                                                              this->unit->model->getPosition(PositionRegion::prCenter),
                                                              FloatingTextType::fttDialog,
                                                              this->unit->owner,
                                                              0.f,
                                                              this->manager);

                floatingText->timespan = 1.f;
                floatingText->speed = 0.6f;
                floatingText->speedFade = 3.0f;

                this->manager->addFloatingText(*floatingText);
            }
        }
            
    }

    return true;
}
