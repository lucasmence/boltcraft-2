#include "skillpack.hpp"
#include "skillpath.hpp"

namespace SkillPack
{
    Ability* load(json& jsonFile, Manager* manager)
    {
        std::string type = Json::getString(jsonFile.value("type", "none"));

        Ability* ability = getAbility(type);

        if (ability != nullptr)
        {
            ability->load(jsonFile);
            ability->manager = manager;
        }     

        return ability;
    }

    Ability* load(std::string abilityname, Manager* manager)
    {
        std::string name = abilityname;

        if (name.find("skills/") == std::string::npos)
            name = "skills/" + abilityname;

        json jsonFile = Json::loadFromFile("data/" + name + ".json");
        jsonFile["filename"] = abilityname;

        Ability* ability = load(jsonFile);
        ability->manager = manager;

        jsonFile.clear();

        return ability;
    }

    Ability* getAbility(std::string type)
    {
        if (type == "none")
            return nullptr;

        if (type == "linear")
            return new SkillLinear;
        else if (type == "dash")
            return new SkillDash;
        else if (type == "aoe-damage")
            return new SkillAoeDamage;
        else if (type == "steelstorm")
            return new SkillSteelstorm;
        else if (type == "cone-damage")
            return new SkillConeDamage;
        else if (type == "select-unit")
            return new SkillSelectUnit;
        else if (type == "buff")
            return new Buff;
        else if (type == "linear-boomerang")
            return new SkillLinearBoomerang;
        else if (type == "teleport")
            return new SkillTeleport;
        else if (type == "beam")
            return new SkillBeam;
        else if (type == "summon")
            return new SkillSummon;
        else if (type == "wanderer")
            return new SkillWanderer;
        else if (type == "rest")
            return new SkillRest;
        else if (type == "charged")
            return new SkillCharged;
        else if (type == "trap")
            return new SkillTrap;
        else if (type == "multi-skill")
            return new SkillMultiSkill;
        else if (type == "magic-wall")
            return new SkillMagicWall;
        else if (type == "debug-wand")
            return new SkillDebugWand;
        else if (type == "skyfall")
            return new SkillSkyfall;
        else if (type == "bidirecional")
            return new SkillBidirecional;
        else if (type == "aoe-target")
            return new SkillAoeTarget;
        else if (type == "worm-hole")
            return new SkillWormHole;
        else if (type == "circular")
            return new SkillCircular;
        else if (type == "aoe-damage-overtime")
            return new SkillAoeDamageOverTime;
        else if (type == "load-ability")
            return new SkillLoadAbility;
        else if (type == "cycle")
            return new SkillCycle;
        else if (type == "spell-steal")
            return new SkillSpellSteal;
        else if (type == "passive")
            return new SkillPassive;
        else if (type == "multicast")
            return new SkillMulticast;
        else if (type == "sacrifice")
            return new SkillSacrifice;
        else if (type == "merchant-travel")
            return new SkillMerchantTravel;
        else if (type == "random-cast")
            return new SkillRandomCast;
        else if (type == "simulcast")
            return new SkillSimulcast;
        else if (type == "metamorphosis")
            return new SkillMetamorphosis;
        else if (type == "weapon")
            return new SkillWeapon;
        else if (type == "adaptive-cast")
            return new SkillAdaptiveCast;
        else if (type == "stackable-cast")
            return new SkillStackableCast;
        else if (type == "animate-dead")
            return new SkillAnimateDead;
        else if (type == "consecutive-cast")
            return new SkillConsecutiveCast;
        else if (type == "lockpicking")
            return new SkillLockpicking;
        else if (type == "ambush")
            return new SkillAmbush;
        else if (type == "substitution")
            return new SkillSubstitution;
        else if (type == "summon-move")
            return new SkillSummonMove;
        else if (type == "item-spawn")
            return new SkillItemSpawn;
        else if (type == "steal-weapon")
            return new SkillStealWeapon;
        else if (type == "trigger-event")
            return new SkillTriggerEvent;

        return nullptr;
    }
}
