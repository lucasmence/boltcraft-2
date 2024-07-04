#include "passivepack.hpp"

namespace PassivePack
{
    Passive* load(std::string passivename, Manager* manager)
    {
        std::string name = passivename;

        if (name.find("passives/") == std::string::npos)
            name = "passives/" + passivename;

        json jsonFile = Json::loadFromFile("data/"+ name +".json");
        jsonFile["filename"] = passivename;

        Passive* passive = load(jsonFile);
        passive->manager = manager;

        jsonFile.clear();

        return passive;
    }

    Passive* load(json& jsonFile, Manager* manager)
    {
        Passive* passive = getPassive(Json::getString(jsonFile.value("type", "none")));

        if (passive != nullptr)
        {
            passive->load(jsonFile);
            passive->manager = manager;
        }

        return passive;
    }

    Passive* getPassive(std::string type)
    {
        if (type == "cooldown-reduction")
            return new PassiveCooldownReduction();
        else if (type == "ability-cast")
            return new PassiveAbilityCast();
        else if (type == "recover")
            return new PassiveRecover();
        else if (type == "attribute-stack")
            return new PassiveAttributeStack();
        else if (type == "smart-bag")
            return new PassiveSmartBag();
        else if (type == "attribute-boost")
            return new PassiveAttributeBoost();
        else if (type == "chest-key")
            return new PassiveChestKey();
        else if (type == "chest-alarm")
            return new PassiveChestAlarm();
        else if (type == "shrine")
            return new PassiveShrine();
        else if (type == "ability-change")
            return new PassiveAbilityChange();
        else if (type == "secret-menu")
            return new PassiveSecretMenu();

        return nullptr;
    }
}
