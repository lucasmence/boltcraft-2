#include <string>
#include <vector>

#pragma once 

#ifndef ACTION_HPP
#define ACTION_HPP

enum class ActionType {atNone,
                       atGameEventChange,
                       atCameraMoveUnit,
                       atCameraLockHero,
                       atMenuShow,
                       atSystemSleep,
                       atTextDialog,
                       atUnitIntelligenceRangeMinChange,
                       atSetGoldAllPlayers,
                       atTextMessageBox,
                       atTextDialogBox,
                       atAddGoldAllPlayers,
                       atSpawnItem,
                       atAddItem, 
                       atTriggerReset,
                       atRemoveSkillAll,
                       atRemovePassiveAll,
                       atClearStorage,
                       atAddSkill,
                       atAddPassive, 
                       atDisableSkill, 
                       atSetGameContext,
                       atUnitEditStatus,
                       atSpawnUnit,
                       atSpawnUnitRegion,
                       atUnitEditExp,
                       atUnitPause,
                       atUniUnpause,
                       atAddSpecialEffect,
                       atUnitTeleport,
                       atUnitKill,
                       atUnitRemove,
                       atUnitChangeName,
                       atItemRemove,
                       atUnitCastSkill,
                       atSpawnMerchant,
                       atMerchantRemove,
                       atMerchantRemoveAll, 
                       atMerchantUpdate, 
                       atUnitMassEnemyKill,
                       atUnitMassKillType,
                       atDeleteSave,
                       atGameSelectSubclass,
                       atUnitHide,
                       atUnitUnhide,
                       atAddSfx,
                       atPlayAnimation,
                       atCallEvent,
                       atPropPlayAnimation,
                       atEnvironmentPlayAnimation,
                       atCameraMoveProp,
                       atCameraMoveRegion,
                       atCameraShake,
                       atPlaySound,
                       atPortalEnable,
                       atSetGlobalVariable,
                       atPropKill,
                       atBlockMapTeleport,
                       atUnitCastSkillRegion,
                       atUnitTeleportRegion,
                       atUnitMoveUnit,
                       atUnitMoveRegion,
                       atSpawnItemRegion,
                       atRegionTerrainAnimation,
                       atRegionTerrainRemove,
                       atApplyMapFog,
                       atBreakMapFog,
                       atMusicChange,
                       atSpawnEnvironment,
                       atMusicPause,
                       atTravelBlock,
                       atUnitSetDialogValue,
                       atWallRemove,
                       atCheckOfficialCustomMap,
                       atCheckCampaignEndgame,
                       atCheckCampaignFinal,
                       atChangeMassEnvironment, 
                       atChangeMapParticles,
                       atShowHelpTooltip,
                       atResetUnit,
                       atRemoveSkillsHotkey,
                       atAddEnvironmentSfx,
                       atAddEnvironmentSfxRegion,
                       atEnableSkillTree,
                       atClearSkillTree,
                       atClearPassiveTree,
                       atSetFood,
                       atMoveAllItemsRegion,
                       atTakeAllItemsRegion,
                       atMinimapDisable,
                       atEnvironmentPlayAnimationRegion,
                       atAddWall,
                       atFogToggle,
                       atAddIntroSound,
                       atPlayIntroSound,
                       atEraseWorld,
                       atExitTrigger,
                       atShowCreditsLabel,
                       atToggleControl,
                       atToggleExtraModes,
                       atExtraModesInfo
}; 

class Manager;

class Unit;

class Action
{
    public:
        Manager *manager;
        bool enabled;
        ActionType actionType;
        bool condition;
        Unit *unit;
        std::string unitName;
        std::vector<std::string> text;
        std::vector<int> integers;
        std::vector<float> floats;
        std::vector<bool> booleans;
        int integerValue;
        float floatValue;
        float timeElapsed;
        bool activated;
        bool singleThread;
        bool isRunning;

        Action(Manager *manager, std::string actionType, bool condition = true);
        ~Action();
        bool execute(float timer);
        bool updateUnit(std::string name = "", bool checkAlive = true);
        bool checkUnit(std::string name = "", bool setNull = false, bool checkAlive = true);
};

#endif
