#include "skillCycle.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillCycle::SkillCycle()
{
    this->specialEffect = nullptr;
    this->specialEffectTexture = "";
    this->intervalTime = 0.f;
    this->intervalTimeMax = 0.5f;
    this->soundName = "";
    this->scale = 1.f;

    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
    this->energyCosts.clear();
    this->cooldowns.clear();
    this->running = false;
}

SkillCycle::~SkillCycle()
{
    this->manager->log->append("Destroying skillCycle...");

    if (this->specialEffect != nullptr)
        this->manager->delSpecialEffect(*this->specialEffect);

    this->icons.clear();
    this->captions.clear();
    this->descriptions.clear();
    this->energyCosts.clear();
    this->cooldowns.clear();
}

std::string SkillCycle::getField(std::string fieldName)
{
    if (fieldName == "interval-time-max")
        return boost::lexical_cast<std::string>(this->intervalTimeMax);
    if (fieldName == "energy-cost-second")
        return boost::lexical_cast<std::string>(this->energyCosts.at(1));

    return AbilityActive::getField(fieldName);
}

bool SkillCycle::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->intervalTimeMax = jsonFile.value("interval-time-max", 0.5f);
    this->scale = jsonFile.value("scale", 1.f);
    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture", ""));

    this->icons.push_back(this->icon);
    this->icons.push_back(Json::getString(jsonFile.value("icon-off", "")));
    this->captions.push_back(this->caption);
    this->captions.push_back(Json::getString(jsonFile.value("caption-off", "")));
    this->descriptions.push_back(this->description);
    this->descriptions.push_back(Json::getString(jsonFile.value("description-off", "")));
    this->cooldowns.push_back(this->cooldownMax);
    this->cooldowns.push_back(jsonFile.value("cooldown-off", 0.f));
    this->energyCosts.push_back(this->energyCost);
    this->energyCosts.push_back(jsonFile.value("energy-cost-second", 0.f));
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));

    return true;
}

bool SkillCycle::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->running = !this->running;

        if (this->running)
        {
            this->icon = this->icons.at(1);
            this->caption = this->captions.at(1);
            this->description = this->descriptions.at(1);
            this->cooldownMax = this->cooldowns.at(1);
            this->energyCost = 0.f;
            this->updateTooltip = true;

            this->manager->playSound(this->soundName);

            this->specialEffect = nullptr;
            if (this->specialEffectTexture != "")
            {
                this->specialEffect = new SpecialEffect(this->manager);
                this->specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                this->specialEffect->load(this->specialEffectTexture, this->unit->model->getPosition(PositionRegion::prCenter));
                this->specialEffect->setTarget(this->unit);
                this->specialEffect->model->sprite->setScale(this->scale, this->scale);
                this->manager->addSpecialEffect(*this->specialEffect);
            }
        }
    }

    if (this->active)
        if (this->running)
            this->execute(timer);
        else
        {
            this->icon = this->icons.at(0);
            this->caption = this->captions.at(0);
            this->description = this->descriptions.at(0);
            this->cooldownMax = this->cooldowns.at(0);
            this->energyCost = this->energyCosts.at(0);
            this->updateTooltip = true;

            this->active = false;
            if (this->specialEffect != nullptr)
                this->manager->delSpecialEffect(*this->specialEffect);
            this->specialEffect = nullptr;
        }

    return true;
}

bool SkillCycle::execute(float timer)
{
    if (this->intervalTime < this->intervalTimeMax)
        this->intervalTime += timer;
    else
        this->intervalTime = 0.f;

    if (this->intervalTime != 0.f)
        return false;

    if (this->energyCosts.at(1) > 0.f)
    {
        if (Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats) >= this->energyCosts.at(1) / (1.f / this->intervalTimeMax))
            this->unit->stats->energy -= this->energyCosts.at(1) / (1.f / this->intervalTimeMax);
        else
        {
            this->running = false;
            return false;
        }
    }

    for (auto& abilityIndex : this->abilities)
        abilityIndex->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd);

    for (auto& buffIndex : this->buffs)
        buffIndex->addSession(unit);

    return true;
}
