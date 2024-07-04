#include "achievements.hpp"
#include "../manager.hpp"

namespace achievements
{
    bool checkSteam(Manager* manager)
    {
        if (!manager)
            return false;

        if (!manager->globalSettings.steam)
            return false;

        if (!manager->m_pSteamUserStats)
            manager->m_pSteamUserStats = SteamUserStats();     

        return true;
    }

    bool checkAchievements(Manager* manager, achievementType type)
    {
        if (!checkSteam(manager))
            return false;

        switch (type)
        {
            case (achievementType::atDefault):
            {
                if (manager->getGlobalVariable("boss-1"))
                    unlockAchievement(manager, "ACH_001_COURTYARD");
                if (manager->getGlobalVariable("boss-2"))
                    unlockAchievement(manager, "ACH_002_FOREST");
                if (manager->getGlobalVariable("boss-3"))
                    unlockAchievement(manager, "ACH_003_FREEZER");
                if (manager->getGlobalVariable("lab-boss-2"))
                    unlockAchievement(manager, "ACH_004_LAB");
                if (manager->getGlobalVariable("cave-boss"))
                    unlockAchievement(manager, "ACH_005_CAVE");
                if (manager->getGlobalVariable("boss-6"))
                    unlockAchievement(manager, "ACH_006_SANCTUARY");
                if (manager->getGlobalVariable("tutorial"))
                    unlockAchievement(manager, "ACH_007_TUTORIAL");
                if (manager->getGlobalVariable("village"))
                    unlockAchievement(manager, "ACH_012_VILLAGE");
                if (manager->getGlobalVariable("boss-secret"))
                    unlockAchievement(manager, "ACH_013_SECRET_BOSS");
                if (manager->getGlobalVariable("all-levers"))
                    unlockAchievement(manager, "ACH_016_LEVERS");
                if (manager->getGlobalVariable("artifact"))
                    unlockAchievement(manager, "ACH_017_ARTIFACT");
                break;
            }
            case (achievementType::atEndgame):
            {
                if (manager->getGlobalVariable("deathcaller"))
                    unlockAchievement(manager, "ACH_011_DEATHCALLER");
                if (manager->getGlobalVariable("alternate-ending"))
                    unlockAchievement(manager, "ACH_018_ALTERNATE_ENDING");
                if (manager->getGlobalVariable("no-item"))
                    unlockAchievement(manager, "ACH_019_NO_ITEM");
                break;
            }
            case (achievementType::atCustomMaps):
            {
                if (manager->getGlobalVariable("boss-run-begin"))
                    unlockAchievement(manager, "ACH_008_BOSS_RUN_BEGIN");
                if (manager->getGlobalVariable("boss-run-win"))
                    unlockAchievement(manager, "ACH_009_BOSS_RUN_WIN");
                if (manager->getGlobalVariable("sandbox"))
                    unlockAchievement(manager, "ACH_010_SANDBOX");
                break;
            }

            case (achievementType::atItem):
            {
                if (manager->temporaryContext == "imprisoned-soul")
                    unlockAchievement(manager, "ACH_014_IMP");
                if (manager->temporaryContext == "castle-clockwork")
                    unlockAchievement(manager, "ACH_015_CLOCKWORK");

                manager->temporaryContext = "";

                break;
            }

            case (achievementType::atStatistics):
            {
                if (manager->hud)
                    if (manager->hud->owner)
                    {
                        if (manager->hud->owner->stats->level >= 10)
                            unlockAchievement(manager, "ACH_020_LVL10");
                        if (manager->hud->owner->stats->level >= 20)
                            unlockAchievement(manager, "ACH_021_LVL20");
                        if (manager->hud->owner->stats->level >= 30)
                            unlockAchievement(manager, "ACH_022_LVL30");

                        if (manager->hud->owner->player->statistics.damageDealt >= 50000)
                            unlockAchievement(manager, "ACH_024_DAMAGE_NOVICE");
                        if (manager->hud->owner->player->statistics.damageDealt >= 100000)
                            unlockAchievement(manager, "ACH_025_DAMAGE_APPRENTICE");
                        if (manager->hud->owner->player->statistics.damageDealt >= 300000)
                            unlockAchievement(manager, "ACH_026_DAMAGE_ADVANCED");

                        if (manager->hud->owner->player->statistics.enemiesKilled >= 50)
                            unlockAchievement(manager, "ACH_027_ADVENTURER_NOVICE");
                        if (manager->hud->owner->player->statistics.enemiesKilled >= 100)
                            unlockAchievement(manager, "ACH_028_ADVENTURER_APPRENTICE");
                        if (manager->hud->owner->player->statistics.enemiesKilled >= 250)
                            unlockAchievement(manager, "ACH_029_ADVENTURER_ADVANCED");
                        if (manager->hud->owner->player->statistics.enemiesKilled >= 500)
                            unlockAchievement(manager, "ACH_030_ADVENTURER_MASTER");

                        if (manager->hud->owner->player->statistics.damageTaken >= 10000)
                            unlockAchievement(manager, "ACH_031_SURVIVOR_NOVICE");
                        if (manager->hud->owner->player->statistics.damageTaken >= 40000)
                            unlockAchievement(manager, "ACH_032_SURVIVOR_ADEPT");
                        if (manager->hud->owner->player->statistics.damageTaken >= 80000)
                            unlockAchievement(manager, "ACH_033_SURVIVOR_ADVANCED");

                        if (manager->hud->owner->player->statistics.damageCriticalDealt >= 10000)
                            unlockAchievement(manager, "ACH_034_OVERKILL");
                        if (manager->hud->owner->player->statistics.damageCriticalDealt >= 25000)
                            unlockAchievement(manager, "ACH_035_ANNIHILATION");

                        if (manager->hud->owner->player->statistics.distanceTravelled >= 300000)
                            unlockAchievement(manager, "ACH_036_TRAVELER_APPRENTICE");
                        if (manager->hud->owner->player->statistics.distanceTravelled >= 500000)
                            unlockAchievement(manager, "ACH_037_TRAVELER_ADVANCED");
                        if (manager->hud->owner->player->statistics.distanceTravelled >= 900000)
                            unlockAchievement(manager, "ACH_038_TRAVELER_MASTER");

                        if (manager->hud->owner->player->gold >= 30000)
                            unlockAchievement(manager, "ACH_039_INVESTOR");

                        if (manager->checkMapVisited("maps/campaign/21-lab-floor") && manager->hud->owner->player->statistics.timePlayed <= 1800)
                            unlockAchievement(manager, "ACH_053_SPEEDRUN");
                    }  

                if (manager->achievementData.spellburst)
                    unlockAchievement(manager, "ACH_040_SPELLBURSTER");
                if (manager->achievementData.mesmer)
                    unlockAchievement(manager, "ACH_054_MESMER");
                if (manager->achievementData.lavaDeath)
                    unlockAchievement(manager, "ACH_055_LAVA");
                if (manager->achievementData.reflect)
                    unlockAchievement(manager, "ACH_056_REFLECT");
                if (manager->achievementData.madnessTotemSpawn)
                    unlockAchievement(manager, "ACH_057_MADNESS_MULTIPLIER");
                if (manager->achievementData.madnessTotemKill)
                    unlockAchievement(manager, "ACH_058_MADNESS_TOTEM_KILL");

                break;
            }

            case (achievementType::atMerchant):
            {
                if (manager->hud)
                    if (manager->hud->merchant && manager->hud->checkActiveMerchant())
                    {
                        if (manager->hud->merchant->itemsBrought >= 8)
                            unlockAchievement(manager, "ACH_023_SHOP_DEALER");
                    }

                break;
            }

            case (achievementType::atFinal):
            {
                if (manager->hud)
                    if (manager->hud->owner)
                    {
                        if (manager->hud->owner->filename == "battlemage.json")
                            unlockAchievement(manager, "ACH_041_BATTLEMAGE");
                        else if (manager->hud->owner->filename == "marksman.json")
                            unlockAchievement(manager, "ACH_042_MARKSMAN");
                        else if (manager->hud->owner->filename == "warlock.json")
                            unlockAchievement(manager, "ACH_043_WARLOCK");

                        if (manager->hud->owner->checkPassives("earth-warrior"))
                            unlockAchievement(manager, "ACH_044_BATTLEMAGE_1");
                        else if (manager->hud->owner->checkPassives("kinetic-knight"))
                            unlockAchievement(manager, "ACH_045_BATTLEMAGE_2");
                        else if (manager->hud->owner->checkPassives("wind-traveler"))
                            unlockAchievement(manager, "ACH_046_BATTLEMAGE_3");

                        else if (manager->hud->owner->checkPassives("ranger"))
                            unlockAchievement(manager, "ACH_047_MARKSMAN_1");
                        else if (manager->hud->owner->checkPassives("seeker"))
                            unlockAchievement(manager, "ACH_048_MARKSMAN_2");
                        else if (manager->hud->owner->checkPassives("ghost"))
                            unlockAchievement(manager, "ACH_049_MARKSMAN_3");

                        else if (manager->hud->owner->checkPassives("shadowcaster"))
                            unlockAchievement(manager, "ACH_050_WARLOCK_1");
                        else if (manager->hud->owner->checkPassives("pyromancer"))
                            unlockAchievement(manager, "ACH_051_WARLOCK_2");
                        else if (manager->hud->owner->checkPassives("frostlord"))
                            unlockAchievement(manager, "ACH_052_WARLOCK_3");
                    }
                break;
            }

            case (achievementType::atAbility):
            {
                if (manager->temporaryContext == "madness-totem-lesser")
                    unlockAchievement(manager, "ACH_057_MADNESS_MULTIPLIER");

                manager->temporaryContext = "";
                break;
            }
        }

        return true;
    }

    bool resetAllAchievements(Manager* manager)
    {
        /*
        Disabled for security.
        if (!checkSteam(manager))
            return false;

        manager->m_pSteamUserStats->ResetAllStats(true);
        manager->m_pSteamUserStats->StoreStats();*/
        return true;
    }

    bool unlockAchievement(Manager* manager, std::string name)
    {
        if (!checkSteam(manager) || name == "")
            return false;

        manager->m_pSteamUserStats->SetAchievement(name.c_str());
        manager->m_pSteamUserStats->StoreStats();

        return true;
    }
}
