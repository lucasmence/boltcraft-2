#include "passiveAbilityChange.hpp"
#include "../../manager.hpp"
#include "../../skill/skillpack.hpp"

PassiveAbilityChange::PassiveAbilityChange()
{
    this->abilityName = "";
    this->hotkey = -1;
    this->abilityLoaded = false;
    this->weapon = false;

}
PassiveAbilityChange::~PassiveAbilityChange()
{
    this->destroyAbilities();
}

std::string PassiveAbilityChange::getField(std::string fieldName)
{
    return Passive::getField(fieldName);
}

bool PassiveAbilityChange::load(json& jsonFile)
{
    Passive::load(jsonFile);
    this->abilityName = jsonFile.value("ability-name", "");
    this->hotkey = jsonFile.value("hotkey", -1);
    this->weapon = jsonFile.value("weapon", false);
    
    return true;
}
bool PassiveAbilityChange::update(float timer)
{ 
    this->activateAbility();

    return Passive::update(timer);

}
bool PassiveAbilityChange::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    return true;
}

bool PassiveAbilityChange::activateAbility()
{
    if (this->abilityLoaded || !this->unit || this->abilityName == "" || this->hotkey < 0 || this->manager->getLoading())
        return false;

    this->abilityLoaded = true;

    if (!this->weapon)
    {
        Ability* abilitySelected = nullptr;

        for (auto& ability : this->unit->abilities)
            if (ability->hotkey == this->hotkey)
            {
                abilitySelected = ability;
                break;
            }

        if (!abilitySelected)
            return false;

        std::vector<Ability*> abilities = this->unit->abilities;
        this->unit->abilities.clear();

        for (auto& ability : abilities)
            if (ability != abilitySelected)
                this->unit->abilities.emplace_back(ability);

        this->manager->delAbility(*abilitySelected);

        this->unit->loadAbility(this->abilityName, this->hotkey, true);

        if (this->unit == this->manager->hud->owner)
        {
            this->manager->hud->unloadSkills();
            this->manager->hud->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
            this->unit->updateBuffs();
        }
    }
    else
    {
    
        if (this->unit->weapons.size() == 0)
        {
            this->unit->removeAbilityFromList(this->unit->weaponAbilityPrimary);
            this->manager->delAbility(*this->unit->weaponAbilityPrimary);
            this->unit->weaponAbilityPrimary = nullptr;

            this->unit->loadAbility(this->abilityName, this->hotkey, true);
            this->unit->weaponAbilityPrimary = this->unit->abilities.back();
            this->unit->weaponAbilityPrimary->weapon = true;
            this->unit->weaponAbilityPrimary->saveOnFile = false;

            if (this->unit == this->manager->hud->owner)
            {
                this->manager->hud->unloadSkills();
                this->manager->hud->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
            }
        }
        else
        {
            Ability* abilityOld = this->unit->weaponAbilityPrimary;

            if (abilityOld != nullptr)
            {
                this->unit->removeAbilityFromList(abilityOld);
                this->manager->delAbility(*abilityOld);
            }

            this->unit->weaponAbilityPrimary = nullptr;

            Ability* abilityNew = SkillPack::load(this->abilityName);
            abilityNew->permanent = true;
            abilityNew->manager = this->manager;
            abilityNew->hotkey = this->hotkey;
            abilityNew->unit = this->unit;
            abilityNew->loadLanguage();
            abilityNew->useBonus = false;
            abilityNew->available = true;
            abilityNew->updateSubAbilities = true;
            abilityNew->saveOnFile = false;

            this->unit->weaponAbilityPrimary = abilityNew;
            this->unit->weaponAbilityPrimary->weapon = true;
            this->unit->abilities.push_back(abilityNew);
            this->manager->addAbility(*this->unit->weaponAbilityPrimary);

            if (this->unit == this->manager->hud->owner)
            {
                this->manager->hud->unloadSkills();
                this->manager->hud->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
            }
        }  
    }

    return true;
}