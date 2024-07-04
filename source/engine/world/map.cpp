#include "map.hpp"
#include "../manager.hpp"
#include "../library/mathLib.hpp"
#include "../library/searchLib.hpp"
#include "../library/sfxLib.hpp"
#include "../library/achievements.hpp"
#include "../trigger/finder.hpp"
#include <boost/geometry/geometries/geometries.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/segment.hpp> 
#include <boost/geometry/algorithms/intersection.hpp>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

Map::Map(Manager* manager)
{
    this->manager = manager;
    this->loadFile = false;
    this->boss = false;
    this->extraModeInfo = false;
    this->weather = nullptr;
    this->mapname = "";
    this->exit = "";
    this->specialExit = "";
    this->sliderSfx = "";
    this->stageLevel = 0;
    this->currentGuardian = -1;
    this->seed = 0;
    this->itemsDrop.clear();
    this->regionPointLowerest = sf::Vector2f(-1.f, -1.f);
    this->regionPointHighest = sf::Vector2f(-1.f, -1.f);
    this->chunks.clear();
    this->chunkProtection.clear();
    this->graveyard.clear();
    this->musics.clear();
    this->introSound.clear();
}

Map::~Map()
{
    if (this->weather != nullptr)
        delete this->weather;
}

bool Map::loadMap(Manager &manager, std::string filename, bool loadFile, MapLoadType type, sf::Vector2f position)
{
    manager.log->append("Map load: Unload assets...");

    manager.stageLoading = true;

    this->regionPointLowerest = sf::Vector2f(-1.f, -1.f);
    this->regionPointHighest = sf::Vector2f(-1.f, -1.f);

    if (type == MapLoadType::mltNormal)
        this->unloadMap(manager);

    manager.menu->menuScreenPosition = sf::Vector2f(0.f, 0.f);
    manager.cameraMoveTimer = 0.f;

    manager.log->append("Map load: Getting file...");

    this->mapname = filename;
    this->boss = false;
    this->loadFile = loadFile;

    this->itemsDrop.clear();

    bool stageAllowed = false;

    if (manager.mapsListAllowed.size() > 0)
    {
        std::string stageNameValue = TextLib::getStageName(this->mapname, nullptr);
        for (auto& mapNameIndex : manager.mapsListAllowed)
            if (boost::algorithm::to_upper_copy(mapNameIndex) == boost::algorithm::to_upper_copy(stageNameValue))
            { 
                stageAllowed = true;
                break;
            }
    }
    else
        stageAllowed = true;

    if (!stageAllowed)
    {
        Json::crashReport(13, "Map not allowed!");
        manager.closeGame();
        return false;
    }

    json jsonFile = Json::loadFromFile("data/"+ filename + ".json");

    /*** P R O C E D U R A L - G E N ***/

    if (!this->generateMap(filename) || type != MapLoadType::mltNormal)
    {
        this->globalSize = sf::Vector2f(jsonFile.value("map-size-x", 3000.f), jsonFile.value("map-size-y", 3000.f));
        this->regionPointLowerest = sf::Vector2f(0.f, 0.f);
        this->regionPointHighest = this->globalSize;
        this->createMap(jsonFile, manager, filename, type, position, true);
        this->manager->generatePathNodes();
    }

    /***  M A P ***/
    
    this->generateMapChunks();
    this->loadWeather(jsonFile, manager);
    this->loadParticles(jsonFile, manager);
   
    if (type == MapLoadType::mltMenu)
    {
        this->exit = "";
        this->specialExit = "";
        this->stageLevel = 0;
        manager.stageLoading = false;
        manager.loadingInterval = 0.5f;
        jsonFile.clear();
        manager.adaptMenuView(0.f);
        return true;
    }   

    manager.log->append("Map load: Music...");
    this->loadMusic(jsonFile, manager);

    manager.log->append("Map load: Checking Steam-Achievements...");
    achievements::checkAchievements(&manager);

    /*** F O O T E R ***/
    manager.log->append("Map load: Finished.");
    manager.currentGameEvent = CurrentGameEvent::cgeStage;
    manager.stageLoading = false;
    manager.loadingInterval = 0.5f;
    manager.hud->mapCaptionVisible = true;

    jsonFile.clear();

    this->minimapEnabled = true;
    this->manager->hud->minimap->load();

    return true;
}

bool Map::createMap(std::string filename, sf::Vector2f position, bool initialChunk, int portalChunkGeneratedIndex)
{
    json jsonFile = Json::loadFromFile(filename);
    return this->createMap(jsonFile, *this->manager, filename, MapLoadType::mltNormal, position, initialChunk, portalChunkGeneratedIndex);
}

bool Map::createMap(json& jsonFile, Manager& manager, std::string filename, MapLoadType type, sf::Vector2f position, bool initialChunk, int portalChunkGeneratedIndex)
{
    manager.log->append("Map load: Loading map chunk...");

    this->chunkProtection.emplace_back(sf::FloatRect(position.x, position.y, jsonFile.value("map-size-x", 0.f), jsonFile.value("map-size-y", 0.f)));

    std::vector<MapObjectType> objectTypes = {
        MapObjectType::motTerrain,
        MapObjectType::motProp,
        MapObjectType::motEnvironment,
        MapObjectType::motItem,
        MapObjectType::motUnit,
        MapObjectType::motMerchant,
        MapObjectType::motPortal,
        MapObjectType::motTrigger,
        MapObjectType::motPlayer };

    if (type == MapLoadType::mltMenu)
        objectTypes = {
        MapObjectType::motTerrain,
        MapObjectType::motProp,
        MapObjectType::motEnvironment };

    for (auto objectType : objectTypes)
        this->loadData(objectType, jsonFile, manager, position, initialChunk, portalChunkGeneratedIndex);

    this->loadTerrainDefault(jsonFile, manager);

    return true;
}

bool Map::loadWeather(json& jsonFile, Manager& manager)
{
    std::string weatherName = "";

    if (jsonFile["weather"].size() > 0)
        weatherName = jsonFile["weather"].value("name", "");
    
    if (weatherName != "")
        this->weather = new Weather(weatherName, jsonFile["weather"].value("chance", 100) , &manager);

    return true;
}

bool Map::loadParticles(json& jsonFile, Manager& manager)
{
    return this->loadParticles(jsonFile.value("particles", ""), manager);
}

bool Map::loadParticles(std::string name, Manager& manager)
{
    this->particles.active = name != "";
    
    if (!this->particles.active)
        return false;

    json jsonParticle = Json::loadFromFile("data/particles/" + name + ".json");

    this->particles.frequencyRate = 0.f;
    this->particles.frequency = jsonParticle.value("frequency", 1.f);
    this->particles.duration = jsonParticle.value("duration", 5.f);
    this->particles.direction = sf::Vector2f(jsonParticle["direction"].value("x", 1.f), jsonParticle["direction"].value("y", 0.f));
    this->particles.size = sf::Vector2f(jsonParticle["size"].value("min", 1.f), jsonParticle["size"].value("max", 1.f));
    this->particles.speed = jsonParticle.value("speed", 300.f);
    this->particles.speedVariation = sf::Vector2f(jsonParticle["speed-variation"].value("min", 1.f), jsonParticle["speed-variation"].value("max", 1.f));

    this->particles.textures.clear();
    for (int fieldIndex = 0; fieldIndex < jsonParticle["textures"].size(); fieldIndex++)
        this->particles.textures.push_back(jsonParticle["textures"][fieldIndex].value("value", ""));

    this->particles.active = this->particles.textures.size() > 0;

    jsonParticle.clear();
    
    return this->particles.active;
}

bool Map::checkAreaWalkable(sf::FloatRect area, bool terrainOnly, bool pathNodeGeneration)
{
    if ((area.left > this->globalSize.x || area.top > this->globalSize.y) || (area.left < 0.f || area.top < 0.f))
        return false;

    bool terrainChecked = false;
    for (auto& terrain : this->manager->terrain)
        if (terrain->allowTeleport && terrain->model->sprite->getGlobalBounds().intersects(area))
        {
            terrainChecked = true;
            break;
        }

    if (!terrainChecked)
        return false;

    if (terrainOnly)
        return true;

    if (pathNodeGeneration)
    {
        for (auto& prop : this->manager->props)
            if (area.intersects(prop->edgeCollision))
                return false;
    }
    else
    {
        for (auto& prop : this->manager->props)
            if (area.intersects(prop->model->sprite->getGlobalBounds()))
                    return false;
    }

    for (auto& portal : this->manager->portals)
        if (area.intersects(portal->regionFloat) && (!portal->walkable || portal->type == PortalType::ptWall))
            return false;

    return true;
}

bool Map::checkForNearbyProp(Unit* unit, float range, bool edges)
{
    if (range <= 0.f || !unit)
        return false;

    if (edges)
        return unit->sight->nearestProp > 0.f ? unit->sight->nearestProp <= range : false;
    else
    for (auto& propIndex : this->manager->props)
        if (MathLib::getDistance(unit->model->getPosition(), propIndex->model->getPosition()) <= range)
        {
            return true;
            break;
        }

    return false;
}

bool Map::loadMusic(json& jsonFile, Manager &manager)
{
    std::string music = Json::getString(jsonFile.value("music", ""));

    bool musicFound = false;

    if (music != "")
    {
        if (music != manager.currentMusicName)
            for (auto& musicIndex : this->musics)
                if (musicIndex == manager.currentMusicName)
                {
                    music = musicIndex;
                    break;
                } 

        manager.music->setLoop(this->musics.size() <= 0);  

        this->playMusic(music, manager);
    }  
    
    return true;
}

bool Map::playMusic(std::string music, Manager &manager)
{
    std::string musicName = music;
    music = "resources/sounds/music/"+music+".ogg";

    if (music != manager.currentMusic && SearchLib::fileExists(music))
    {
        if (manager.currentMusic != "")
            manager.music->stop();

        manager.music->openFromFile(music);
        manager.currentMusicName = musicName;
        manager.currentMusic = music;
    }

    if (manager.music->getStatus() != sf::SoundSource::Status::Playing)
        manager.music->play();
    manager.music->setVolume(manager.volumeMusic * manager.globalSettings.volumeMusic);

    return true;
}

bool Map::loadTerrainDefault(json& jsonFile, Manager& manager)
{
    if (jsonFile["terrain-default"].is_null())
        return false;
    
    std::string texture = jsonFile["terrain-default"].value("texture", "");
    bool allowTeleport = jsonFile["terrain-default"].value("allow-teleport", true);

    if (texture == "")
        return false;

    float scale = jsonFile["terrain-default"].value("scale", 1.f);

    sf::Vector2f size(jsonFile["terrain-default"].value("x", 0.f), jsonFile["terrain-default"].value("y", 0.f));
    sf::Vector2i sizeLimit(int((this->regionPointHighest.x - this->regionPointLowerest.x) * 1.2f / size.x), int((this->regionPointHighest.y - this->regionPointLowerest.y) * 1.2f / size.y));

    for (int i = 0; i < sizeLimit.x + 3; i++)
        for (int j = 0; j < sizeLimit.y + 3; j++)
        {
            Terrain* terrain = new Terrain(texture, sf::Vector2f((this->regionPointLowerest.x) + (i - 2) * size.x, (this->regionPointLowerest.y) + (j - 2) * size.y), &manager, true);
            terrain->allowTeleport = allowTeleport;
            terrain->model->scale(scale);
            terrain->autoPriority = -1;
            manager.addTerrain(*terrain);
        }

    return true;
}

bool Map::loadData(MapObjectType type, json& jsonFile, Manager &manager, sf::Vector2f defaultPosition, bool initialChunk, int portalChunkGeneratedIndex)
{
    std::string field = "";
    switch (type)
    {
        case MapObjectType::motTerrain:
            field = "terrain";
            break;

        case MapObjectType::motProp:
            field = "prop";
            break;

        case MapObjectType::motEnvironment:
            field = "environment";
            break;

        case MapObjectType::motUnit:
            manager.log->append("Map: Loading - Unit.");
            loadUnit(jsonFile, manager, defaultPosition);
            break;

        case MapObjectType::motMerchant:
            manager.log->append("Map: Loading - Merchant.");
            loadMerchant(jsonFile, manager, defaultPosition);
            break;

        case MapObjectType::motPortal:
            manager.log->append("Map: Loading - Portal.");
            loadPortal(jsonFile, manager, defaultPosition, initialChunk, portalChunkGeneratedIndex);
            break;

        case MapObjectType::motPlayer:
            if (initialChunk)
            {
                manager.log->append("Map: Loading - Player.");
                loadPlayer(jsonFile, manager, defaultPosition);
            }   
            break;

        case MapObjectType::motItem:
            manager.log->append("Map: Loading - Item.");
            loadItem(jsonFile, manager, defaultPosition);
            break;

        case MapObjectType::motTrigger:
            manager.log->append("Map: Loading - Trigger.");
            loadTrigger(jsonFile, manager, defaultPosition);
            break;
    }

    if (field == "")
        return true;

    manager.log->append("Map: Loading - " + field);

    sf::Vector2f position;
    float rotation = 0.f;
    float scale = 0.f;
    std::string dimensionField = "dimensions";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string texture = Json::getString(jsonFile[field][index].value("texture", ""));

        for (int dimensionIndex = 0; dimensionIndex < jsonFile[field][index][dimensionField].size(); dimensionIndex++)
        {

            sf::Vector2f initialPosition(jsonFile[field][index][dimensionField][dimensionIndex].value("x", 0.f),
                                         jsonFile[field][index][dimensionField][dimensionIndex].value("y", 0.f));

            float rotation = jsonFile[field][index][dimensionField][dimensionIndex].value("rotation", 0.f);
            float scale = jsonFile[field][index][dimensionField][dimensionIndex].value("scale", 1.f);

            MapObjectTypeData data;

            data.player = -1;
            data.priority = jsonFile[field][index][dimensionField][dimensionIndex].value("priority", 0);
            data.allowTerrainTeleport = jsonFile[field][index][dimensionField][dimensionIndex].value("allow-teleport", true);
            data.frontside = jsonFile[field][index][dimensionField][dimensionIndex].value("front", false);
            data.destructible = jsonFile[field][index][dimensionField][dimensionIndex].value("destructible", false);
            data.deathAllowed = jsonFile[field][index][dimensionField][dimensionIndex].value("death-allowed", false);
            data.subtype = jsonFile[field][index][dimensionField][dimensionIndex].value("subtype", 0);
            data.variable = jsonFile[field][index][dimensionField][dimensionIndex].value("variable", "");
            data.autoPriority = jsonFile[field][index][dimensionField][dimensionIndex].value("auto-priority", 0);

            sf::Vector2f position(-defaultPosition.x + initialPosition.x,
                                  -defaultPosition.y + initialPosition.y);

                    
            Model *model = this->addObject(type, texture, position, manager, data);
            this->editModelProperties(model, rotation, scale);  
        }
    }

    return true;
}

bool Map::loadItem(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition)
{
    std::string field = "item-drop-list";
    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        ItemDropData itemDrop;
        itemDrop.chance = jsonFile[field][index].value("chance", 100);
        itemDrop.summoned = jsonFile[field][index].value("summoned", false);
        itemDrop.levelMinimum = jsonFile[field][index].value("level-minimum", 1);
        itemDrop.levelMaximum = jsonFile[field][index].value("level-maximum", 1);
        itemDrop.list.clear();
        for (int dropIndex = 0; dropIndex < jsonFile[field][index]["drops"].size(); dropIndex++)
            itemDrop.list.emplace_back(jsonFile[field][index]["drops"][dropIndex].value("value", ""));
        manager.itemDropList.emplace_back(itemDrop);
    }

    field = "environments-drop";
    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        ItemDropData itemDrop;
        itemDrop.chance = jsonFile[field][index].value("chance", 100);
        itemDrop.summoned = false;
        itemDrop.levelMinimum = 1;
        itemDrop.levelMaximum = 1;
        itemDrop.list.clear();
        for (int dropIndex = 0; dropIndex < jsonFile[field][index]["drops"].size(); dropIndex++)
            itemDrop.list.emplace_back(jsonFile[field][index]["drops"][dropIndex].value("value", ""));
        manager.itemDropListEnvironment.emplace_back(itemDrop);
    }

    field = "environments-drop-hit";
    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        ItemDropData itemDrop;
        itemDrop.chance = jsonFile[field][index].value("chance", 100);
        itemDrop.summoned = false;
        itemDrop.levelMinimum = 1;
        itemDrop.levelMaximum = 1;
        itemDrop.list.clear();
        for (int dropIndex = 0; dropIndex < jsonFile[field][index]["drops"].size(); dropIndex++)
            itemDrop.list.emplace_back(jsonFile[field][index]["drops"][dropIndex].value("value", ""));
        manager.itemDropListEnvironmentHit.emplace_back(itemDrop);
    }

    field = "item-drop";
    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        ItemDrop itemDrop;
        itemDrop.name = jsonFile[field][index].value("name", "");
        itemDrop.chance = jsonFile[field][index].value("chance", 100);
        itemDrop.list.clear();
        for (int dropIndex = 0; dropIndex < jsonFile[field][index]["drops"].size(); dropIndex++)
            itemDrop.list.emplace_back(jsonFile[field][index]["drops"][dropIndex].value("value", ""));
        this->itemsDrop.emplace_back(itemDrop);
    }

    field = "musics";
    for (int index = 0; index < jsonFile[field].size(); index++)
        this->musics.emplace_back(jsonFile[field][index].value("value", ""));;

    for (auto& unitIndex : this->manager->units)
        for (auto& itemDrop : this->itemsDrop)
            if (itemDrop.name == unitIndex->itemDropName)
            {
                if (MathLib::checkProbabilityPercentage(itemDrop.chance))
                    unitIndex->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));
                break;
            }       

    if (manager.useMapSave)
        return true;

    field = "item";
    std::string dimensionField = "dimensions";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string itemName = Json::getString(jsonFile[field][index].value("item", ""));

        for (int dimensionIndex = 0; dimensionIndex < jsonFile[field][index][dimensionField].size(); dimensionIndex++)
        {
            sf::Vector2f initialPosition(jsonFile[field][index][dimensionField][dimensionIndex].value("x", 0.f),
                                         jsonFile[field][index][dimensionField][dimensionIndex].value("y", 0.f));

            sf::Vector2f position(initialPosition.x + defaultPosition.x, initialPosition.y + defaultPosition.y);

            Item *item = new Item("items/" + itemName,
                                  position,
                                  &manager);
            item->naturalSpawn = true;
            manager.addItem(*item);

        }
    }
    return true;
}

bool Map::loadMerchant(json& jsonFile, Manager& manager, sf::Vector2f defaultPosition)
{
    if (manager.useMapSave)
        return true;

    std::string field = "merchant";
    std::string dimensionField = "dimensions";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string merchantName = Json::getString(jsonFile[field][index].value("merchant", ""));

        for (int dimensionIndex = 0; dimensionIndex < jsonFile[field][index][dimensionField].size(); dimensionIndex++)
        {

            sf::Vector2f initialPosition(jsonFile[field][index][dimensionField][dimensionIndex].value("x", 0.f),
                                         jsonFile[field][index][dimensionField][dimensionIndex].value("y", 0.f));

            sf::Vector2f position(initialPosition.x + defaultPosition.x, initialPosition.y + defaultPosition.y);

            Merchant* merchant = new Merchant(merchantName, position, &manager);
            manager.addMerchant(*merchant); 
        }
    }

    return true;
}

bool Map::loadUnit(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition)
{
    std::string field = "unit";
    std::string dimensionField = "dimensions";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string unitName = Json::getString(jsonFile[field][index].value("unit", ""));

        for (int dimensionIndex = 0; dimensionIndex < jsonFile[field][index][dimensionField].size(); dimensionIndex++)
        {
            if (!manager.useMapSave || jsonFile[field][index][dimensionField][dimensionIndex].value("essential", 0) == 1)
            {
                int playerOwner = 0;

                if (Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("alliance", "")) == "enemy")
                    playerOwner = 2;
                else if (Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("alliance", "")) == "neutral")
                    playerOwner = 1;

                sf::Vector2f initialPosition(jsonFile[field][index][dimensionField][dimensionIndex].value("x", 0.f),
                                             jsonFile[field][index][dimensionField][dimensionIndex].value("y", 0.f));

                sf::Vector2f position(initialPosition.x + defaultPosition.x, initialPosition.y + defaultPosition.y);

                Unit *unit = new Unit(unitName,
                                        position,
                                        playerOwner,
                                        &manager);

                manager.addUnit(*unit);

                unit->group = jsonFile[field][index][dimensionField][dimensionIndex].value("group", 0);
                unit->index = jsonFile[field][index][dimensionField][dimensionIndex].value("index", 0);
                unit->general = (jsonFile[field][index][dimensionField][dimensionIndex].value("essential", 0) == 0);
                unit->setName(Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("variable", "")));

                std::string itemDropName = Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("item-drop", ""));
                unit->itemDropName = itemDropName;
                for (auto& itemDrop : this->itemsDrop)
                    if (itemDrop.name == itemDropName)
                    {
                        if (MathLib::checkProbabilityPercentage(itemDrop.chance))
                            unit->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));
                        break;
                    }

                for (int itemIndex = 0; itemIndex < jsonFile[field][index][dimensionField][dimensionIndex]["item-drops"].size(); itemIndex++)
                    unit->itemDrops.emplace_back(jsonFile[field][index][dimensionField][dimensionIndex]["item-drops"][itemIndex].value("value", ""));

                for (int itemIndex = 0; itemIndex < jsonFile[field][index][dimensionField][dimensionIndex]["item-drop-list"].size(); itemIndex++)
                    if (MathLib::checkProbabilityPercentage(jsonFile[field][index][dimensionField][dimensionIndex]["item-drop-list"][itemIndex].value("chance", 100)))
                        unit->itemDrops.emplace_back(Json::getValueFromList(jsonFile[field][index][dimensionField][dimensionIndex]["item-drop-list"][itemIndex]["drops"], "value"));

                if (!this->boss)
                    boss = (jsonFile[field][index][dimensionField][dimensionIndex].value("boss", false));
            }
        }
    }

    return true;
}

bool Map::loadPortal(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition, bool initialChunk, int portalChunkGeneratedIndex)
{
    if (initialChunk)
        while (manager.portals.size() > 0)
            manager.delPortal(*manager.portals.back());

    std::string field = "portal";
    std::string dimensionField = "dimensions";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string typeName = Json::getString(jsonFile[field][index].value("type", ""));

        PortalType type;

        if (Json::getString(jsonFile[field][index].value("type","")) == "level")
            type = PortalType::ptLevel;
        else if (Json::getString(jsonFile[field][index].value("type","")) == "spawner")
            type = PortalType::ptSpawner;
        else if (Json::getString(jsonFile[field][index].value("type","")) == "generator")
            type = PortalType::ptGenerator;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "wall")
            type = PortalType::ptWall;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "region")
            type = PortalType::ptRegion;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "teleporter")
            type = PortalType::ptTeleporter;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "slider")
            type = PortalType::ptSlider;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "rail")
            type = PortalType::ptRail;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "crusher")
            type = PortalType::ptCrusher;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "connector")
            type = PortalType::ptConnector;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "trap")
            type = PortalType::ptTrap;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "exit")
            type = PortalType::ptExit;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "guardian")
            type = PortalType::ptGuardian;
        else if (Json::getString(jsonFile[field][index].value("type", "")) == "waygate")
            type = PortalType::ptWaygate;

        for (int dimensionIndex = 0; dimensionIndex < jsonFile[field][index][dimensionField].size(); dimensionIndex++)
        {
            if (jsonFile[field][index][dimensionField][dimensionIndex].value("direction", 0) == portalChunkGeneratedIndex && portalChunkGeneratedIndex > -1 && type == PortalType::ptConnector)
                continue;

            if (type == PortalType::ptSpawner && !initialChunk)
                type = PortalType::ptWaygatePoint;

            Portal *portal = new Portal(sf::IntRect(jsonFile[field][index][dimensionField][dimensionIndex].value("x", 0) - defaultPosition.x,
                                                    jsonFile[field][index][dimensionField][dimensionIndex].value("y", 0) - defaultPosition.y,
                                                    jsonFile[field][index][dimensionField][dimensionIndex].value("width", 0),
                                                    jsonFile[field][index][dimensionField][dimensionIndex].value("height", 0)));
            portal->type = type;
            portal->walkable = (portal->type == PortalType::ptGenerator || portal->type == PortalType::ptSpawner || portal->type == PortalType::ptRegion || portal->type == PortalType::ptConnector || portal->type == PortalType::ptWaygatePoint || portal->type == PortalType::ptWaygate || portal->type == PortalType::ptSlider || portal->type == PortalType::ptRail);
            portal->index = jsonFile[field][index][dimensionField][dimensionIndex].value("index", 0);
            switch (type)
            {
                case PortalType::ptLevel:
                {
                    portal->mapName = Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("map", ""));
                    portal->targetIndex = jsonFile[field][index][dimensionField][dimensionIndex].value("target-index", 0);
                    portal->group = jsonFile[field][index][dimensionField][dimensionIndex].value("group", 0);
                    break;
                }

                case PortalType::ptSpawner:
                {
                    portal->mapName = Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("map", ""));
                    portal->defaultPortal = (jsonFile[field][index][dimensionField][dimensionIndex].value("default", 0) == 1);
                    break;
                }

                case PortalType::ptGenerator:
                {
                    int playerOwner = 0;

                    if (Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("alliance", "")) == "enemy")
                        playerOwner = 2;
                    else if (Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("alliance", "")) == "neutral")
                        playerOwner = 1;

                    portal->unitName = Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("unit-type", ""));
                    portal->group = jsonFile[field][index][dimensionField][dimensionIndex].value("group", 0);
                    portal->target = sf::Vector2f(jsonFile[field][index][dimensionField][dimensionIndex].value("target-x", 0) - defaultPosition.x,
                                                  jsonFile[field][index][dimensionField][dimensionIndex].value("target-y", 0) - defaultPosition.y);
                    portal->cooldownMax = jsonFile[field][index][dimensionField][dimensionIndex].value("cooldown", 0);
                    portal->owner = playerOwner;
                    break;
                }

                case PortalType::ptTeleporter:
                {
                    portal->targetIndex = jsonFile[field][index][dimensionField][dimensionIndex].value("target-index", 0);
                    break;
                }

                case PortalType::ptSlider:
                {
                    portal->speed = sf::Vector2f(jsonFile[field][index][dimensionField][dimensionIndex].value("speed-x", 0.f) / 100.f, 
                                                 jsonFile[field][index][dimensionField][dimensionIndex].value("speed-y", 0.f) / 100.f);

                    if (jsonFile[field][index][dimensionField][dimensionIndex].value("invert-x", false))
                        portal->speed.x *= -1;

                    if (jsonFile[field][index][dimensionField][dimensionIndex].value("invert-y", false))
                        portal->speed.y *= -1;

                    break;
                }

                case PortalType::ptCrusher:
                {
                    portal->damageValue = jsonFile[field][index][dimensionField][dimensionIndex].value("damage", 0.f);

                    break;
                }

                case PortalType::ptConnector:
                {
                    portal->direction = jsonFile[field][index][dimensionField][dimensionIndex].value("direction", 0);

                    break;
                }

                case PortalType::ptTrap:
                {
                    portal->spell = Json::getString(jsonFile[field][index][dimensionField][dimensionIndex].value("spell", ""));

                    break;
                }


            }

            manager.addPortal(*portal);

        }
    }

    return true;
}

bool Map::loadPlayer(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition)
{
    save::loadGamePlayer(&manager);
    return true;
}

bool Map::loadTriggerParameters(json jsonFile, std::vector<std::string> &text, std::vector<int> &integers, std::vector<float> &floats, std::vector<bool> &booleans)
{
    for (int textIndex = 0; textIndex < jsonFile["strings"].size(); textIndex++)
        text.push_back(Json::getString(jsonFile["strings"][textIndex].value("value", "")));
    for (int listIndex = 0; listIndex < jsonFile["integers"].size(); listIndex++)
        integers.push_back(jsonFile["integers"][listIndex].value("value", 0));
    for (int listIndex = 0; listIndex < jsonFile["floats"].size(); listIndex++)
        floats.push_back(jsonFile["floats"][listIndex].value("value", 0.f));
    for (int listIndex = 0; listIndex < jsonFile["booleans"].size(); listIndex++)
        booleans.push_back(jsonFile["booleans"][listIndex].value("value", true));

    return true;
}

bool Map::loadScript(std::string filename, Manager& manager, sf::Vector2f defaultPosition)
{
    json jsonFile = Json::loadFromFile("data/maps/" + filename + ".json");

    jsonFile = Json::merge(jsonFile, this->loadMapConfig(jsonFile.value("config", "")));

    this->loadTrigger(jsonFile, manager, defaultPosition);
    this->loadItem(jsonFile, manager, defaultPosition);

    manager.screenBackground = sf::Color(jsonFile["screen-background"].size() > 0 ? jsonFile["screen-background"].value("red", 0) : 0,
                                         jsonFile["screen-background"].size() > 1 ? jsonFile["screen-background"].value("green", 0) : 0,
                                         jsonFile["screen-background"].size() > 2 ? jsonFile["screen-background"].value("blue", 0) : 0,
                                         jsonFile["screen-background"].size() > 3 ? jsonFile["screen-background"].value("alpha", 255) : 255);

    if (!jsonFile.value("procedural", false))
    {
        if (jsonFile.value("unit-spawn-limit", 0) > 0)
        {
            int unitSpawnLimit = jsonFile.value("unit-spawn-limit", 0);  

            std::vector<std::string> unitsList;
            unitsList.clear();

            std::string field = "unit-spawn";

            for (int index = 0; index < jsonFile[field].size(); index++)
                if (jsonFile[field][index].value("value", "") != "")
                    unitsList.emplace_back(jsonFile[field][index].value("value", ""));

            this->generateUnits(unitsList, unitSpawnLimit);

            this->quest.getItemName = jsonFile.value("quest-get-item", "");
            this->quest.itemCaption = jsonFile.value("quest-item-caption", "");
            this->quest.itemData = jsonFile.value("quest-item-data", "");
            this->quest.guardianData = jsonFile.value("quest-guardian-data", "");
            this->quest.guardianCaption = jsonFile.value("quest-guardian-caption", "");
            this->quest.guardianName = jsonFile.value("quest-guardian-name", "");
            this->quest.enemiesDefeatCount = jsonFile.value("quest-defeat-enemies", 0) > unitSpawnLimit ? unitSpawnLimit : jsonFile.value("quest-defeat-enemies", 0);
            this->quest.itemTotal = jsonFile.value("quest-item-total", 1);
            this->quest.portalAnimation = Json::getString(jsonFile.value("quest-portal-animation", "open"));
            this->quest.triggered = false;
            this->quest.active = this->quest.enemiesDefeatCount > 0 || this->quest.getItemName != "" || this->quest.guardianData != "";
            this->quest.exitDoorTexture = jsonFile.value("procedural-exit-door", "");

            this->sliderSfx = jsonFile.value("slider-sfx", "");

            for (int index = 0; index < this->quest.itemTotal; index++)
                this->generateItem(this->quest.itemData);
            this->generateUnit(this->quest.guardianData);
        }

        if (jsonFile.value("max-shrines-spawn", 0) > 0)
            if (MathLib::checkProbabilityPercentage(jsonFile.value("shrine-chance", 0)))
            {
                int shrineSpawnLimit = MathLib::getRandomNumber(jsonFile.value("min-shrines-spawn", 0), jsonFile.value("max-shrines-spawn", 0));

                std::vector<std::string> unitsList;
                unitsList.clear();

                std::string field = "list-shrines-spawn";

                for (int index = 0; index < jsonFile[field].size(); index++)
                    if (jsonFile[field][index].value("value", "") != "")
                        unitsList.emplace_back(jsonFile[field][index].value("value", ""));

                this->generateShrines(unitsList, shrineSpawnLimit);
            }

        if (jsonFile.value("max-chests-spawn", 0) > 0)
        {
            int chestSpawnLimit = MathLib::getRandomNumber(jsonFile.value("min-chests-spawn", 0), jsonFile.value("max-chests-spawn", 0));

            std::vector<std::string> unitsList;
            unitsList.clear();

            std::string field = "list-chests-spawn";

            for (int index = 0; index < jsonFile[field].size(); index++)
                if (jsonFile[field][index].value("value", "") != "")
                    unitsList.emplace_back(jsonFile[field][index].value("value", ""));

            this->generateChests(unitsList, chestSpawnLimit);
        }

        if (jsonFile.value("max-items-spawn", 0) > 0)
        {
            int chestSpawnLimit = MathLib::getRandomNumber(jsonFile.value("min-items-spawn", 0), jsonFile.value("max-items-spawn", 0));

            std::vector<std::string> itemsList;
            itemsList.clear();

            std::string field = "list-items-spawn";

            for (int index = 0; index < jsonFile[field].size(); index++)
                if (jsonFile[field][index].value("value", "") != "")
                    itemsList.emplace_back(jsonFile[field][index].value("value", ""));

            this->generateItems(itemsList, chestSpawnLimit);
        }

        if (jsonFile.value("max-food-spawn", 0) > 0)
        {
            int chestSpawnLimit = MathLib::getRandomNumber(jsonFile.value("min-food-spawn", 0), jsonFile.value("max-food-spawn", 0));

            std::vector<std::string> itemsList;
            itemsList.clear();

            std::string field = "list-food-spawn";

            for (int index = 0; index < jsonFile[field].size(); index++)
                if (jsonFile[field][index].value("value", "") != "")
                    itemsList.emplace_back(jsonFile[field][index].value("value", ""));

            this->generateItems(itemsList, chestSpawnLimit);
        }
    } 

    return true;
}

json Map::loadMapConfig(std::string filename)
{
    return filename != "" ? Json::loadFromFile("data/maps/" + filename + ".json") : json({});
}

bool Map::loadTrigger(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition)
{
    std::string field = "trigger";

    for (int index = 0; index < jsonFile[field].size(); index++)
    {
        std::string script = jsonFile[field][index].value("script", "");
        if (script != "")
        {
            this->loadScript(script, manager, defaultPosition);
            continue;
        }
            
        Trigger *trigger = new Trigger(&manager);

        for (int eventIndex = 0; eventIndex < jsonFile[field][index]["events"].size(); eventIndex++)
        {
            Event *event = new Event(&manager, Json::getString(jsonFile[field][index]["events"][eventIndex]["event"]));
            event->floatValue = jsonFile[field][index]["events"][eventIndex].value("floatValue", 0.f);
            event->integerValue = jsonFile[field][index]["events"][eventIndex].value("integerValue", 0);
            event->unitName = Json::getString(jsonFile[field][index]["events"][eventIndex].value("unitName", ""));
            event->text = Json::getString(jsonFile[field][index]["events"][eventIndex].value("text", ""));
            event->enabled = true;
            trigger->events.push_back(event);
        }

        std::vector<std::string> conditionsList = {"conditions", "conditions-or"};
        for (auto& conditionListIndex : conditionsList)
        {
            for (int conditionIndex = 0; conditionIndex < jsonFile[field][index][conditionListIndex].size(); conditionIndex++)
            {
                ConditionGroup group = ConditionGroup::cgAnd;
                
                if (conditionListIndex == "conditions-or")
                    group = ConditionGroup::cgOr;

                Condition* condition = new Condition(&manager, Json::getString(jsonFile[field][index][conditionListIndex][conditionIndex]["condition"]), group);
                condition->floatValue = jsonFile[field][index][conditionListIndex][conditionIndex].value("floatValue", 0.f);
                condition->integerValue = jsonFile[field][index][conditionListIndex][conditionIndex].value("integerValue", 0);
                condition->unitName = jsonFile[field][index][conditionListIndex][conditionIndex].value("unitName", "");
                condition->text = jsonFile[field][index][conditionListIndex][conditionIndex].value("text", "");

                this->loadTriggerParameters(jsonFile[field][index][conditionListIndex][conditionIndex], condition->strings, condition->integers, condition->floats, condition->booleans);

                condition->enabled = true;
                trigger->conditions.push_back(condition);
            }
        }
        conditionsList.clear();

        std::vector<std::string> actions {"then", "else"};
        for (auto& actionText : actions)
            for (int actionIndex = 0; actionIndex < jsonFile[field][index][actionText].size(); actionIndex++)
            {
                Action* action = new Action(&manager, Json::getString(jsonFile[field][index][actionText][actionIndex]["action"]));
                action->floatValue = jsonFile[field][index][actionText][actionIndex].value("floatValue", 0.f);
                action->integerValue = jsonFile[field][index][actionText][actionIndex].value("integerValue", 0);
                action->unitName = Json::getString(jsonFile[field][index][actionText][actionIndex].value("unitName", ""));

                this->loadTriggerParameters(jsonFile[field][index][actionText][actionIndex], action->text, action->integers, action->floats, action->booleans);

                action->condition = (actionText == "then");

                if (!action->condition)
                    trigger->forked = true;

                action->enabled = true;
                trigger->actions.push_back(action);
            }   
            
        trigger->enabled = true;
        manager.addTrigger(*trigger);
    }

    return true;
}

bool Map::editModelProperties(Model *model, float rotation, float scale)
{
    model->sprite->setRotation(rotation);
    model->scale(scale);
    return true;
}

Model *Map::addObject(MapObjectType type, std::string dataname, sf::Vector2f position, Manager &manager, MapObjectTypeData data)
{
    switch (type)
    {
        case MapObjectType::motTerrain:
        {
            this->regionPointLowerest.x = (position.x < this->regionPointLowerest.x || this->regionPointLowerest.x == -1.f) ? position.x : this->regionPointLowerest.x;
            this->regionPointLowerest.y = (position.y < this->regionPointLowerest.y || this->regionPointLowerest.y == -1.f) ? position.y : this->regionPointLowerest.y;
            this->regionPointHighest.x = (position.x > this->regionPointHighest.x) ? position.x : this->regionPointHighest.x;
            this->regionPointHighest.y = (position.y > this->regionPointHighest.y) ? position.y : this->regionPointHighest.y;

            Terrain *terrain = new Terrain(dataname, position, &manager);
            terrain->allowTeleport = data.allowTerrainTeleport;
            manager.addTerrain(*terrain, data.priority, data.autoPriority);   

            return terrain->model;
            break;
        }
        case MapObjectType::motProp:
        {
            this->regionPointLowerest.x = (position.x < this->regionPointLowerest.x || this->regionPointLowerest.x == -1.f) ? position.x : this->regionPointLowerest.x;
            this->regionPointLowerest.y = (position.y < this->regionPointLowerest.y || this->regionPointLowerest.y == -1.f) ? position.y : this->regionPointLowerest.y;
            this->regionPointHighest.x = (position.x > this->regionPointHighest.x) ? position.x : this->regionPointHighest.x;
            this->regionPointHighest.y = (position.y > this->regionPointHighest.y) ? position.y : this->regionPointHighest.y;

            Prop *prop = new Prop(dataname, position, &manager);
            prop->variable = data.variable;
            prop->destructible = data.destructible;
            prop->deathAllowed = data.deathAllowed;
            manager.addProp(*prop, data.priority);
            return prop->model;
            break;
        }
        case MapObjectType::motEnvironment:
        {
            Model* model = nullptr;
            switch (data.subtype)
            {
                case 0:
                {
                    Environment* environment = new Environment(dataname, position, &manager);
                    environment->variable = data.variable;
                    manager.addEnvironment(*environment, data.frontside, data.priority, environment->model->data.camouflage);
                    model = environment->model;
                    break;
                }

                case 1:
                {
                    model = new Model(&manager);
                    model->load(dataname, position);
                    manager.shadows.emplace_back(model);
                    break;
                }

                case 2:
                {
                    model = new Model(&manager);
                    model->load(dataname, position);
                    manager.particles.emplace_back(model);
                    break;
                }
            }
            
            return model;
            break;
        }
        case MapObjectType::motUnit:
        {
            Unit *unit = new Unit(dataname, position, data.player, &manager);
            unit->variable = data.variable;
            manager.addUnit(*unit);
            return unit->model;
            break;
        }
        case MapObjectType::motMerchant:
        {
            Merchant* merchant = new Merchant(dataname, position, &manager);
            merchant->variable = data.variable;
            manager.addMerchant(*merchant);         
            return merchant->model;
            break;
        }
    }
}

bool Map::unloadMap(Manager &manager)
{
    manager.screenBackground = sf::Color::Black;

    this->quest.active = false;
    this->quest.completed = false;
    this->minimapEnabled = true;
    this->quest.enemiesDefeated = 0;
    this->quest.enemiesDefeatCount = 0;
    this->quest.itemTotalGet = 0;
    this->quest.itemTotal = 1;
    this->quest.getItemName = "";
    this->quest.itemData = "";
    this->quest.guardianCaption = "";
    this->quest.guardianData = "";
    this->quest.portalAnimation = "stand";
    this->quest.triggered = false;
    this->manager->worldMap->quest.itemGot = false;
    this->sliderSfx = "";
    this->currentGuardian = -1;

    this->edges.clear();
    this->chunkProtection.clear();
    this->musics.clear();
    this->introSound.clear();
    manager.music->setLoop(true);
    manager.removeFog();
    manager.hud->selectSubclass = false;
    manager.hud->skillTreeClear();
    manager.menu->extraViewPosition = sf::Vector2f(0.f, 0.f);
    manager.loadingScreen();

    manager.log->append("Unloading map...");

    manager.currentGameEvent = CurrentGameEvent::cgeLoading;

    manager.update();

    bool loading = true;
    manager.gameContext = "none";
    manager.blockMapTeleport = false;

    manager.log->append("DELETING UNITS AND MERCHANTS");
    std::list<Unit*> listUnit;
    listUnit.clear();

    for (auto& unit : manager.units)
        listUnit.emplace_back(unit);

    for (auto& object : listUnit)
        manager.delUnit(*object);

    listUnit.clear();

    std::list<Merchant*> listMerchant;
    listMerchant.clear();

    for (auto& merchant : manager.merchants)
        listMerchant.emplace_back(merchant);

    for (auto& object : listMerchant)
        manager.delMerchant(*object);

    listMerchant.clear();

    manager.log->append("DELETING ITEMS");
    std::list<Item*> listItem;
    listItem.clear();

    for (auto& item : manager.items)
        listItem.emplace_back(item);

    for (auto& object : listItem)
        manager.delItem(*object);

    listItem.clear();
    manager.itemDropList.clear();
    manager.itemDropListEnvironment.clear();
    manager.itemDropListEnvironmentHit.clear();

    manager.log->append("DELETING WEATHER");
    if (this->weather != nullptr)
    {
        delete this->weather;
        this->weather = nullptr;
    }

    manager.log->append("DELETING PROPS");
    while (manager.props.size() > 0)
        manager.delProp(*manager.props.back());

    manager.log->append("DELETING ENVIRONMENTS");
    while (manager.environments.size() > 0)
        manager.delEnvironment(*manager.environments.back());

    while (manager.environmentsFront.size() > 0)
        manager.delEnvironment(*manager.environmentsFront.back());

    manager.log->append("DELETING SPECIALEFFECTS");
    while (manager.specialEffects.size() > 0)
        manager.delSpecialEffect(*manager.specialEffects.back());

    manager.log->append("DELETING MISSILES");
    while (manager.missiles.size() > 0)
        manager.delMissile(*manager.missiles.back());

    manager.log->append("DELETING FLOATINGTEXT");
    while (manager.floatingTexts.size() > 0)
        manager.delFloatingText(*manager.floatingTexts.back());

    manager.log->append("DELETING PATHNODES");
    manager.deletePathNodes();

    manager.log->append("DELETING SHADOWS AND PARTICLES");

    std::list<Model*> list = manager.shadows;
    list.insert(list.end(), manager.particles.begin(), manager.particles.end());
    
    for (auto& model : list)
        delete model;

    list.clear();
    manager.shadows.clear();
    manager.particles.clear();

    manager.log->append("DELETING TERRAIN");
    while (manager.terrain.size() > 0)
        manager.delTerrain(*manager.terrain.back());

    manager.log->append("DELETING PORTALS");
    while (manager.portals.size() > 0)
        manager.delPortal(*manager.portals.back());

    bool triggerRunning = false;
    for (auto& trigger : manager.triggers)
        if (trigger->isRunning)
        {
            triggerRunning = true;
            break;
        }

    if (!triggerRunning)
    {
        manager.log->append("DELETING TRIGGERS");
        manager.unloadTriggers();
    }

    manager.hud->loaded = false;
    manager.hud->firstTime = false;
    manager.hud->owner = nullptr;

    this->graveyard.clear();
    this->manager->hud->minimap->unload();
    
    manager.log->append("ENDING");

    return true;
}

bool Map::updateQuest(std::string origin)
{
    if (!this->quest.active)
        return false;

    this->quest.completed = this->quest.completed || (this->quest.enemiesDefeatCount > 0 && this->quest.enemiesDefeatCount <= this->quest.enemiesDefeated) || (this->quest.itemGot) || (origin != "" && origin == this->quest.guardianName);
    
    if (this->quest.completed && !this->quest.triggered)
    {
        this->manager->playSound("hud/quest-complete");
        this->quest.triggered = true;

        if (this->quest.exitDoorTexture != "")
            for (auto& environment : this->manager->environmentsFront)
                if (environment->model->filename == this->quest.exitDoorTexture)
                    environment->animationDefault = this->quest.portalAnimation;    
    }     

    return true;
}

bool Map::updateParticles(float timer)
{
    if (!this->particles.active || this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;
    
    this->particles.frequencyRate += timer;
    if (this->particles.frequencyRate >= this->particles.frequency)
    {
        this->particles.frequencyRate = 0.f;
        SpecialEffect *sfx = sfxlib::add(this->manager, this->particles.textures.at(MathLib::getRandomNumberList(this->particles.textures.size())), "",
        sf::Vector2f(
        MathLib::getRandomNumber(this->manager->viewPosition.x,
                                 this->manager->viewPosition.x + (this->manager->getWindowDimension().width * MathLib::alwaysPositive(this->particles.direction.y))),
        MathLib::getRandomNumber(this->manager->viewPosition.y,
                                 this->manager->viewPosition.y + (this->manager->getWindowDimension().height * MathLib::alwaysPositive(this->particles.direction.x)))));

        float size = MathLib::getRandomNumber(this->particles.size.x, this->particles.size.y);
        sfx->model->sprite->setScale(size, size);
        
        if (sfx)
        {
            sfx->timeLimitMax = this->particles.duration;
            sfx->deathAllowed = true;
            sfx->checkDeathAnimation(); 
            sfx->movePoint(
                sf::Vector2f(sfx->model->getPosition(PositionRegion::prCenter).x + (this->manager->getWindowDimension().width * this->particles.direction.x),
                             sfx->model->getPosition(PositionRegion::prCenter).y + (this->manager->getWindowDimension().height * this->particles.direction.y)),
                
                MathLib::getRandomNumber(this->particles.speed * this->particles.speedVariation.x, this->particles.speed * this->particles.speedVariation.y));

        }
    }
    
    return true;
}

bool Map::generateSeed()
{
    if (this->seed == 0)
    {
        this->manager->generateRandom(0);
        this->seed = MathLib::getRandomNumber(1111111, 9999999);
    }

    return true;
}

bool Map::generateMap(std::string filename)
{
    bool generate = false;
    json jsonFile = Json::loadFromFile("data/" + filename + ".json");

    std::string scriptPath = "";

    if (jsonFile["trigger"].size() > 0)
        scriptPath = jsonFile["trigger"][0].value("script", "");

    if (finder::datafileFinder(finder::DatafileType::dftMap, scriptPath) == "")
    {
        jsonFile.clear();
        return false;
    }

    this->generateSeed();
    this->manager->generateRandom(this->seed + this->stageLevel);

    std::string folderPath = "", exitDoorTexture = "", propWall = "", propWallVertical = "";
    int roomSizeMax = 1, unitSpawnLimit = 0, chestSpawnLimit = 0, itemSpawnLimit = 0, foodSpawnLimit = 0, shrineSpawnLimit= 0;
    float unitSpawnRange = 0.f, merchantSpawnChance = 0.f, specialExitsChance = 0.f;
    std::vector<std::string> unitsList, merchantsList, specialExitsList, chestsList, itemsList, foodsList, shrinesList;
    unitsList.clear();
    merchantsList.clear();
    specialExitsList.clear();
    chestsList.clear();
    itemsList.clear();
    foodsList.clear();
    shrinesList.clear();

    if (scriptPath != "")   
    {
        json jsonFileTrigger = Json::loadFromFile("data/maps/" + scriptPath + ".json");

        jsonFileTrigger = Json::merge(jsonFileTrigger, this->loadMapConfig(jsonFileTrigger.value("config", "")));
       
        generate = jsonFileTrigger.value("procedural", false);
        folderPath = jsonFileTrigger.value("procedural-list", "");
        propWall = jsonFileTrigger.value("prop-wall", "");  
        propWallVertical = jsonFileTrigger.value("prop-wall-vertical", "");
        roomSizeMax = jsonFileTrigger.value("procedural-room-size", 1);
        unitSpawnLimit = jsonFileTrigger.value("unit-spawn-limit", 0);
        unitSpawnRange = jsonFileTrigger.value("unit-spawn-range", 0.f);
        merchantSpawnChance = jsonFileTrigger.value("merchant-spawn-chance", 0.f);
        specialExitsChance = jsonFileTrigger.value("special-exits-chance", 0.f);
        exitDoorTexture = jsonFileTrigger.value("procedural-exit-door", "");
        shrineSpawnLimit = MathLib::checkProbabilityPercentage(jsonFileTrigger.value("shrine-chance", 0)) ? MathLib::getRandomNumber(jsonFileTrigger.value("min-chests-spawn", 0), jsonFileTrigger.value("max-shrines-spawn", 0)) : 0;
        chestSpawnLimit = MathLib::getRandomNumber(jsonFileTrigger.value("min-chests-spawn", 0), jsonFileTrigger.value("max-chests-spawn", 0));
        itemSpawnLimit = MathLib::getRandomNumber(jsonFileTrigger.value("min-items-spawn", 0), jsonFileTrigger.value("max-items-spawn", 0));
        foodSpawnLimit = MathLib::getRandomNumber(jsonFileTrigger.value("min-food-spawn", 0), jsonFileTrigger.value("max-food-spawn", 0));

        this->manager->screenBackground = sf::Color(jsonFileTrigger["screen-background"].size() > 0 ? jsonFileTrigger["screen-background"].value("red", 0) : 0,
                                                    jsonFileTrigger["screen-background"].size() > 1 ? jsonFileTrigger["screen-background"].value("green", 0) : 0,
                                                    jsonFileTrigger["screen-background"].size() > 2 ? jsonFileTrigger["screen-background"].value("blue", 0) : 0,
                                                    jsonFileTrigger["screen-background"].size() > 3 ? jsonFileTrigger["screen-background"].value("alpha", 255) : 255);

        this->quest.getItemName = jsonFileTrigger.value("quest-get-item", "");
        this->quest.itemCaption = jsonFileTrigger.value("quest-item-caption", "");
        this->quest.itemData = jsonFileTrigger.value("quest-item-data", "");
        this->quest.guardianData = jsonFileTrigger.value("quest-guardian-data", "");
        this->quest.guardianName = jsonFileTrigger.value("quest-guardian-name", "");
        this->quest.guardianCaption = jsonFileTrigger.value("quest-guardian-caption", "");
        this->quest.enemiesDefeatCount = jsonFileTrigger.value("quest-defeat-enemies", 0) > unitSpawnLimit ? unitSpawnLimit : jsonFileTrigger.value("quest-defeat-enemies", 0);
        this->quest.itemTotal = jsonFileTrigger.value("quest-item-total", 1);
        this->quest.portalAnimation = Json::getString(jsonFile.value("quest-portal-animation", "open"));
        this->quest.triggered = false;
        this->quest.active = this->quest.enemiesDefeatCount > 0 || this->quest.getItemName != "" || this->quest.guardianData != "";
        this->quest.exitDoorTexture = exitDoorTexture;

        this->sliderSfx = jsonFileTrigger.value("slider-sfx", "");
        
        this->exit = jsonFileTrigger.value("exit", "") != "" ? jsonFileTrigger.value("exit", ""): this->exit;

        std::string field = "unit-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                unitsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));                

        field = "merchant-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                merchantsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        field = "special-exits";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                specialExitsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        field = "list-chests-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                chestsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        field = "list-shrines-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                shrinesList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        field = "list-items-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                itemsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        field = "list-food-spawn";

        for (int index = 0; index < jsonFileTrigger[field].size(); index++)
            if (jsonFileTrigger[field][index].value("value", "") != "")
                foodsList.emplace_back(jsonFileTrigger[field][index].value("value", ""));

        jsonFileTrigger.clear();
    }

    if (!generate)
        return false;        

    this->loadTrigger(jsonFile, *this->manager, sf::Vector2f(0.f, 0.f));
    this->loadItem(jsonFile, *this->manager, sf::Vector2f(0.f, 0.f));

    /*
    * 1 - gerar mapa central
    * 2 - gerar quantidade de salas que vao ser geradas
    * 3 - gerar a salas (caminhos aleatorios 90-92, 91-93)
    * 3.1 - ao gerar a sala no ponto espeficicado, marcar o portal como 'gerado'
    * 3.2 - salas 'geradas' nao podem ser mais escolhidas para gerarem novas entradas
    * 4 - escolhe um dos portais para ser a entrada principal (aleatorio da lista), apaga os demais da lista
    */

    sf::Vector2f position(-25000.f, -25000.f);
    this->globalSize = sf::Vector2f(99999.f, 99999.f);

    boost::filesystem::path path = boost::filesystem::current_path() /= ("data/maps/" + folderPath);
    boost::filesystem::directory_iterator iterator{ path };

    std::vector<std::string> listFiles;
    listFiles.clear();

    while (iterator != boost::filesystem::directory_iterator{})
    {
        std::ostringstream stringStreamFile;
        stringStreamFile << *iterator++;
        std::string filename = TextLib::getString(stringStreamFile.str());
        if (boost::filesystem::extension(filename) == ".json")
            listFiles.emplace_back(filename);
    }
     
    /*gerar o primeiro chunk - usar estrutura do mapa ou gerar sala aleatoria de base*/

    if (jsonFile["terrain"].size() > 0)
        this->createMap(jsonFile, *this->manager, filename, MapLoadType::mltNormal, position, true, -1);
    else
        this->createMap(listFiles[MathLib::getRandomNumberList(listFiles.size())], position, true, -1);

    /*gera chunk aleatorio para cada lado da primeira sala*/
    std::vector<Portal*> initialConnectors;
    initialConnectors.clear();

    for (auto& portal : this->manager->portals)
        if (portal->type == PortalType::ptConnector)
            initialConnectors.emplace_back(portal);

    for (auto& portal : initialConnectors)

        this->generateMapForConnector(position, listFiles, portal);
    
    initialConnectors.clear();

    std::vector<Portal*> portalList;
    portalList.clear();
    
    for (int roomSize = 0; roomSize < roomSizeMax; roomSize++)
    {
        /*
        * 1 - seleciona um campo valido (nao-gerado)
        * 2 - procura uma chunk aleatoria
        * 3 - verifica se tem o campo que junta com o campo selecionado, se nao houver volta na parte 2
        * 4 - gera a chunk selecionada no local selecionado, � necessario fazer o calculo
        */

        for (auto& portal : this->manager->portals)
            if (portal->type == PortalType::ptConnector && !portal->generated)
            {
                portalList.emplace_back(portal);
            }

        bool generated = false;
        int limitAttempt = 0;
        do
        {
            Portal* portalSelected = portalList[MathLib::getRandomNumberList(portalList.size())];

            generated = this->generateMapForConnector(position, listFiles, portalSelected);

            portalSelected->generated = true;
            limitAttempt++;

        } while (!generated && limitAttempt < 20);
                  
    }

    portalList.clear();

    for (auto& portal : this->manager->portals)
        if (portal->type == PortalType::ptConnector && !portal->generated)
        {
            portalList.emplace_back(portal);
        }

    if (propWall != "")
        for (auto& portal : portalList)
        {
            if (!portal->generated)
            {
                sf::Vector2f positionConnector(portal->regionFloat.left, portal->regionFloat.top);

                Prop* prop = new Prop(propWall, positionConnector, this->manager);
                prop->destructible = false;
                prop->deathAllowed = false;

                if (this->checkAreaWalkable(prop->model->sprite->getGlobalBounds(), true))
                {
                    delete prop;
                    continue;
                }

                this->manager->addProp(*prop);

                Prop* propFirst = prop;

                bool useVerticalProp = false, useHorizontalProp = false;

                sf::Vector2f placedTimes(1, 1);
                while (prop->model->sprite->getGlobalBounds().width * placedTimes.x < portal->regionFloat.width)
                {
                    useHorizontalProp = true;
                    positionConnector = sf::Vector2f(prop->model->sprite->getGlobalBounds().left + prop->model->sprite->getGlobalBounds().width, prop->model->sprite->getGlobalBounds().top);

                    prop = new Prop(propWall, positionConnector, this->manager);
                    prop->destructible = false;
                    prop->deathAllowed = false;

                    if (this->checkAreaWalkable(prop->model->sprite->getGlobalBounds(), true))
                    {
                        delete prop;
                        continue;
                    }

                    this->manager->addProp(*prop);

                    if (portal->direction == 1 || portal->direction == 2)
                    {
                        prop->model->sprite->setOrigin(sf::Vector2f(prop->model->sprite->getGlobalBounds().width * 1.f, prop->model->sprite->getGlobalBounds().height * 1.f));
                        prop->model->sprite->setRotation(180.f);
                    }

                    placedTimes.x++;
                }

                prop = propFirst;

                while (prop->model->sprite->getGlobalBounds().height * placedTimes.y < portal->regionFloat.height)
                {
                    useVerticalProp = true;
                    positionConnector = sf::Vector2f(prop->model->sprite->getGlobalBounds().left, prop->model->sprite->getGlobalBounds().top + prop->model->sprite->getGlobalBounds().height);

                    prop = new Prop(propWallVertical != "" ? propWallVertical : propWall, positionConnector, this->manager);
                    prop->destructible = false;
                    prop->deathAllowed = false;

                    if (this->checkAreaWalkable(prop->model->sprite->getGlobalBounds(), true))
                    {
                        delete prop;
                        continue;
                    }

                    this->manager->addProp(*prop);

                    if (portal->direction == 1 || portal->direction == 2)
                    {
                        prop->model->sprite->setOrigin(sf::Vector2f(prop->model->sprite->getGlobalBounds().width * 1.f, prop->model->sprite->getGlobalBounds().height * 1.f));
                        prop->model->sprite->setRotation(180.f);
                    }

                    placedTimes.y++;
                }

                prop = propFirst;

                if (!useHorizontalProp && useVerticalProp)
                {
                    prop = nullptr;
                    this->manager->delProp(*propFirst);

                    prop = new Prop(propWallVertical, sf::Vector2f(portal->regionFloat.left, portal->regionFloat.top), this->manager);
                    prop->destructible = false;
                    prop->deathAllowed = false;

                    if (this->checkAreaWalkable(prop->model->sprite->getGlobalBounds(), true))
                        delete prop;
                    else
                        this->manager->addProp(*prop);
                }
                
                if (portal->direction == 1 || portal->direction == 2)
                {
                    prop->model->sprite->setOrigin(sf::Vector2f(prop->model->sprite->getGlobalBounds().width * 1.f, prop->model->sprite->getGlobalBounds().height * 1.f));
                    prop->model->sprite->setRotation(180.f);
                }

                propFirst = nullptr;
                prop = nullptr;
            }
        }

    portalList.clear();

    float distanceExit = 0.f;
    Portal *exitSelected = nullptr, *spawnerSelected = nullptr;

    for (auto& portal : this->manager->portals)
        if (portal->type == PortalType::ptSpawner)
        {
            spawnerSelected = portal;
            break;
        }

    if (!spawnerSelected)
    {
        Json::crashReport(11, "Spawner point not found!");
        return false;
    }
         
    sf::FloatRect portalExitArea(0.f, 0.f, 0.f, 0.f);
    for (auto& portal : this->manager->portals)
        if (portal->type == PortalType::ptExit)
        {
            float currentDistance = MathLib::getDistance(sf::Vector2f(spawnerSelected->regionFloat.left, spawnerSelected->region.top), sf::Vector2f(portal->regionFloat.left, portal->region.top));
            if (currentDistance > distanceExit || distanceExit == 0.f)
            {
                distanceExit = currentDistance;
                exitSelected = portal;
                portalExitArea = portal->regionFloat;
            }
                
        }

    if (!exitSelected)
    {
        Json::crashReport(12, "Exit point not found!");
        return false;
    }

    std::vector<Portal*> portalListExit;
    portalListExit.clear();

    for (auto& portal : this->manager->portals)
        if (portal->type == PortalType::ptExit && portal != exitSelected)
            portalListExit.emplace_back(portal);

    for (auto& portal : portalListExit)
            this->manager->delPortal(*portal);

    portalListExit.clear();

    Environment* environment = new Environment(exitDoorTexture, sf::Vector2f(exitSelected->regionFloat.left, exitSelected->regionFloat.top), this->manager);
    environment->variable = "exit";

    if (portalExitArea.width < environment->model->sprite->getGlobalBounds().width)
        environment->model->sprite->setPosition(sf::Vector2f(environment->model->sprite->getPosition().x - environment->model->sprite->getGlobalBounds().width * 0.5f + portalExitArea.width * 0.5f, environment->model->sprite->getPosition().y));

    this->manager->addEnvironment(*environment, true); 

    this->manager->generatePathNodes();

    /*pega o pathNode onde se gerou o exit e reserva na memoria pra nao deixar que gere nenhum outro conteudo sobre ele*/
    std::shared_ptr<PathNode> nodeExit = nullptr;
    for (auto& pathNode : this->manager->pathNodes)
        if (pathNode->area.intersects(exitSelected->regionFloat))
        {
            nodeExit = pathNode;
            break;
        }  

    if (unitsList.size() > 0 && this->manager->pathNodes.size() > 0)
        for (int index = 0; index < unitSpawnLimit; index++)
        {
            std::shared_ptr<PathNode> selectedNode = nullptr;
            bool spawnPointFound = false;

            bool portalFound = false;
            bool guardianFound = false;
            sf::Vector2f unitSpawnPoint = sf::Vector2f(0.f, 0.f);
            for (auto& portalIndex : this->manager->portals)
                if (portalIndex->type == PortalType::ptGuardian && portalIndex->enabled)
                {
                    portalIndex->enabled = false;
                    unitSpawnPoint = sf::Vector2f(portalIndex->regionFloat.left, portalIndex->regionFloat.top);
                    portalFound = true;
                    guardianFound = true;
                    break;
                }

            do
            {
                int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
                int selectedIndex = 0;
                for (auto& object : this->manager->pathNodes)
                {
                    if (selectedIndex == randomNumber)
                    {
                        selectedNode = object;
                        break;
                    }
                    selectedIndex++;
                }

                spawnPointFound = (MathLib::getDistance(sf::Vector2f(spawnerSelected->regionFloat.left, spawnerSelected->region.top), sf::Vector2f(selectedNode->area.left, selectedNode->area.top)) > unitSpawnRange);

                if (nodeExit && spawnPointFound)
                    spawnPointFound = (!nodeExit->area.intersects(selectedNode->area));

                if (spawnPointFound)
                    unitSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);

            } while (!spawnPointFound);

            int unitSelectedValue = MathLib::getRandomNumberList(unitsList.size());
            this->currentGuardian = guardianFound ? unitSelectedValue : this->currentGuardian;

            Unit* unit = new Unit("characters/" + unitsList.at(unitSelectedValue),
                                  unitSpawnPoint,
                                  2,
                                  this->manager);

            for (auto& itemDrop : this->itemsDrop)
                if (itemDrop.name == unit->getName())
                {
                    if (MathLib::checkProbabilityPercentage(itemDrop.chance))
                        unit->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));
                    break;
                }

            this->manager->addUnit(*unit);
        
        }

    for (int index = 0; index < this->quest.itemTotal; index++)
        this->generateItem(this->quest.itemData);
    this->generateUnit(this->quest.guardianData);

    this->generateChests(chestsList, chestSpawnLimit);
    this->generateItems(itemsList, itemSpawnLimit);
    this->generateItems(foodsList, foodSpawnLimit);
    this->generateShrines(shrinesList, chestSpawnLimit);

    /*fazer mesma coisa com mercado abaixo, colocando parametro de porcentagem*/

    bool merchantSpawn = (MathLib::getRandomNumber(1, 100) <= merchantSpawnChance * 100.f) && merchantsList.size() > 0 && this->manager->pathNodes.size() > 0;

    if (merchantSpawn)
    {
        std::shared_ptr<PathNode> selectedNode = nullptr;
        bool spawnPointFound = false;

        do
        {
            int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
            int selectedIndex = 0;
            for (auto& object : this->manager->pathNodes)
            {
                if (selectedIndex == randomNumber)
                {
                    spawnPointFound = true;
                    selectedNode = object;
                    break;
                }
                selectedIndex++;
            }

            if (nodeExit && spawnPointFound)
                spawnPointFound = (!nodeExit->area.intersects(selectedNode->area));

        } while (!spawnPointFound);

        Merchant* merchant = new Merchant("merchants/stores/" + merchantsList.at(MathLib::getRandomNumberList(merchantsList.size())), sf::Vector2f(selectedNode->area.left, selectedNode->area.top), this->manager);
        this->manager->addMerchant(*merchant);
    }

    bool useSpecialExit = (MathLib::getRandomNumber(1, 100) <= specialExitsChance * 100.f) && specialExitsList.size() > 0;

    if (useSpecialExit)
        this->specialExit = specialExitsList.at(MathLib::getRandomNumberList(specialExitsList.size()));

    this->manager->generateRandom(); 

    this->stageLevel++;

    return true;
}

bool Map::generateMapForConnector(sf::Vector2f position, std::vector<std::string> listFiles, Portal* portalSelected)
{
    std::string chunkSelected = "";
    sf::Vector2f positionChunk = position;

    int directionDesired = 0;

    while (chunkSelected == "")
    {
        chunkSelected = listFiles[MathLib::getRandomNumberList(listFiles.size())];

        if (portalSelected->direction == 0)
            directionDesired = 2;
        else if (portalSelected->direction == 1)
            directionDesired = 3;
        else if (portalSelected->direction == 2)
            directionDesired = 0;
        else if (portalSelected->direction == 3)
            directionDesired = 1;

        json jsonFileChunkSelected = Json::loadFromFile(chunkSelected);

        std::string field = "portal";
        std::string dimensionField = "dimensions";

        bool directionFound = false;
        sf::Vector2f positionChunkSelected(0.f, 0.f);
        sf::Vector2f chunkSelectedGlobalSize(0.f, 0.f);

        for (int index = 0; index < jsonFileChunkSelected[field].size(); index++)
        {
            std::string typeName = Json::getString(jsonFileChunkSelected[field][index].value("type", ""));

            if (typeName == "connector")
            {
                for (int dimensionIndex = 0; dimensionIndex < jsonFileChunkSelected[field][index][dimensionField].size(); dimensionIndex++)
                {
                    int directionSelected = jsonFileChunkSelected[field][index][dimensionField][dimensionIndex].value("direction", 0);
                    if (directionSelected == directionDesired)
                    {
                        positionChunkSelected = sf::Vector2f(jsonFileChunkSelected[field][index][dimensionField][dimensionIndex].value("x", 0.f),
                                                             jsonFileChunkSelected[field][index][dimensionField][dimensionIndex].value("y", 0.f));
                        chunkSelectedGlobalSize = sf::Vector2f(jsonFileChunkSelected.value("map-size-x", 0.f), jsonFileChunkSelected.value("map-size-y", 0.f));
                        directionFound = true;
                        break;
                    }
                }
                break;
            }
        }

        jsonFileChunkSelected.clear();

        if (!directionFound)
        {
            chunkSelected = "";
            continue;
        }

        if (portalSelected->direction == 0)
            positionChunk = sf::Vector2f(-portalSelected->regionFloat.left + positionChunkSelected.x,
                                         -portalSelected->regionFloat.top + chunkSelectedGlobalSize.y - portalSelected->regionFloat.height);
        else if (portalSelected->direction == 1)
            positionChunk = sf::Vector2f(-portalSelected->regionFloat.left,
                                         -portalSelected->regionFloat.top + positionChunkSelected.y);
        else if (portalSelected->direction == 2)
            positionChunk = sf::Vector2f(-portalSelected->regionFloat.left + positionChunkSelected.x,
                                         -portalSelected->regionFloat.top);
        else if (portalSelected->direction == 3)
            positionChunk = sf::Vector2f(-portalSelected->regionFloat.left + chunkSelectedGlobalSize.x - portalSelected->regionFloat.width,
                                         -portalSelected->regionFloat.top + positionChunkSelected.y);
    }

    bool validChunk = true;
    for (auto &chunkArea : this->chunkProtection)
        if (chunkArea.contains(positionChunk))
        {
            validChunk = false;
            break;
        }

    if (validChunk)
        this->createMap(chunkSelected, positionChunk, false, directionDesired);

    return validChunk;
}

bool Map::generateUnits(std::vector<std::string> unitsList, int unitSpawnLimit)
{
    if (unitsList.size() > 0)
        for (int index = 0; index < unitSpawnLimit; index++)
        {
            bool portalFound = false, guardianFound = false;
            sf::Vector2f unitSpawnPoint = sf::Vector2f(0.f, 0.f);
            for (auto& portalIndex : this->manager->portals)
                if (portalIndex->type == PortalType::ptGuardian && portalIndex->enabled)
                {
                    portalIndex->enabled = false;
                    unitSpawnPoint = sf::Vector2f(portalIndex->regionFloat.left, portalIndex->regionFloat.top);
                    portalFound = true;
                    guardianFound = true;
                    break;
                }

            if (portalFound)
            {
                int unitSelectedValue = MathLib::getRandomNumberList(unitsList.size());
                this->currentGuardian = guardianFound ? unitSelectedValue : this->currentGuardian;

                Unit* unit = new Unit("characters/" + unitsList.at(unitSelectedValue), unitSpawnPoint, 2, this->manager);

                for (auto& itemDrop : this->itemsDrop)
                    if (itemDrop.name == unit->getName())
                    {
                        if (MathLib::checkProbabilityPercentage(itemDrop.chance))
                            unit->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));
                        break;
                    }

                this->manager->addUnit(*unit);
            }
        }

    return true;
}

bool Map::generateChests(std::vector<std::string> unitsList, int chestSpawnLimit)
{
    if (chestSpawnLimit <= 0 || unitsList.size() <= 0)
        return false;

    for (int index = 0; index < chestSpawnLimit; index++)
    {
        std::shared_ptr<PathNode> selectedNode = nullptr;
        bool spawnPointFound = false;

        bool portalFound = false;
        sf::Vector2f unitSpawnPoint = sf::Vector2f(0.f, 0.f);
        
        if (this->manager->pathNodes.size() <= 0)
            this->manager->generatePathNodes();

        do
        {
            int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
            int selectedIndex = 0;
            for (auto& object : this->manager->pathNodes)
            {
                if (selectedIndex == randomNumber)
                {
                    selectedNode = object;
                    break;
                }
                selectedIndex++;
            }

            unitSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);
            spawnPointFound = true;

        } while (!spawnPointFound);

        Unit* unit = new Unit("characters/" + unitsList.at(MathLib::getRandomNumberList(unitsList.size())),
                              unitSpawnPoint,
                              2,
                              this->manager);

        for (auto& itemDrop : this->itemsDrop)
            if (itemDrop.name == unit->getName())
            {
                unit->itemDrops.emplace_back(itemDrop.list.at(MathLib::getRandomNumberList(itemDrop.list.size())));
                break;
            }

        this->manager->addUnit(*unit);
    }

    return true;
}

bool Map::generateShrines(std::vector<std::string> unitsList, int shrineSpawnLimit)
{
    if (shrineSpawnLimit <= 0 || unitsList.size() <= 0)
        return false;

    for (int index = 0; index < shrineSpawnLimit; index++)
    {
        std::shared_ptr<PathNode> selectedNode = nullptr;
        bool spawnPointFound = false;

        bool portalFound = false;
        sf::Vector2f unitSpawnPoint = sf::Vector2f(0.f, 0.f);

        if (this->manager->pathNodes.size() <= 0)
            this->manager->generatePathNodes();

        do
        {
            int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
            int selectedIndex = 0;
            for (auto& object : this->manager->pathNodes)
            {
                if (selectedIndex == randomNumber)
                {
                    selectedNode = object;
                    break;
                }
                selectedIndex++;
            }

            unitSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);
            spawnPointFound = true;

        } while (!spawnPointFound);

        Unit* unit = new Unit("characters/" + unitsList.at(MathLib::getRandomNumberList(unitsList.size())), unitSpawnPoint, 1, this->manager);

        this->manager->addUnit(*unit);
    }

    return true;
}

bool Map::generateUnit(std::string unitName)
{
    if (unitName == "")
        return false;

    std::shared_ptr<PathNode> selectedNode = nullptr;
    bool spawnPointFound = false;

    bool portalFound = false;
    sf::Vector2f unitSpawnPoint = sf::Vector2f(0.f, 0.f);

    if (this->manager->pathNodes.size() <= 0)
        this->manager->generatePathNodes();
    do
    {
        int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
        int selectedIndex = 0;
        for (auto& object : this->manager->pathNodes)
        {
            if (selectedIndex == randomNumber)
            {
                selectedNode = object;
                break;
            }
            selectedIndex++;
        }

        unitSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);
        spawnPointFound = true;

    } while (!spawnPointFound);

    Unit* unit = new Unit(unitName, unitSpawnPoint, 2, this->manager);

    this->manager->addUnit(*unit);

    return true;
}

bool Map::generateItem(std::string itemName)
{
    if (itemName == "")
        return false;

    std::shared_ptr<PathNode> selectedNode = nullptr;
    bool spawnPointFound = false;

    bool portalFound = false;
    sf::Vector2f itemSpawnPoint = sf::Vector2f(0.f, 0.f);

    if (this->manager->pathNodes.size() <= 0)
        this->manager->generatePathNodes();

    do
    {
        int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
        int selectedIndex = 0;
        for (auto& object : this->manager->pathNodes)
        {
            if (selectedIndex == randomNumber)
            {
                selectedNode = object;
                break;
            }
            selectedIndex++;
        }

        itemSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);
        spawnPointFound = true;

    } while (!spawnPointFound);

    Item* item = new Item("items/" + itemName, itemSpawnPoint, this->manager);

    this->manager->addItem(*item);

    return true;
}

bool Map::generateItems(std::vector<std::string> itemsList, int itemSpawnLimit)
{
    if (itemSpawnLimit <= 0 || itemsList.size() <= 0)
        return false;

    for (int index = 0; index < itemSpawnLimit; index++)
    {
        std::shared_ptr<PathNode> selectedNode = nullptr;
        bool spawnPointFound = false;

        bool portalFound = false;
        sf::Vector2f itemSpawnPoint = sf::Vector2f(0.f, 0.f);

        if (this->manager->pathNodes.size() <= 0)
            this->manager->generatePathNodes();
        
        do
        {
            int randomNumber = MathLib::getRandomNumberList(this->manager->pathNodes.size());
            int selectedIndex = 0;
            for (auto& object : this->manager->pathNodes)
            {
                if (selectedIndex == randomNumber)
                {
                    selectedNode = object;
                    break;
                }
                selectedIndex++;
            }

            itemSpawnPoint = sf::Vector2f(selectedNode->area.left, selectedNode->area.top);
            spawnPointFound = true;

        } while (!spawnPointFound);

        Item *item = new Item("items/" + itemsList.at(MathLib::getRandomNumberList(itemsList.size())),
                              itemSpawnPoint,
                              this->manager);

        this->manager->addItem(*item);
    }

    return true;
}

bool Map::generateMapChunks()
{
    this->chunks.clear();

    sf::Vector2f areaDimension(256.f, 256.f);

    sf::Vector2i matrixLimit = sf::Vector2i(div(static_cast<int>(this->regionPointHighest.x - this->regionPointLowerest.x), static_cast<int>(areaDimension.x)).quot,
                                            div(static_cast<int>(this->regionPointHighest.y - this->regionPointLowerest.y), static_cast<int>(areaDimension.y)).quot);
    for (int i = 0; i < matrixLimit.x; i++)
        for (int j = 0; j < matrixLimit.y; j++)
        {
            Chunk chunk;
            chunk.props.clear();

            chunk.area = sf::FloatRect(this->regionPointLowerest.x + i * areaDimension.x,
                                       this->regionPointLowerest.y + j * areaDimension.y,
                                       areaDimension.x, 
                                       areaDimension.y);

            for (auto& prop : this->manager->props)
                if (chunk.area.intersects(prop->model->sprite->getGlobalBounds()))
                    chunk.props.push_back(prop);

            this->chunks.emplace_back(chunk);
        }

    std::list<Edge> edgesList, edgesListAux, edgesListUsed;
    edgesList.clear();
    edgesListAux.clear();
    edgesListUsed.clear();

    for (auto& edge : this->edges)
    {  
        int count = 0;
        for (auto& subEdge : this->edges)
            if (subEdge.positionBegin == edge.positionBegin && subEdge.positionEnd == edge.positionEnd) count++;

        if (count < 2)
            edgesList.emplace_back(edge);      
    }

    bool fixed = false;
    do
    {
        fixed = false;
        for (auto& edge : edgesList)
        {
            bool found = false;

            for (auto& subEdge : edgesListUsed)
                if (subEdge.positionBegin == edge.positionBegin && subEdge.positionEnd == edge.positionEnd)
                {
                    found = true;
                    break;
                }

            if (found)
                continue;

            Edge edgeNew = edge;
            for (auto& subEdge : edgesList)
            {
                if (edgeNew.positionEnd == subEdge.positionBegin && edgeNew.positionBegin.y == subEdge.positionBegin.y && edgeNew.positionEnd.y == subEdge.positionEnd.y)
                {
                    edgeNew.positionEnd = subEdge.positionEnd;
                    edgesListUsed.emplace_back(subEdge);
                    fixed = true;
                    continue;
                }

                else if (edgeNew.positionEnd == subEdge.positionBegin && edgeNew.positionBegin.x == subEdge.positionBegin.x && edgeNew.positionEnd.x == subEdge.positionEnd.x)
                {
                    edgeNew.positionEnd = subEdge.positionEnd;
                    edgesListUsed.emplace_back(subEdge);
                    fixed = true;
                    continue;
                }

            }
            edgesListAux.emplace_back(edgeNew);
        }

        edgesList.clear();
        for (auto& edge : edgesListAux)
            edgesList.emplace_back(edge);
        edgesListAux.clear();
        edgesListUsed.clear();
    } while (fixed);
    
    this->edges.clear();
    for (auto& edge : edgesList)
    {
        edge.props.clear();
        for (auto& prop : this->manager->props)
            if (MathLib::getLineCollision(prop->model->sprite->getGlobalBounds(), edge.positionBegin, edge.positionEnd))
                edge.props.emplace_back(prop);

        this->edges.emplace_back(edge);
    }

    return true;
}

bool Map::addGraveyard(Unit* unit)
{
    if (!unit->hero && !unit->summoned && !unit->elite && !unit->isSegment && !unit->invincible)
        this->graveyard.emplace_back(GraveyardUnit{ unit->getId(), TextLib::removeFileExtension(unit->originFile) });

    return true;
}
std::string Map::callFromGraveyard(std::string unitSource, bool remove)
{
    GraveyardUnit unitDefault = {0, ""};
    bool avaiable = false;
    int indexDefault = 0;
    for (auto& graveyardUnit : this->graveyard)
        if (graveyardUnit.filename != unitSource)
        {
            unitDefault = graveyardUnit;
            avaiable = true;
            break;
        }
        else
            indexDefault++;

    if (avaiable)
    {
        GraveyardUnit unitSelected = {0, ""};
        int indexSelected = MathLib::getRandomNumberList(this->graveyard.size()), 
            index = 0;
        for (auto& graveyardUnit : this->graveyard)
        {
            if (index == indexSelected && graveyardUnit.filename != unitSource)
            {
                unitSelected = graveyardUnit;
                break;
            }
            index++;
        }

        if (unitSelected.filename == "")
            unitSelected = unitDefault;

        if (remove)
            this->graveyard.erase(std::remove_if(this->graveyard.begin(),
                                                 this->graveyard.end(),
                                                 [unitSelected](GraveyardUnit graveyardUnit) {return graveyardUnit.id == unitSelected.id; }),
                                                 this->graveyard.end());

        return unitSelected.filename;
    }

    return "";
}