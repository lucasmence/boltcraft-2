#include "skillRest.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillRest::SkillRest()
{
    this->specialEffect = nullptr;
    this->castingTimeMax = 0.f;
    this->timerCount = 0.f;
    this->value = 0.f;
    this->channelingAtCastingTime = true;
}

SkillRest::~SkillRest()
{
    this->manager->log->append("Destroying skillRest...");
}

std::string SkillRest::getField(std::string fieldName)
{

    if (fieldName == "value")
        return boost::lexical_cast<std::string>(this->value);

    return AbilityActive::getField(fieldName);

}

bool SkillRest::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->specialEffectTexture = Json::getString(jsonFile.value("special-effect-texture",""));
    this->channelingAtCastingTime = jsonFile.value("channeling-at-casting-time", true);
    this->value = jsonFile.value("value", 16.f);

    this->soundName = Json::getString(jsonFile.value("sound-name",""));

    return true;
}

bool SkillRest::cast(float& energyMax, sf::Vector2f positionBegin, sf::Vector2f positionEnd)
{
    if (Ability::cast(energyMax, positionBegin, positionEnd))
    {
        if (this->channelingAtCastingTime)
            this->unit->channeling = true;

        if (this->unit->hero)
            for (auto& follower : this->manager->units)
                if (follower->intelligence != nullptr)
                    if (follower->intelligence->targetFollow == this->unit)
                        for (auto& skill : follower->abilities)
                            if (skill->getName() == this->getName())
                            {
                                skill->cooldownTime = skill->cooldownMax;
                                skill->cast(follower->stats->energy, follower->model->getPosition(PositionRegion::prCenter), follower->model->getPosition(PositionRegion::prCenter));
                            }

        return true;
    }

    return false;
}

bool SkillRest::checkCombat()
{
    for (auto& unit : this->manager->units)
        if (unit->intelligence->active && unit->alive)
            if (unit->intelligence->target)
                return true;

    return false;
}

bool SkillRest::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->timerCount = 0.f;

        if ((this->channelingAtCastingTime && this->unit->channeling) || (!this->channelingAtCastingTime))
        {
            this->manager->playSound(this->soundName);

            SpecialEffect* specialEffect = new SpecialEffect(this->manager);
            specialEffect->propertyType = SpecialEffectProperty::sepCombat;
            specialEffect->load(this->specialEffectTexture, this->unit->model->getPosition(PositionRegion::prCenter));
            this->specialEffect = specialEffect;
            this->specialEffect->autoScale = false;
            this->specialEffect->position = "overhead";
            this->specialEffect->target = this->unit;
            this->manager->addSpecialEffect(*this->specialEffect);
            this->specialEffect->model->sprite->move(-this->specialEffect->model->sprite->getGlobalBounds().width / 2,
                                                     -this->unit->model->sprite->getGlobalBounds().height);

            this->unit->channeling = true;
        }      
    }

    if (this->triggered && this->active)
    {
        this->unit->animation = this->animation;

        bool combatExists = (this->checkCombat());
        if (combatExists)
            Damage::addFloatingText(this->manager,
                                    constant::getField(this->manager->constantList, "REST-COMBAT-INFO", "HUD"),
                                    this->unit->model->getPosition(PositionRegion::prCenter),
                                    FloatingTextType::fttDialog,
                                    this->unit->owner); 
        
        this->active = (this->unit->channeling && this->unit->alive && !combatExists &&

                       (trunc(Stats::getAttribute(Stats::AttributeType::atHealth, this->unit->stats)) <
                        trunc(Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats)) ||

                       (trunc(Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats)) <
                        trunc(Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->unit->stats))) ||

                       (trunc(Stats::getAttribute(Stats::AttributeType::atShield, this->unit->stats)) <
                        trunc(Stats::getAttribute(Stats::AttributeType::atShieldMax, this->unit->stats)))));

        this->timerCount += timer;

        if (this->timerCount >= 0.10f)
        {
            this->timerCount = 0.f;
            if (trunc(Stats::getAttribute(Stats::AttributeType::atHealth, this->unit->stats)) <
                trunc(Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats)))
                Damage::heal(manager,
                             Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unit->stats) * (this->value / 1000.f),
                             this->unit->model->getPosition(PositionRegion::prCenter),
                             this->unit->owner,
                             this->unit);

            if (trunc(Stats::getAttribute(Stats::AttributeType::atEnergy, this->unit->stats)) <
                trunc(Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->unit->stats)))
            {
                float energyValue = Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->unit->stats) * (this->value / 1000.f);

                this->unit->stats->energy += energyValue;

                Damage::addFloatingText(manager,
                                        round(energyValue),
                                        sf::Vector2f(this->unit->model->getPosition(PositionRegion::prCenter).x,
                                                     this->unit->model->getPosition(PositionRegion::prCenter).y - 20.f),
                                        FloatingTextType::fttEnergy,
                                        this->unit->owner,
                                        energyValue);
            }

            if (trunc(Stats::getAttribute(Stats::AttributeType::atShield, this->unit->stats)) <
                trunc(Stats::getAttribute(Stats::AttributeType::atShieldMax, this->unit->stats)))
            {
                float shieldValue = Stats::getAttribute(Stats::AttributeType::atShieldMax, this->unit->stats) * (this->value / 1000.f);

                this->unit->stats->shield += shieldValue;

                Damage::addFloatingText(manager,
                                        round(shieldValue),
                                        sf::Vector2f(this->unit->model->getPosition(PositionRegion::prCenter).x - 20.f,
                                                     this->unit->model->getPosition(PositionRegion::prCenter).y - 20.f),
                                        FloatingTextType::fttShield,
                                        this->unit->owner,
                                        shieldValue);
            }

        }

        this->cooldownTime = 0.f;
        if (combatExists)
            this->cooldownTime = this->cooldownMaxDefault - 2.f;

        if (!this->active)
        {
            if (this->specialEffect != nullptr)
                this->specialEffect->active = false;
            this->unit->channeling = false;
            this->specialEffect = nullptr;
            this->unit->animation = "";
        }

    }

    return true;
}

