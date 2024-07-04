#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "weather.hpp"
#include "../library/json.hpp"

#pragma once 

#ifndef MAP_HPP
#define MAP_HPP

enum class MapObjectType {motTerrain, motProp, motEnvironment, motUnit, motPortal, motPlayer, motItem, motTrigger, motMerchant};
enum class MapLoadType {mltNormal, mltMenu};

class Prop;

struct ItemDrop
{
    std::string name;
    int chance;
    std::vector<std::string> list;
};

struct MapObjectTypeData
{
    int player = -1;
    bool allowTerrainTeleport = true;
    bool frontside = false;
    int priority = 0;
    std::string variable = "";
    bool destructible = false;
    bool deathAllowed = false;
    int subtype = 0;
    int autoPriority = 0;
};

struct Particles
{
    std::vector<std::string> textures;
    sf::Vector2f direction;
    sf::Vector2f size;
    float frequencyRate;
    float frequency;
    float speed;
    float duration;
    sf::Vector2f speedVariation;
    bool active;

};

struct Edge
{
    sf::Vector2f positionBegin;
    sf::Vector2f positionEnd;
    std::vector<Prop*> props;
};

struct Chunk
{
    sf::FloatRect area;
    std::list<Prop*> props;
};

struct Quest
{
    int enemiesDefeated;
    int enemiesDefeatCount;
    int itemTotal;
    int itemTotalGet;
    std::string getItemName;
    std::string itemCaption;
    std::string itemData;
    std::string portalAnimation;
    std::string exitDoorTexture;
    std::string guardianData;
    std::string guardianCaption;
    std::string guardianName;
    bool itemGot;
    bool completed;
    bool active;
    bool triggered;
};

struct GraveyardUnit
{
    int id;
    std::string filename;
};

class Manager;

class Model;

class Portal;

class Unit;

class Map
{
    public:
        sf::Vector2f globalSize;
        std::string mapname;
        std::string exit;
        std::string specialExit;
        std::string sliderSfx;
        Weather* weather;
        bool boss;
        bool loadFile;
        bool minimapEnabled;
        bool extraModeInfo;
        std::list<ItemDrop> itemsDrop;
        Manager* manager;
        Particles particles;
        int seed;
        int stageLevel;
        int currentGuardian;
        sf::Vector2f regionPointLowerest;
        sf::Vector2f regionPointHighest;
        std::vector<Chunk> chunks;
        std::vector<Edge> edges;
        std::vector<sf::FloatRect> chunkProtection;
        std::list<GraveyardUnit> graveyard;
        std::vector<std::string> musics;
        std::vector<std::string> introSound;
        Quest quest;

        bool loadMap(Manager &manager, std::string filename, bool loadFile = false, MapLoadType type = MapLoadType::mltNormal, sf::Vector2f position = sf::Vector2f(0.f, 0.f));
        bool unloadMap(Manager &manager);

        bool loadData(MapObjectType type, json& jsonFile, Manager &manager, sf::Vector2f defaultPosition, bool initialChunk = false, int portalChunkGeneratedIndex = -1);
        bool loadItem(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition);
        bool loadUnit(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition);
        bool loadMerchant(json& jsonFile, Manager& manager, sf::Vector2f defaultPosition);
        bool loadPortal(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition, bool initialChunk = false, int portalChunkGeneratedIndex = -1);
        bool loadPlayer(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition);
        bool loadTrigger(json& jsonFile, Manager &manager, sf::Vector2f defaultPosition);
        bool loadWeather(json& jsonFile, Manager &manager);
        bool loadMusic(json& jsonFile, Manager &manager);
        bool loadParticles(json& jsonFile, Manager& manager);
        bool loadParticles(std::string name, Manager& manager);
        bool playMusic(std::string music, Manager &manager);
        bool loadTriggerParameters(json jsonFile, std::vector<std::string>& text, std::vector<int>& integers, std::vector<float>& floats, std::vector<bool>& booleans);
        bool loadScript(std::string filename, Manager& manager, sf::Vector2f defaultPosition);
        bool loadTerrainDefault(json &jsonFile, Manager &manager);

        bool checkAreaWalkable(sf::FloatRect area, bool terrainOnly = false, bool pathNodeGeneration = false);
        bool checkForNearbyProp(Unit* unit, float range, bool edges = true);

        bool generateSeed();
        bool generateMap(std::string filename);
        bool createMap(std::string filename, sf::Vector2f position = sf::Vector2f(0.f, 0.f), bool initialChunk = false, int portalChunkGeneratedIndex = -1);
        bool createMap(json& jsonFile, Manager& manager, std::string filename, MapLoadType type = MapLoadType::mltNormal, sf::Vector2f position = sf::Vector2f(0.f, 0.f), bool initialChunk = false, int portalChunkGeneratedIndex = -1);
        bool generateMapForConnector(sf::Vector2f position, std::vector<std::string> listFiles, Portal* portalSelected);

        bool generateMapChunks();
        bool generateUnits(std::vector<std::string> unitsList, int unitSpawnLimit);
        bool generateChests(std::vector<std::string> unitsList, int chestSpawnLimit);
        bool generateItems(std::vector<std::string> itemsList, int itemSpawnLimit);
        bool generateShrines(std::vector<std::string> unitsList, int shrineSpawnLimit);
        bool generateItem(std::string itemName);
        bool generateUnit(std::string unitName);

        bool updateParticles(float timer);
        bool updateQuest(std::string origin = "");

        bool addGraveyard(Unit* unit);
        std::string callFromGraveyard(std::string unitSource, bool remove = true);

        Model *addObject(MapObjectType type, std::string dataname, sf::Vector2f position, Manager &manager, MapObjectTypeData data);

        bool editModelProperties(Model *model, float rotation, float scale);
        json loadMapConfig(std::string filename);

        Map(Manager *manager);
        ~Map();

};

#endif
