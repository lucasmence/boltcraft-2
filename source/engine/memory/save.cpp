#include "save.hpp"
#include "../library/mathLib.hpp"
#include "../library/textLib.hpp"
#include "../manager.hpp"
#include <fstream>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

namespace save
{
    std::vector<SaveData> getSaveList(Manager *manager)
    {
        std::vector<SaveData> saveList;
        saveList.clear();

        boost::filesystem::path path = boost::filesystem::current_path() /= "saves";
        boost::filesystem::directory_iterator iterator{path};

        std::list<std::string> listFiles;
        listFiles.clear();

        while (iterator != boost::filesystem::directory_iterator{})
        {
            std::ostringstream stringStreamFile;
            stringStreamFile << *iterator++;
            std::string filename = TextLib::getString(stringStreamFile.str());
            if (boost::filesystem::path(filename).extension().string() == ".json")
                listFiles.emplace_back(boost::filesystem::path(filename).stem().string() + boost::filesystem::path(filename).extension().string());
        }

        int index = 0;
        for (auto &filename : listFiles)
        {
            json file = Json::loadFromFile("saves/" + filename);

            SaveData saveData;
            saveData.id = boost::lexical_cast<std::string>(index);
            saveData.filename = filename;
            saveData.dateTime = Json::getString(file.value("datetime", ""));
            saveData.playerName = Json::getString(file.value("player-name", ""));
            saveData.stageName = Json::getString(file["map"].value("current-stage", "")); 
            saveData.seed = file.value("seed", 0);
            saveData.hardcore = file.value("hardcore", false);
            saveData.starterItems = file.value("starter-items", false);
            saveData.stageLevel = file.value("stage-level", 1);

            for (int fieldIndex = 0; fieldIndex < file["unit"].size(); fieldIndex++)
                if (file["unit"][fieldIndex].value("hero", false))
                {
                    saveData.heroName = Json::getString(file["unit"][fieldIndex].value("file", ""));
                    saveData.level = boost::lexical_cast<std::string>(file["unit"][fieldIndex].value("stats-level", 1));
                    break;
                }

            if (validateSave(saveData))
            {
                saveList.emplace_back(saveData);
                index++;
            }

            file.clear();
        }

        listFiles.clear();
           
        return saveList;
    }

    bool newGame(Manager *manager, std::string playerName, std::string heroName, std::string stageName)
    {
        manager->savefile = boost::lexical_cast<std::string>(MathLib::getRandomNumber(10000,999999)) + "-" + TextLib::getCurrentDateTime() + ".json";
        manager->stageName = stageName;
        manager->worldMap->stageLevel = 1;

        json file;

        file["datetime"] = TextLib::getCurrentDateTime();
        file["player-name"] = playerName;
        file["seed"] = manager->worldMap->seed;
        file["hardcore"] = manager->globalSettings.hardcore;
        file["game-mode"] = manager->globalSettings.gameMode;
        file["stage-level"] = 1;
        file["exit"] = manager->worldMap->exit;
        file["map"]["current-stage"] = stageName;
        file["gold"] = 0;
        file["starter-items"] = true;

        file["unit"][0]["file"] = heroName;
        file["unit"][0]["hero"] = true;
        file["unit"][0]["stats-reset"] = true;

        std::ofstream fileStream("saves/" + manager->savefile);
        fileStream << file;
        fileStream.close();

        for (auto& player : manager->players)
            player->gold = 0;

        return true;
    }

    bool saveGame(Manager *manager)
    {
        if (manager->savefile == "")
            return false;

        std::string filename = manager->savefile;

        std::vector<Unit*> units;
        std::vector<StatsTransition*> unitsStats;
        units.clear();
        unitsStats.clear();

        json file;

        int playerId = -1;

        for (auto &player : manager->players)
            if (player->type == playerType::ptHuman && playerId == -1)
            {
                playerId = player->id;
                file["gold"] = player->gold;
                
                file["timePlayed"] = player->statistics.timePlayed;
                file["damageDealt"] = player->statistics.damageDealt;
                file["damageCriticalDealt"] = player->statistics.damageCriticalDealt;
                file["damageTaken"] = player->statistics.damageTaken;
                file["shieldGenerated"] = player->statistics.shieldGenerated;
                file["shieldDamageAbsorbed"] = player->statistics.shieldDamageAbsorbed;
                file["physicalDamageDealt"] = player->statistics.physicalDamageDealt;
                file["physicalDamageCriticalDealt"] = player->statistics.physicalDamageCriticalDealt;
                file["physicalDamageTaken"] = player->statistics.physicalDamageTaken;
                file["magicalDamageDealt"] = player->statistics.magicalDamageDealt;
                file["magicalDamageCriticalDealt"] = player->statistics.magicalDamageCriticalDealt;
                file["magicalDamageTaken"] = player->statistics.magicalDamageTaken;
                file["pureDamageDealt"] = player->statistics.pureDamageDealt;
                file["pureDamageTaken"] = player->statistics.pureDamageTaken;
                file["healthHealed"] = player->statistics.healthHealed;
                file["enemiesKilled"] = player->statistics.enemiesKilled;
                file["distanceTravelled"] = player->statistics.distanceTravelled;
                file["spellsCast"] = player->statistics.spellsCast;
                file["itemsPicked"] = player->statistics.itemsPicked;
                file["itemsUsed"] = player->statistics.itemsUsed;
                file["totalGoldSum"] = player->statistics.totalGoldSum;
                file["totalGoldSpent"] = player->statistics.totalGoldSpent;
                file["totalItemsPurchased"] = player->statistics.totalItemsPurchased;
                file["totalItemsSold"] = player->statistics.totalItemsSold;

                /*for (auto& data : player->statistics.customData)
                    if (data.value)
                        file["custom-data"][data.field] = data.value;*/

                int itemIndex = 0;
                for (auto& ability : player->storage->listAbilities)
                {
                    file["storage"]["abilities"][itemIndex]["value"] = ability->filename;
                    itemIndex++;
                }

                itemIndex = 0;
                for (auto& passive : player->storage->listPassives)
                {
                    file["storage"]["passives"][itemIndex]["value"] = passive->filename;
                    itemIndex++;
                }

                itemIndex = 0;
                for (auto& item : player->storage->listItems)
                    if (item->saveAllowed)
                    {
                        file["storage"]["items"][itemIndex]["value"] = item->filename;
                        file["storage"]["items"][itemIndex]["stack"] = item->stack;
                        itemIndex++;
                    }

                player->storage->unload();
            }

        for (auto& unit : manager->units)
        {
            if (unit->hero && unit->summoner)
            {
                unit->summoner->hero = true;
                unit->summoner->setName("hero");
                unit->setName("none");
                unit->hero = false;

                for (auto& item : unit->inventory->items)
                {
                    item->dropped = true;
                    item->picked = false;
                    item->pick(unit->summoner->inventory);
                }

                unit->inventory->items.clear();
            }
        }
               
        for (auto &unit : manager->units)
            if (unit->owner == playerId && (unit->hero || unit->intelligence->follower || unit->companion))
            {
                Unit* target = unit;

                units.emplace_back(target);
                for (auto &statsIndex : manager->transitionStats)
                    if (statsIndex->index == target->index)
                        unitsStats.emplace_back(statsIndex);
            }

        int unitIndex = 0;

        for (auto &unit : units)
        {                
            file["unit"][unitIndex]["file"] = unit->originFile;
            file["unit"][unitIndex]["hero"] = unit->hero;
            file["unit"][unitIndex]["follower"] = unit->intelligence->follower;
            file["unit"][unitIndex]["stats-health"] = (int)unit->stats->health;
            file["unit"][unitIndex]["stats-shield"] = (int)unit->stats->shield;
            file["unit"][unitIndex]["stats-energy"] = (int)unit->stats->energy;
            file["unit"][unitIndex]["stats-food"] = (int)unit->stats->food;
            file["unit"][unitIndex]["stats-experience"] = unit->stats->experience;
            file["unit"][unitIndex]["stats-level"] = unit->stats->level;
            file["unit"][unitIndex]["stats-summoned-group-id"] = unit->summonedGroupId;
            file["unit"][unitIndex]["stats-reset"] = false;
            file["unit"][unitIndex]["attribute-percent"] = unit->attributePercent;

            if (unit->hero && unit->label != nullptr)
                file["player-name"] = unit->label->getString();

            if (!unit->hero)
                file["unit"][unitIndex]["stats-health-max"] = (int)unit->stats->healthMax;

            if (unit->temporary && unit->temporaryTimeMax > 0.f)
                file["unit"][unitIndex]["stats-duration"] = unit->temporaryTimeMax - unit->temporaryTime;

            int itemIndex = 0;
            for (auto &item : unit->inventory->items)
                if (item->saveAllowed)
                {
                    file["unit"][unitIndex]["item"][itemIndex]["value"] = item->filename;
                    file["unit"][unitIndex]["item"][itemIndex]["stack"] = item->stack;
                    file["unit"][unitIndex]["item"][itemIndex]["storage-allowed"] = item->storageAllowed;
                    file["unit"][unitIndex]["item"][itemIndex]["worthless"] = item->worthless;
                    itemIndex++;
                }

            itemIndex = 0;
            for (auto& ability : unit->abilities)
                if (ability->saveOnFile)
                {
                    file["unit"][unitIndex]["cooldown"]["ability-" + ability->getName()] = ability->cooldownTime;
                
                    if (!ability->permanent)
                    {
                        file["unit"][unitIndex]["abilities"][itemIndex]["value"] = ability->filename;
                        file["unit"][unitIndex]["abilities"][itemIndex]["hotkey"] = ability->hotkey;
                        itemIndex++;
                    }  
                }

            itemIndex = 0;
            for (auto& skillTreeItem : unit->skillTreeChoosen)
            {
                file["unit"][unitIndex]["skill-tree"][itemIndex]["value"] = skillTreeItem;
                itemIndex++;     
            }

            itemIndex = 0;
            for (auto& passiveTreeItem : unit->passiveTreeChoosen)
            {
                file["unit"][unitIndex]["passive-tree"][itemIndex]["value"] = passiveTreeItem;
                itemIndex++;
            }
                
            for (auto &item : unit->inventory->items)
                if (item->ability != nullptr)
                    file["unit"][unitIndex]["cooldown"]["item-" + item->getName()] = item->ability->cooldownTime;

            itemIndex = 0;
            for (auto& passive : unit->passives)
            {
                file["unit"][unitIndex]["cooldown"]["passive-" + passive->getName()] = passive->cooldownTime;

                if (!passive->permanent)
                {
                    file["unit"][unitIndex]["passives"][itemIndex]["value"] = passive->filename;
                    itemIndex++;
                }
            }      

            for (auto& saveDataGeneralIndex : manager->saveDataGeneralList)
                if (saveDataGeneralIndex.id == unit->getId())
                {
                    file["unit"][unitIndex]["data-general"][saveDataGeneralIndex.key]["string-value"] = saveDataGeneralIndex.stringValue;
                    file["unit"][unitIndex]["data-general"][saveDataGeneralIndex.key]["int-value"] = saveDataGeneralIndex.intValue;
                    file["unit"][unitIndex]["data-general"][saveDataGeneralIndex.key]["float-value"] = saveDataGeneralIndex.floatValue;
                }

            unitIndex++;
        }

        file["map"]["current-stage"] = manager->stageName;
        file["map"]["current-spawner-index"] = manager->spawnerIndex;
        file["seed"] = manager->worldMap->seed;
        file["hardcore"] = manager->globalSettings.hardcore;
        file["game-mode"] = manager->globalSettings.gameMode;
        file["stage-level"] = manager->worldMap->stageLevel;
        file["exit"] = manager->worldMap->exit;
        file["starter-items"] = false;

        int mapIndex = 0;
        if (manager->globalSettings.saveStages)
            for (auto &mapSave : manager->mapsSave)
            {
                file["maps"][mapIndex]["name"] = mapSave->name;

                int unitIndex = 0;
                for (auto &mapUnit : mapSave->units)
                {
                    file["maps"][mapIndex]["units"][unitIndex]["name"] = mapUnit->name;
                    file["maps"][mapIndex]["units"][unitIndex]["position"]["x"] = mapUnit->position.x;
                    file["maps"][mapIndex]["units"][unitIndex]["position"]["y"] = mapUnit->position.y;
                    file["maps"][mapIndex]["units"][unitIndex]["owner"] = mapUnit->owner;
                    file["maps"][mapIndex]["units"][unitIndex]["health"] = mapUnit->health;
                    file["maps"][mapIndex]["units"][unitIndex]["general"] = true;
                
                    int itemDropIndex = 0;
                    for (auto& itemDrop : mapUnit->itemDrops)
                    {
                        file["maps"][mapIndex]["units"][unitIndex]["item-drops"][itemDropIndex]["value"] = itemDrop;
                        itemDropIndex++;
                    }
                    
                    unitIndex++;
                }

                int itemIndex = 0;
                for (auto &mapItem : mapSave->items)
                {
                    file["maps"][mapIndex]["items"][itemIndex]["name"] = mapItem->name;
                    file["maps"][mapIndex]["items"][itemIndex]["position"]["x"] = mapItem->position.x;
                    file["maps"][mapIndex]["items"][itemIndex]["position"]["y"] = mapItem->position.y;
                    file["maps"][mapIndex]["items"][itemIndex]["cooldown"] = mapItem->cooldown;
                    file["maps"][mapIndex]["items"][itemIndex]["stack"] = mapItem->stack;
                    itemIndex++;
                }

                int merchantIndex = 0;
                for (auto& mapMerchant : mapSave->merchants)
                {
                    file["maps"][mapIndex]["merchants"][merchantIndex]["name"] = mapMerchant->name;
                    file["maps"][mapIndex]["merchants"][merchantIndex]["gold"] = mapMerchant->gold;
                    file["maps"][mapIndex]["merchants"][merchantIndex]["items-brought"] = mapMerchant->itemsBrought;
                    file["maps"][mapIndex]["merchants"][merchantIndex]["position"]["x"] = mapMerchant->position.x;
                    file["maps"][mapIndex]["merchants"][merchantIndex]["position"]["y"] = mapMerchant->position.y;

                    int merchantItemIndex = 0;
                    for (auto& item : mapMerchant->stock)
                    {
                        file["maps"][mapIndex]["merchants"][merchantIndex]["items"][merchantItemIndex]["value"] = item;
                        merchantItemIndex++;
                    }
                      
                    merchantIndex++;
                }

                int triggerIndex = 0;
                for (auto& activatedTrigger : mapSave->activatedTriggers)
                {
                    file["maps"][mapIndex]["triggers"][triggerIndex]["enabled"] = activatedTrigger;
                    triggerIndex++;
                }

                mapIndex++;
            }

        int variableIndex = 0;
        for (auto& globalVariable : manager->globalVariables)
        {
            file["global-variables"][variableIndex]["name"] = globalVariable.name;
            file["global-variables"][variableIndex]["value"] = globalVariable.value;
            variableIndex++;
        }

        file["datetime"] = TextLib::getCurrentDateTime();

        std::ofstream fileStream("saves/" + filename);
        fileStream << file;

        unitsStats.clear();
        units.clear();

        return true;
    }

    bool loadGameWorld(Manager *manager, std::string filename)
    {
        if (filename == "")
            filename = manager->savefile;

        if (filename == "")
            return false;

        for (auto& player : manager->players)
            player->gold = 0;

        manager->globalVariables.clear();

        json file = Json::loadFromFile("saves/" + filename);

        manager->stageName = Json::getString(file["map"].value("current-stage", ""));
        manager->savefile = filename;
        manager->globalSettings.gameMode = file.value("game-mode", "");
        manager->worldMap->seed = file.value("seed", 0);
        manager->globalSettings.hardcore = file.value("hardcore", false);
        manager->worldMap->stageLevel = file.value("stage-level", 1);
        manager->worldMap->exit = Json::getString(file.value("exit", ""));

        for (int index = 0; index < file["maps"].size(); index++)
        {
            MapSave *mapSave = new MapSave;
            mapSave->name = Json::getString(file["maps"][index].value("name", ""));
            mapSave->time = 0.f;
            mapSave->timeMax = 0.f;

            for (int itemIndex = 0; itemIndex < file["maps"][index]["items"].size(); itemIndex++)
            {
                MapItem *mapItem = new MapItem;
                mapItem->name = Json::getString(file["maps"][index]["items"][itemIndex].value("name", ""));
                mapItem->position = sf::Vector2f(file["maps"][index]["items"][itemIndex]["position"].value("x", 0.f),
                                                 file["maps"][index]["items"][itemIndex]["position"].value("y", 0.f));
                mapItem->cooldown = file["maps"][index]["items"][itemIndex].value("cooldown", 0.f);
                mapItem->stack = file["maps"][index]["items"][itemIndex].value("stack", 1);
                mapSave->items.emplace_back(mapItem);
            }

            for (int merchantIndex = 0; merchantIndex < file["maps"][index]["merchants"].size(); merchantIndex++)
            {
                MapMerchant* mapMerchant = new MapMerchant;
                mapMerchant->name = Json::getString(file["maps"][index]["merchants"][merchantIndex].value("name", ""));
                mapMerchant->gold = file["maps"][index]["merchants"][merchantIndex].value("gold", 0);
                mapMerchant->itemsBrought = file["maps"][index]["merchants"][merchantIndex].value("items-brought", 0);
                mapMerchant->position = sf::Vector2f(file["maps"][index]["merchants"][merchantIndex]["position"].value("x", 0.f),
                                                     file["maps"][index]["merchants"][merchantIndex]["position"].value("y", 0.f));

                for (int itemIndex = 0; itemIndex < file["maps"][index]["merchants"][merchantIndex]["items"].size(); itemIndex++)
                    mapMerchant->stock.emplace_back(file["maps"][index]["merchants"][merchantIndex]["items"][itemIndex].value("value", ""));

                mapSave->merchants.emplace_back(mapMerchant);
            }

            for (int triggerIndex = 0; triggerIndex < file["maps"][index]["triggers"].size(); triggerIndex++)
                mapSave->activatedTriggers.push_back(file["maps"][index]["triggers"][triggerIndex].value("enabled", true));

            for (int unitIndex = 0; unitIndex < file["maps"][index]["units"].size(); unitIndex++)
            {
                MapUnit *mapUnit = new MapUnit;
                mapUnit->name = Json::getString(file["maps"][index]["units"][unitIndex].value("name", ""));
                mapUnit->position = sf::Vector2f(file["maps"][index]["units"][unitIndex]["position"].value("x", 0.f),
                                                 file["maps"][index]["units"][unitIndex]["position"].value("y", 0.f));;
                mapUnit->owner = file["maps"][index]["units"][unitIndex].value("owner", 0);
                mapUnit->health = file["maps"][index]["units"][unitIndex].value("health", 1.f);

                for (int itemDropIndex = 0; itemDropIndex < file["maps"][index]["units"][unitIndex]["item-drops"].size(); itemDropIndex++)
                    mapUnit->itemDrops.emplace_back(file["maps"][index]["units"][unitIndex]["item-drops"][itemDropIndex].value("value", ""));

                mapSave->units.emplace_back(mapUnit);
            }

            mapSave->enabled = true;
            manager->mapsSave.emplace_back(mapSave);
        }

        for (int index = 0; index < file["global-variables"].size(); index++)
        {
            GlobalVariable globalVariable = { file["global-variables"][index].value("name", ""), file["global-variables"][index].value("value", false) };
            manager->globalVariables.emplace_back(globalVariable);
        }

        std::string mapname = "maps/" + manager->stageName;
        for (auto &mapSave : manager->mapsSave)
            if (!manager->useMapSave && mapSave->name == mapname && mapSave->enabled)
                manager->useMapSave = true;

        manager->spawnerIndex = file["map"].value("current-spawner-index", 0);
        manager->worldMap->loadMap(*manager, "maps/" + manager->stageName);
        manager->applyTransition();
        manager->useMapSave = false;
        manager->loadHud();

        file.clear();

        return true;
    }

    bool loadGamePlayer(Manager *manager)
    {
        bool portalFound = false;

        sf::Vector2f playerSpawner;

        for (auto &portal : manager->portals)
            if (!portalFound && ((portal->defaultPortal && manager->spawnerIndex == 0) ||
                                 (portal->index == manager->spawnerIndex && manager->spawnerIndex > 0)))
            {
                portalFound = true;
                playerSpawner = sf::Vector2f(portal->region.left,portal->region.top);
                break;
            }

        if (!portalFound)
            return false;

        json file = Json::loadFromFile("saves/" + manager->savefile);

        Unit *hero = nullptr;

        int idPlayer = 1;

        for (auto &player : manager->players)
            if (player->id == idPlayer)
            {
                player->gold = file.value("gold", 0);

                player->statistics.timePlayed = file.value("timePlayed", 0.f);
                player->statistics.damageDealt = file.value("damageDealt", 0.f);
                player->statistics.damageCriticalDealt = file.value("damageCriticalDealt", 0.f);
                player->statistics.damageTaken = file.value("damageTaken", 0.f);
                player->statistics.shieldGenerated = file.value("shieldGenerated", 0.f);
                player->statistics.shieldDamageAbsorbed = file.value("shieldDamageAbsorbed", 0.f);
                player->statistics.physicalDamageDealt = file.value("physicalDamageDealt", 0.f);
                player->statistics.physicalDamageCriticalDealt = file.value("physicalDamageCriticalDealt", 0.f);
                player->statistics.physicalDamageTaken = file.value("physicalDamageTaken", 0.f);
                player->statistics.magicalDamageDealt = file.value("magicalDamageDealt", 0.f);
                player->statistics.magicalDamageCriticalDealt = file.value("magicalDamageCriticalDealt", 0.f);
                player->statistics.magicalDamageTaken = file.value("magicalDamageTaken", 0.f);
                player->statistics.pureDamageDealt = file.value("pureDamageDealt", 0.f);
                player->statistics.pureDamageTaken = file.value("pureDamageTaken", 0.f);
                player->statistics.healthHealed = file.value("healthHealed", 0.f);
                player->statistics.enemiesKilled = file.value("enemiesKilled", 0.f);
                player->statistics.distanceTravelled = file.value("distanceTravelled", 0.f);
                player->statistics.spellsCast = file.value("spellsCast", 0.f);
                player->statistics.itemsPicked = file.value("itemsPicked", 0.f);
                player->statistics.itemsUsed = file.value("itemsUsed", 0.f);
                player->statistics.totalGoldSum = file.value("totalGoldSum", 0.f);
                player->statistics.totalGoldSpent = file.value("totalGoldSpent", 0.f);
                player->statistics.totalItemsPurchased = file.value("totalItemsPurchased", 0.f);
                player->statistics.totalItemsSold = file.value("totalItemsSold", 0.f);

                for (auto& data : file["custom-data"].items())
                    player->statistics.addCustomField(data.key(), data.value());

                player->storage->unload();

                for (int fieldIndex = 0; fieldIndex < file["storage"]["items"].size(); fieldIndex++)
                {
                    Item* item = (Item*)player->storage->loadItem(file["storage"]["items"][fieldIndex]["value"], StorageItemType::sitItem);
                    if (item != nullptr)
                        item->stack = file["storage"]["items"][fieldIndex]["stack"];
                } 

                for (int fieldIndex = 0; fieldIndex < file["storage"]["abilities"].size(); fieldIndex++)
                    player->storage->loadItem(file["storage"]["abilities"][fieldIndex]["value"], StorageItemType::sitAbility);

                for (int fieldIndex = 0; fieldIndex < file["storage"]["passives"].size(); fieldIndex++)
                    player->storage->loadItem(file["storage"]["passives"][fieldIndex]["value"], StorageItemType::sitPassive);

                break;
            }

        for (int fieldIndex = 0; fieldIndex < file["unit"].size(); fieldIndex++)
        {
            Unit *unit = new Unit(Json::getString(file["unit"][fieldIndex].value("file", "")),
                                  playerSpawner,
                                  idPlayer,
                                  manager,
                                  true, 
                                  file["unit"][fieldIndex].value("hero", false) ? file.value("starter-items", false) : false);

            unit->hero = file["unit"][fieldIndex].value("hero", false);

            if (unit->hero)
            {
                hero = unit;
                unit->updateLabel(Json::getString(file.value("player-name", "")));
                unit->setName("hero");
                unit->movement->usePath = false;
                unit->movement->pathManager.pathShow = true;
  
                for (auto &unitIndex : manager->units)
                    if (unitIndex->owner == hero->owner && (unitIndex->intelligence->follower || unitIndex->companion))
                    {
                        unitIndex->attributePercent = file["unit"][fieldIndex].value("attribute-percent", 1.f);
                        unitIndex->intelligence->targetFollow = unitIndex->intelligence->follower ? hero : nullptr;
                        unitIndex->summoner = hero;
                        unitIndex->diesWithSummoner = true;
                        unitIndex->summoned = true;
                        Stats::copyAttributes(hero->stats, unitIndex->stats);
                    }       
            }
            else
                unit->stats->healthMax = file["unit"][fieldIndex].value("stats-health-max", unit->stats->healthMax);

            if ((file["unit"][fieldIndex].value("follower", false) || unit->companion) && hero != nullptr)
            {
                unit->attributePercent = file["unit"][fieldIndex].value("attribute-percent", 1.f);
                if (file["unit"][fieldIndex].value("follower", false))
                {
                    unit->intelligence->follower = true;
                    unit->intelligence->targetFollow = hero;
                }
                unit->summoned = true;
                unit->summoner = hero;
                unit->diesWithSummoner = true;
                Stats::copyAttributes(hero->stats, unit->stats, true, unit->attributePercent);
                unit->stats->criticalChance += hero->stats->criticalChance * unit->attributePercent;
            }
            else if (file["unit"][fieldIndex].value("follower", false))
                unit->intelligence->follower = true;

            unit->temporaryTimeMax = file["unit"][fieldIndex].value("stats-duration", 0.f);
            unit->temporary = (unit->temporaryTimeMax > 0.f);

            for (int itemIndex = 0; itemIndex < file["unit"][fieldIndex]["item"].size(); itemIndex++)
                if (file["unit"][fieldIndex]["item"][itemIndex].value("value", "") != "")
                {
                    Item *item = new Item(file["unit"][fieldIndex]["item"][itemIndex].value("value", ""),
                                          unit->model->getPosition(PositionRegion::prDefault),
                                          manager);

                    item->pick(unit->inventory);
                    item->stack = file["unit"][fieldIndex]["item"][itemIndex].value("stack", 1);
                    item->storageAllowed = file["unit"][fieldIndex]["item"][itemIndex].value("storage-allowed", true);
                    item->worthless = file["unit"][fieldIndex]["item"][itemIndex].value("worthless", false);
                    if (item->worthless)
                        item->setWorthless();

                    manager->addItem(*item);
                }

            if (!file["unit"][fieldIndex].value("stats-reset", false))
            {
                unit->stats->health = file["unit"][fieldIndex].value("stats-health", 0.f);
                unit->stats->shield = file["unit"][fieldIndex].value("stats-shield", 0.f);
                unit->stats->energy = file["unit"][fieldIndex].value("stats-energy", 0.f);
                unit->stats->food = file["unit"][fieldIndex].value("stats-food", 0.f);
                unit->stats->experience = file["unit"][fieldIndex].value("stats-experience", 0);
                unit->stats->level = file["unit"][fieldIndex].value("stats-level", 1);
                unit->summonedGroupId = file["unit"][fieldIndex].value("stats-summoned-group-id", "");
                unit->summoned = (unit->summonedGroupId != "");
            }

            for (int abilityIndex = 0; abilityIndex < file["unit"][fieldIndex]["abilities"].size(); abilityIndex++)
                unit->loadAbility(Json::getString(file["unit"][fieldIndex]["abilities"][abilityIndex].value("value","")),
                                  file["unit"][fieldIndex]["abilities"][abilityIndex].value("hotkey", -1), 
                                  false, true);

            for (int skillTreeItemIndex = 0; skillTreeItemIndex < file["unit"][fieldIndex]["skill-tree"].size(); skillTreeItemIndex++)
                unit->skillTreeChoosen.emplace_back(file["unit"][fieldIndex]["skill-tree"][skillTreeItemIndex].value("value", 0));

            for (int passiveTreeItemIndex = 0; passiveTreeItemIndex < file["unit"][fieldIndex]["passive-tree"].size(); passiveTreeItemIndex++)
                unit->passiveTreeChoosen.emplace_back(file["unit"][fieldIndex]["passive-tree"][passiveTreeItemIndex].value("value", 0));

            for (int abilityIndex = 0; abilityIndex < file["unit"][fieldIndex]["passives"].size(); abilityIndex++)
                unit->loadPassive(Json::getString(file["unit"][fieldIndex]["passives"][abilityIndex].value("value", "")));

            for (auto &cooldown : file["unit"][fieldIndex]["cooldown"].items())
            {
                for (auto &ability : unit->abilities)
                    if (Json::getString(cooldown.key()) == "ability-" + ability->getName())
                        ability->cooldownTime = cooldown.value();

                for (auto &item : unit->inventory->items)
                    if (item->useAbility && item->ability != nullptr)
                        if (Json::getString(cooldown.key()) == "item-" + item->ability->getName())
                            item->ability->cooldownTime = cooldown.value();

                for (auto & passive : unit->passives)
                    if (Json::getString(cooldown.key()) == "passive-" + passive->getName())
                        passive->cooldownTime = cooldown.value();
            }

            manager->addUnit(*unit);

            for (auto& loadDataGeneral : file["unit"][fieldIndex]["data-general"].items())
                for (auto& loadDataGeneralIndex : file["unit"][fieldIndex]["data-general"][loadDataGeneral.key()].items())
                    saveDataGeneral(manager, SaveDataGeneral{unit->getId(),
                                                             loadDataGeneral.key(),
                                                             file["unit"][fieldIndex]["data-general"][loadDataGeneral.key()].value("string-value", ""),
                                                             file["unit"][fieldIndex]["data-general"][loadDataGeneral.key()].value("int-value", 0),
                                                             file["unit"][fieldIndex]["data-general"][loadDataGeneral.key()].value("float-value", 0.f) });

        }
        file.clear();
        return true;
    }

    bool deleteSave(std::string filename)
    {
        std::string prePath = "saves/" + filename;
        boost::filesystem::path path = boost::filesystem::current_path() /= prePath;
        boost::filesystem::remove(path);
        return true;
    }

    bool validateSave(SaveData save)
    {
        if (save.playerName == "" || save.heroName == "" || save.stageName == "" || save.dateTime == "" || save.filename == "")
            return false;
            
        return true;
    }

    bool saveDataGeneral(Manager *manager, SaveDataGeneral saveDataGeneralValue)
    {
        for (auto& saveDataGeneralIndex : manager->saveDataGeneralList)
            if (saveDataGeneralIndex.key == saveDataGeneralValue.key)
            {
                saveDataGeneralIndex = saveDataGeneralValue;
                return true;
            }
        manager->saveDataGeneralList.push_back(saveDataGeneralValue);
        return true;
    }

    SaveDataGeneral loadDataGeneral(Manager* manager, std::string key)
    {
        for (auto& saveDataGeneralIndex : manager->saveDataGeneralList)
            if (saveDataGeneralIndex.key == key)
                return saveDataGeneralIndex;
        return SaveDataGeneral{0, "", "", 0, 0.f};
    }
}
