#include <iostream>
#include <string>
#include <vector>
#include "../library/json.hpp"

#pragma once

#ifndef SAVE_HPP
#define SAVE_HPP

class Manager;

namespace save
{
    struct SaveData
    {
        std::string id;
        std::string playerName;
        std::string heroName;
        std::string level;
        std::string stageName;
        std::string dateTime;
        std::string filename;
        bool starterItems;
        bool hardcore;
        int seed;
        int stageLevel;
    };

    struct SaveDataGeneral
    {
        int id;
        std::string key;
        std::string stringValue;
        int intValue;
        float floatValue;
    };

    std::vector<SaveData> getSaveList(Manager *manager);
    bool newGame(Manager *manager, std::string playerName, std::string heroName, std::string stageName);
    bool saveGame(Manager *manager);
    bool loadGameWorld(Manager *manager, std::string filename = "");
    bool loadGamePlayer(Manager *manager);
    bool deleteSave(std::string filename);
    bool validateSave(SaveData save);
    bool saveDataGeneral(Manager* manager, SaveDataGeneral saveDataGeneralValue);
    SaveDataGeneral loadDataGeneral(Manager* manager, std:: string key);
}

#endif

