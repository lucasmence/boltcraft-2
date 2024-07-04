#include <string>

#pragma once

class Manager;

#ifndef ACHIEVEMENTS_HPP
#define ACHIEVEMENTS_HPP

namespace achievements
{
    enum class achievementType {atDefault, atCustomMaps, atEndgame, atItem, atStatistics, atMerchant, atFinal, atAbility};

    bool checkSteam(Manager* manager);
    bool checkAchievements(Manager *manager, achievementType type = achievementType::atDefault);
    bool resetAllAchievements(Manager* manager);
	bool unlockAchievement(Manager* manager, std::string name);
}

#endif
