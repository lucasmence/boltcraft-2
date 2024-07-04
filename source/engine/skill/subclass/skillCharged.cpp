#include "skillCharged.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../skillpack.hpp"

SkillCharged::SkillCharged()
{
    this->ability = nullptr;
    this->abilityName = "";
    this->totalCharges = 0;
    this->initialCharges = 0;
    this->currentCharges = 0;
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->isWorking = false;
    this->updateDescription = true;
    this->expirationTime = 0.f;
    this->expirationTimeMax = 0.f;
    this->cooldownPerChargeMax = 0.f;
    this->cooldownPerCharge = 0.f;
    this->iconDefault = "";
    this->captionDefault = "";
    this->descriptionDefault = "";

}

SkillCharged::~SkillCharged()
{
    this->manager->log->append("Destroying skillCharged...");

    this->ability = nullptr;
}

std::string SkillCharged::getField(std::string fieldName)
{
    this->updateChargedAbility();

    if (fieldName == "charges")
        return boost::lexical_cast<std::string>(this->totalCharges);
    if (fieldName == "charges-current")
        return boost::lexical_cast<std::string>(this->currentCharges);
    if (fieldName == "expiration")
        return boost::lexical_cast<std::string>(this->expirationTimeMax);

    return AbilityActive::getField(fieldName);

}

bool SkillCharged::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->totalCharges = jsonFile.value("charges", 1);
    this->initialCharges = jsonFile.value("initial-charges", 0);
    this->abilityName = Json::getString(jsonFile.value("ability", ""));
    this->expirationTimeMax = jsonFile.value("expiration", 0.f);
    this->updateDescription = jsonFile.value("update-description", true);
    this->cooldownPerChargeMax = jsonFile.value("cooldown-per-charge", 0.f);
    this->iconDefault = this->icon;
    this->captionDefault = this->caption;
    this->descriptionDefault = this->description;
    this->currentCharges = this->cooldownPerChargeMax > 0.f ? this->initialCharges : this->totalCharges;
    this->isWorking = this->cooldownPerChargeMax > 0.f;

    return true;
}
bool SkillCharged::updateChargedAbility()
{
    if (this->abilityName != "" && this->ability == nullptr)
    {
        Ability* ability;
        ability = SkillPack::load(abilityName);
        ability->unit = this->unit;
        ability->manager = this->manager;
        ability->hotkey = 0;
        ability->available = true;
        ability->loadLanguage();
        ability->useBonus = false;
        ability->useUnit = true;
        ability->parent = this;
        ability->triggerCastEvent = false;
        this->ability = ability;
        this->manager->addAbility(*ability);
        this->abilities.push_back(this->ability);
    }
    return true;
}

bool SkillCharged::update(float timer)
{
    AbilityActive::update(timer);

    this->updateChargedAbility();

    

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        bool castedAbility = false;

        if (!this->isWorking)
        {
            this->expirationTime = 0.f;
            this->isWorking = true;
            this->currentCharges = this->cooldownPerChargeMax > 0.f ? 0 : this->totalCharges;

            this->icon = this->ability->icon;
            this->caption = this->ability->caption;
            this->description = this->ability->description;
            this->cooldownMax = this->ability->cooldownMax;
            this->energyCost = this->ability->energyCost;
            this->updateTooltip = true;
        }

        if (this->currentCharges > 0 && this->isWorking)
        {
            this->expirationTime = 0.f;
            if (this->ability != nullptr)
            {
                this->ability->unit = this->unit;
                if (this->ability->cast(this->unit->stats->energy, this->positionBegin, this->positionEnd))
                {
                    castedAbility = true;
                    this->currentCharges -= 1;
                }
                    
            }
        }

        if (this->currentCharges <= 0 && this->cooldownPerChargeMax <= 0.f)
            this->reset();

        this->active = false;

        if (!castedAbility)
            this->unit->stats->energy += this->getEnergyCost();
    }

    if (this->currentCharges < this->totalCharges && this->cooldownPerChargeMax > 0.f)
    {
        this->cooldownPerCharge += timer;
        if (this->cooldownPerCharge >= this->cooldownPerChargeMax)
        {
            this->cooldownPerCharge = 0.f;
            this->currentCharges = this->currentCharges < this->totalCharges ? this->currentCharges + 1 : this->currentCharges;
        }
    }

    if (this->isWorking && this->expirationTimeMax > 0.f && this->cooldownPerChargeMax <= 0.f)
    {
        this->expirationTime += timer;
        if (this->expirationTime >= this->expirationTimeMax)
            this->reset();
    }

    return true;
}

bool SkillCharged::childrenCall(const long int id)
{
    Ability::childrenCall(id);

    return true;
}

bool SkillCharged::reset()
{
    this->currentCharges = 0;

    if (this->updateDescription)
    {
        this->caption = this->captionDefault;
        this->description = this->descriptionDefault;
    }

    this->icon = this->iconDefault;
    this->cooldownMax = this->cooldownMaxDefault;
    this->energyCost = this->energyCostDefault;
    this->updateTooltip = true;
    this->currentCharges = this->totalCharges;

    this->isWorking = false;

    return true;
}
