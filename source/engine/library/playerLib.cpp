#include "playerLib.hpp"
#include "../manager.hpp"
#include <iostream>

namespace playerLib
{
    int getGold(Manager* manager, int player)
    {
        for (auto& playerIndex : manager->players)
            if (playerIndex->id == player)
                return playerIndex->gold;
        return 0;
    }

    int addGold(Manager* manager, int player, int gold)
    {
        for (auto& playerIndex : manager->players)
            if (playerIndex->id == player)
            {
                if (gold > 0)
                    playerIndex->statistics.totalGoldSum += gold;
                playerIndex->gold += gold;
                return playerIndex->gold;
            }
                
        return 0;
    }

    Player* getPlayer(Manager* manager, int id)
    {
        for (auto& player : manager->players)
            if (player->id == id)
                return player;

        return nullptr;
    }
}
