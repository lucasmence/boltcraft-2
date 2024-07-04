#include <iostream>
#include <string>
#include <vector>
#include "json.hpp"

#pragma once

#ifndef MAPLIB_HPP
#define MAPLIB_HPP

class Manager;

namespace mapLib
{
    struct MapData
    {
        std::string id;
        std::string filename;
        std::string caption;
        std::string version;
    };

    std::vector<MapData> getCustomMapList(Manager *manager);
    bool validateCustomMap(MapData map);
}

#endif

