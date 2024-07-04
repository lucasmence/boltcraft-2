#include "../player/player.hpp"

#pragma once

#ifndef PLAYERLIB_HPP
#define PLAYERLIB_HPP

class Manager;

namespace playerLib
{
    int getGold(Manager* manager, int player);
    int addGold(Manager* manager, int player, int gold);
    Player* getPlayer(Manager* manager, int id);
}

#endif
