#include "passiveSecretMenu.hpp"
#include "../../manager.hpp"

PassiveSecretMenu::PassiveSecretMenu()
{
    this->effectTriggered = false;
}
PassiveSecretMenu::~PassiveSecretMenu()
{
    this->destroyAbilities();
}

bool PassiveSecretMenu::update(float timer)
{
    if (!Passive::update(timer) || !this->available)
        return false;

    if (!this->effectTriggered && timer > 0.f)
    {
        this->effectTriggered = true;

        for (auto& merchantIndex : this->manager->merchants)
            merchantIndex->loadItemList(merchantIndex->maximum, merchantIndex->list);
    }

    return true;
}

bool PassiveSecretMenu::load(json& jsonFile)
{
    Passive::load(jsonFile);

    return true;
}