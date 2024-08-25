#include <list>
#include <vector>
#include <iostream>
#include <typeinfo>
#include <cstdlib>
#include <boost/lexical_cast.hpp>
#include <SFML/Audio.hpp>
#include <Candle/RadialLight.hpp>
#include <Candle/LightingArea.hpp>

#include "unit/unit.hpp"
#include "world/prop.hpp"
#include "world/environment.hpp"
#include "sfx/specialEffect.hpp"
#include "skill/missile.hpp"
#include "menu/menu.hpp"
#include "skill/skillpath.hpp"
#include "text/floatingText.hpp"
#include "player/player.hpp"
#include "player/message.hpp"
#include "hud/hud.hpp"
#include "world/map.hpp"
#include "portal/portal.hpp"
#include "text/language.hpp"
#include "world/terrain.hpp"
#include "memory/mapSave.hpp"
#include "memory/datafileLoader.hpp"
#include "memory/listener.hpp"
#include "item/item.hpp"
#include "item/merchant.hpp"
#include "trigger/trigger.hpp"
#include "library/log.hpp"
#include "library/constant.hpp"
#include "library/searchLib.hpp"
#include "memory/save.hpp"
#include "model/textureLoader.hpp"
#include "movement/path.hpp"
#include "passive/passive.hpp"
#include "text/messageBox.hpp"
#include "text/dialogBox.hpp"
#include "external/steam/isteamuserstats.h"

#pragma once

#ifndef MANAGER_HPP
#define MANAGER_HPP

enum class CurrentGameEvent {cgeMenu, cgeStage, cgeLoading, cgeCinematic};

struct Data
{
    int asInteger;
    float asFloat;
    std::string asString;
    bool asBoolean;
};

struct GlobalVariable
{
    std::string name;
    bool value;
};

struct GlobalSettings
{
    std::string version;
    std::string caption;
    std::string author;
    std::string gameMode;
    bool multiplayer;
    bool steam;
    bool languageChanged;
    bool fog = false;
    bool useRest = true;
    bool food = true;
    bool deathParticle = false;
    bool storageAbilityPassive = true;
    bool debugMode = false;
    bool extraModes = false;
    bool hardcore = false;
    bool showVertexSight = false;
    bool showPolygonsSight = false;
    bool showMapEdges = false;
    bool itemsGravity = false;
    bool itemsBounce = false;
    bool saveStages = true;
    bool pathShow = false;
    bool passivesLimitEnabled = false;
    bool npcDamageOvertimeLethal = false;
    bool goldDrop = true;
    bool hudStatus = true;
    bool tutorialStarted = false;
    int levelCap = 25;
    int minimapCheckInterval = 0.15f;
    float volumeMusic = 10.f;
    float volumeGeneral = 20.f;
    float pathfindingCooldown = 0.2f;
};

struct AchievementData
{
    bool spellburst;
    bool mesmer;
    bool lavaDeath;
    bool reflect;
    bool madnessTotemKill;
    bool madnessTotemSpawn;
};

class Manager
{
public:
    const int FONT_SIZE = 16;

    GlobalSettings globalSettings;
    Map *worldMap;
    Hud *hud;
    Menu *menu;
    Language *language;
    sf::Font *font;
    sf::Music *music;
    sf::View *view;
    Log *log;
    Model *cursor;
    Message message;
    MessageBoxObject* messageBox;
    DialogMessageBox* dialogBox;
    ISteamUserStats* m_pSteamUserStats;
    AchievementData achievementData;

    std::list <sf::Sound*> sounds;
    std::list <Portal*> portals;
    std::list <Unit*> units;
    std::list <Prop*> props;
    std::list <Object*> objects;
    std::list <Environment*> environments;
    std::list <Environment*> environmentsFront;
    std::list <Terrain*> terrain;
    std::list <Missile*> missiles;
    std::list <Ability*> abilities;
    std::list <Passive*> passives;
    std::list <SpecialEffect*> specialEffects;
    std::list <SpecialEffect*> specialEffectsBehind;
    std::list <FloatingText*> floatingTexts;
    std::list <Player*> players;
    std::list <MapSave*> mapsSave;
    std::list <Item*> items;
    std::list <Merchant*> merchants;
    std::list <Trigger*> triggers;
    std::list <TextureLoader*> texturesList;
    std::list <Model*> shadows;
    std::list <Model*> particles;
    std::list <std::shared_ptr<PathNode>> pathNodes;
    std::list <datafileloader::datafile> datafileModelHud;
    std::list <datafileloader::datafile> datafileModelGeneral;
    std::list <save::SaveDataGeneral> saveDataGeneralList;
    std::list <listener::Listener> listenerList;
    std::list <GlobalVariable> globalVariables;
    std::vector <std::string> mapsListAllowed;
    std::vector<int> goldCoinsValue;
    std::vector<std::string> goldCoinsItem;

    std::vector<constant::ConstantData> constantList;
    std::vector<ItemDropData> itemDropList;
    std::vector<ItemDropData> itemDropListEnvironment;
    std::vector<ItemDropData> itemDropListEnvironmentHit;

    sf::Vector2f cameraFinalPosition;
    sf::Vector2f cameraSpeed;
    sf::Vector2f viewPosition;
    sf::Vector2i resolution;

    sf::RenderWindow* window;
    sf::Image mainIcon;
    sf::Clock clock;
    sf::Color screenBackground;

    candle::RadialLight candleLight;
    candle::LightingArea* candleFog;
    candle::LightingArea* candleGlobalFog;

    long int entityCount = 1;
    int volumeMusic = 2;
    int volumeGeneral = 5;
    int cameraShakePosition = 1;

    float clockInterval = 0.01f;
    float fpsValue = 0.f;
    float fpsTimer = 0.f;
    float clickInterval = 0.f;
    float loadingInterval = 0.f;
    float screenScale = 1.f;
    float goldPerLevel = 3.f;
    float foodConsumptionPerSecond = 0.3f;
    float starvationDamagePerSecond = 5.f;
    float starvationHealthMaxLimit = 0.5f;
    float elitePercentageDamageReduction = 0.f;
    float tenacityPercentageDamageReduction = 0.f;
    float healthRestorePerLevel = 0.f;
    float pathNodeUpdateInterval = 0.f;
    float cameraShakeTime = 0.f;
    float cameraShakeChange = 0.f;
    float cameraMoveTimer = 0.f;
    float pathNodeSize = 64.f;
    float pathNodeMinimapSize = 64.f;
    float cooldownQuestWarning = 0.f;
    float slideCooldown = 5.f;
    sf::Vector2f pathNodeDimension;

    CurrentGameEvent currentGameEvent = CurrentGameEvent::cgeMenu;

    bool fullscreenMode = true;
    bool lookedCamera = true;
    bool screenInitialization = false;
    bool adaptViewport = false;
    bool clientFreezeClick = false;
    bool autoSortActivableItems = true;
    bool deletingTerrain = false;
    bool stageLoading = false;
    bool stageLoadingFinal = false;
    bool moveStage = false;
    bool useMapSave = false;
    bool resetUnitChase = false;
    bool cameraUnlock = false;
    bool useFog = false;
    bool triggerCallEvent = false;
    bool blockMapTeleport = false;
    bool teleportMerchant = false;
    bool travelBlock = false;
    bool storageClick = false;

    int spawnerIndex = 0;
    int soundIndex = 0;

    std::string savefile;
    std::string stageName;
    std::string currentMusic;
    std::string gameContext;
    std::string temporaryContext;
    std::string currentMusicName;
    std::vector<StatsTransition*> transitionStats;

    unsigned short int fontSizeNano;
    unsigned short int fontSizeMicro;
    unsigned short int fontSizeVeryTiny;
    unsigned short int fontSizeSmall;
    unsigned short int fontSizeTiny;
    unsigned short int fontSizeLittle;
    unsigned short int fontSizeNormal;
    unsigned short int fontSizeLarge;
    unsigned short int fontSizeVeryLarge;
    unsigned short int fontSizeMenuVerySmall;
    unsigned short int fontSizeMenuTiny;
    unsigned short int fontSizeMenuNormal;
    unsigned short int fontSizeMenuLarge;
    unsigned short int fontSizeTextNormal;
    unsigned short int fontSizeTextLarge;

    Manager(GlobalSettings globalSettings);
    ~Manager();

    void moveView(sf::Vector2f position);
    void setView();
    void centerView();
    void setVideoMode();
    void toggleVideoMode();
    void checkViewMapBounds();
    void checkMoveViewMapBounds(sf::Vector2f &position);
    bool checkObjectVisible(Model *model);
    void adaptMenuView(float timer);
    bool environmentsDestroy(sf::FloatRect region);
    bool environmentsDestroy(Model* model);

    void prepareTransition();
    void applyTransition();

    void update();
    void updateHud(float timer, sf::Vector2f position);
    void updateHudCinematic(float timer, sf::Vector2f position);
    void updateUnitBefore(float timer);
    void updateUnitAfter(float timer);
    void updateProp(float timer);
    void updateEnvironment(float timer);
    void updateEnvironmentFront(float timer);
    void updateLight(Model* model, PositionRegion positionRegion = PositionRegion::prCenter);
    void updateTerrain(float timer);
    void updateMissile(float timer);
    void updateFloatingText(float timer);
    void updateAbilities(float timer);
    void updatePassives(float timer);
    void updateSpecialEffect(float timer);
    void updateSpecialEffectBehind(float timer);
    void updatePortal(float timer);
    void updateMapSave(float timer);
    void updateItem(float timer);
    void updateTrigger(float timer, EventTriggered eventTriggered = EventTriggered::etgNone, int originId = 0);
    void updateMenu(float timer);
    void updateCursor(float timer);
    void updateMap(float timer);
    void updateMerchant(float timer);
    void updateShadows(float timer);
    void updateParticles(float timer);
    void updatePauseView();
    void updateMenuView(float timer);
    void updateFogDraw();
    void updateFogDrawGlobal();
    bool updateCameraMove(float timer);
    bool updateMusic();

    int groupCount(int group);

    void playSound(std::string soundname, sf::Vector2f position = sf::Vector2f(-1.f, -1.f));

    bool getCanControl();

    void event(sf::Event &event);
    sf::Vector2f getMousePosition();
    void pressMouseButton(Player &player, sf::Event::MouseButtonEvent button);

    void generatePlayer(std::string name, playerType type);
    void loadHud();

    void addObject(Object &object);
    void addUnit(Unit &unit);
    void addProp(Prop &prop, int priority = 0);
    void addEnvironment(Environment &environment, bool frontside = false, int priority = 0, bool frontList = false);
    void addTerrain(Terrain &terrain, int priority = 0, int autoPriority = 0);
    void addFloatingText(FloatingText &floatingText);
    void addMissile(Missile &missile);
    void addPlayer(Player &player);
    void addSpecialEffect(SpecialEffect &specialEffect);
    void addPortal(Portal &portal);
    void addMapSave(MapSave &mapSave);
    void addItem(Item &item);
    void addTrigger(Trigger &trigger);
    void addMerchant(Merchant& merchant);

    void addAbility(Ability &ability);
    void addPassive(Passive& passive);

    void delObject(Object &object);
    void delUnit(Unit &unit);
    void delProp(Prop &prop);
    void delEnvironment(Environment &environment);
    void delTerrain(Terrain &terrainIndex);
    void delMissile(Missile &missile);
    void delFloatingText(FloatingText &floatingText);
    void delPlayer(Player &player);
    void delSpecialEffect(SpecialEffect &specialEffect);
    void delModel(Model *model);
    void delPortal(Portal &portal);
    void delMapSave(MapSave &mapSave);
    void delItem(Item &item);
    void delMerchant(Merchant& merchant);

    void delAbility(Ability &ability);
    void delPassive(Passive& passive);

    void unloadTriggers();
    void unloadMenu();
    void unloadAllStages();
    void unloadAllLists();

    void gameOver();
    void startStage();
    void closeGame();
    void loadingScreen();
    void getFps();
    bool getLoading();
    bool pauseGame();
    bool resumeGame();
    bool loadOptions();
    bool playersOptionsClear();
    bool getGlobalVariable(std::string name, bool defaultValue = false);
    bool checkMapVisited(std::string name);
    bool setCameraTimer(float time, sf::Vector2f position);
    bool generateRandom(int seed = 0);

    bool deletePropChunk(Prop* prop);

    sf::Vector2f findNearestSafePosition(Unit *unit);
    void blockEmptyTerrain(Unit *unit);
    bool generatePathNodes();
    bool deletePathNodes();
    bool updatePathNodes();
    bool verifyPathNodes(float timer);

    bool addMessageBox(MessageBoxObject* messageBox);
    bool addMessageBox(MessageBoxType type, std::string title, std::string description, std::string icon = "", std::string slide = "");
    bool updateMessageBox(float timer, sf::Vector2f position);
    bool messageBoxClick(sf::Vector2f position, bool forced = false);
    bool checkMessageBox();

    bool addDialogBox(std::string title, std::string description, std::string portrait = "", std::string animation = "");
    bool updateDialogBox(float timer, sf::Vector2f position);
    bool dialogBoxClick(sf::Vector2f position, bool forced = false);
    bool dialogBoxKeyPress(int key);
    bool checkDialogBox();
    bool deleteSave();
    bool crashLogCheck();

    sf::FloatRect getWindowDimension();

    bool shakeCameraSet(float value);
    bool shakeCamera(float timer);
    bool generateFog(float range = 0, sf::Color color = sf::Color::Black);
    bool removeFog();
    bool updateFog();
    bool windowDraw(const sf::Drawable& drawable, const sf::RenderStates& states = sf::RenderStates::Default);
    bool draw(Model& model);
    bool draw(sf::Sprite& sprite);
    bool draw(sf::Text& text);
    bool draw(sfe::RichText& text);
    bool draw(sf::Shape& shape);
    bool display();

    sf::Texture *findTexture(std::string name, std::string textureName);

};

#endif // MANAGER_HPP
