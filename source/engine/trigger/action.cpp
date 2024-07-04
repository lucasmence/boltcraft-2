#include "action.hpp"
#include "finder.hpp"
#include "../manager.hpp"
#include "../library/sfxLib.hpp"
#include "../library/triggerLib.hpp"
#include "../library/mathLib.hpp"
#include "../skill/skillpack.hpp"
#include "../library/achievements.hpp"

Action::Action(Manager *manager, std::string actionType, bool condition)
{
    this->manager = manager;

    this->unitName = "";
    this->text.clear();
    this->integers.clear();
    this->floats.clear();
    this->booleans.clear();
    this->timeElapsed = 0.f;
    this->floatValue = 0.f;
    this->integerValue = 0;
    this->activated = true;
    this->singleThread = true;
    this->isRunning = false;
    this->unit = nullptr;
    this->actionType = ActionType::atNone;
    this->condition = condition;

    if (actionType == "game-event-change")
        this->actionType = ActionType::atGameEventChange;
    else if (actionType == "camera-move-unit")
        this->actionType = ActionType::atCameraMoveUnit;
    else if (actionType == "camera-lock-hero")
        this->actionType = ActionType::atCameraLockHero;
    else if (actionType == "menu-show")
        this->actionType = ActionType::atMenuShow;
    else if (actionType == "text-dialog")
        this->actionType = ActionType::atTextDialog;
    else if (actionType == "system-sleep")
        this->actionType = ActionType::atSystemSleep;
    else if (actionType == "unit-intelligence-range-min-change")
        this->actionType = ActionType::atUnitIntelligenceRangeMinChange;
    else if (actionType == "set-gold-all-players")
        this->actionType = ActionType::atSetGoldAllPlayers;
    else if (actionType == "text-messagebox")
        this->actionType = ActionType::atTextMessageBox;
    else if (actionType == "text-dialogbox")
        this->actionType = ActionType::atTextDialogBox;
    else if (actionType == "add-gold-all-players")
        this->actionType = ActionType::atAddGoldAllPlayers;
    else if (actionType == "spawn-item")
        this->actionType = ActionType::atSpawnItem;
    else if (actionType == "add-item")
        this->actionType = ActionType::atAddItem;
    else if (actionType == "trigger-reset")
        this->actionType = ActionType::atTriggerReset;
    else if (actionType == "remove-skill-all")
        this->actionType = ActionType::atRemoveSkillAll;
    else if (actionType == "remove-passive-all")
        this->actionType = ActionType::atRemovePassiveAll;
    else if (actionType == "clear-storage")
        this->actionType = ActionType::atClearStorage;
    else if (actionType == "add-skill")
        this->actionType = ActionType::atAddSkill;
    else if (actionType == "add-passive")
        this->actionType = ActionType::atAddPassive;
    else if (actionType == "disable-skill")
        this->actionType = ActionType::atDisableSkill;
    else if (actionType == "set-game-context")
        this->actionType = ActionType::atSetGameContext;
    else if (actionType == "unit-edit-status")
        this->actionType = ActionType::atUnitEditStatus;
    else if (actionType == "spawn-unit")
        this->actionType = ActionType::atSpawnUnit;
    else if (actionType == "spawn-unit-region")
        this->actionType = ActionType::atSpawnUnitRegion;
    else if (actionType == "unit-edit-exp")
        this->actionType = ActionType::atUnitEditExp;
    else if (actionType == "unit-pause")
        this->actionType = ActionType::atUnitPause;
    else if (actionType == "unit-unpause")
        this->actionType = ActionType::atUniUnpause;
    else if (actionType == "add-special-effect")
        this->actionType = ActionType::atAddSpecialEffect;
    else if (actionType == "unit-teleport")
        this->actionType = ActionType::atUnitTeleport;
    else if (actionType == "unit-kill")
        this->actionType = ActionType::atUnitKill;
    else if (actionType == "unit-remove")
        this->actionType = ActionType::atUnitRemove;
    else if (actionType == "unit-change-name")
        this->actionType = ActionType::atUnitChangeName;
    else if (actionType == "item-remove")
        this->actionType = ActionType::atItemRemove;
    else if (actionType == "unit-cast-skill")
        this->actionType = ActionType::atUnitCastSkill;
    else if (actionType == "spawn-merchant")
        this->actionType = ActionType::atSpawnMerchant;
    else if (actionType == "merchant-remove")
        this->actionType = ActionType::atMerchantRemove;
    else if (actionType == "merchant-remove-all")
        this->actionType = ActionType::atMerchantRemoveAll;
    else if (actionType == "merchant-update")
        this->actionType = ActionType::atMerchantUpdate;
    else if (actionType == "unit-mass-enemy-kill")
        this->actionType = ActionType::atUnitMassEnemyKill;
    else if (actionType == "unit-mass-kill-type")
        this->actionType = ActionType::atUnitMassKillType;
    else if (actionType == "delete-save")
        this->actionType = ActionType::atDeleteSave;
    else if (actionType == "game-select-subclass")
        this->actionType = ActionType::atGameSelectSubclass;
    else if (actionType == "unit-hide")
        this->actionType = ActionType::atUnitHide;
    else if (actionType == "unit-unhide")
        this->actionType = ActionType::atUnitUnhide;
    else if (actionType == "add-sfx")
        this->actionType = ActionType::atAddSfx;
    else if (actionType == "play-animation")
        this->actionType = ActionType::atPlayAnimation;
    else if (actionType == "call-event")
        this->actionType = ActionType::atCallEvent;
    else if (actionType == "prop-play-animation")
        this->actionType = ActionType::atPropPlayAnimation;
    else if (actionType == "environment-play-animation")
        this->actionType = ActionType::atEnvironmentPlayAnimation;
    else if (actionType == "camera-move-prop")
        this->actionType = ActionType::atCameraMoveProp;
    else if (actionType == "camera-move-region")
        this->actionType = ActionType::atCameraMoveRegion;
    else if (actionType == "camera-shake")
        this->actionType = ActionType::atCameraShake;
    else if (actionType == "play-sound")
        this->actionType = ActionType::atPlaySound;
    else if (actionType == "portal-enable")
        this->actionType = ActionType::atPortalEnable;
    else if (actionType == "set-global-variable")
        this->actionType = ActionType::atSetGlobalVariable;
    else if (actionType == "prop-kill")
        this->actionType = ActionType::atPropKill;
    else if (actionType == "block-map-teleport")
        this->actionType = ActionType::atBlockMapTeleport;
    else if (actionType == "unit-cast-skill-region")
        this->actionType = ActionType::atUnitCastSkillRegion;
    else if (actionType == "unit-move-unit")
        this->actionType = ActionType::atUnitMoveUnit;
    else if (actionType == "unit-move-region")
        this->actionType = ActionType::atUnitMoveRegion;
    else if (actionType == "unit-teleport-region")
        this->actionType = ActionType::atUnitTeleportRegion;
    else if (actionType == "spawn-item-region")
        this->actionType = ActionType::atSpawnItemRegion;
    else if (actionType == "region-terrain-animation")
        this->actionType = ActionType::atRegionTerrainAnimation;    
    else if (actionType == "region-terrain-remove")
        this->actionType = ActionType::atRegionTerrainRemove;
    else if (actionType == "apply-map-fog")
        this->actionType = ActionType::atApplyMapFog;
    else if (actionType == "break-map-fog")
        this->actionType = ActionType::atBreakMapFog;
    else if (actionType == "music-change")
        this->actionType = ActionType::atMusicChange;
    else if (actionType == "spawn-environment")
        this->actionType = ActionType::atSpawnEnvironment;
    else if (actionType == "music-pause")
        this->actionType = ActionType::atMusicPause;
    else if (actionType == "travel-block")
        this->actionType = ActionType::atTravelBlock;
    else if (actionType == "unit-set-dialog-value")
        this->actionType = ActionType::atUnitSetDialogValue;
    else if (actionType == "wall-remove")
        this->actionType = ActionType::atWallRemove;
    else if (actionType == "check-official-custom-map")
        this->actionType = ActionType::atCheckOfficialCustomMap;
    else if (actionType == "check-campaign-endgame")
        this->actionType = ActionType::atCheckCampaignEndgame;
    else if (actionType == "check-campaign-final")
        this->actionType = ActionType::atCheckCampaignFinal;
    else if (actionType == "change-map-particles")
        this->actionType = ActionType::atChangeMapParticles;
    else if (actionType == "change-mass-environment")
        this->actionType = ActionType::atChangeMassEnvironment;
    else if (actionType == "show-help-tooltip")
        this->actionType = ActionType::atShowHelpTooltip;
    else if (actionType == "reset-unit")
        this->actionType = ActionType::atResetUnit;
    else if (actionType == "remove-skills-hotkey")
        this->actionType = ActionType::atRemoveSkillsHotkey;
    else if (actionType == "add-environment-sfx")
        this->actionType = ActionType::atAddEnvironmentSfx;
    else if (actionType == "add-environment-sfx-region")
        this->actionType = ActionType::atAddEnvironmentSfxRegion;
    else if (actionType == "enable-skill-tree")
        this->actionType = ActionType::atEnableSkillTree;
    else if (actionType == "clear-skill-tree")
        this->actionType = ActionType::atClearSkillTree;
    else if (actionType == "clear-passive-tree")
        this->actionType = ActionType::atClearPassiveTree;
    else if (actionType == "set-food")
        this->actionType = ActionType::atSetFood;
    else if (actionType == "move-all-items-region")
        this->actionType = ActionType::atMoveAllItemsRegion;
    else if (actionType == "take-all-items-region")
        this->actionType = ActionType::atTakeAllItemsRegion;
    else if (actionType == "minimap-disable")
        this->actionType = ActionType::atMinimapDisable;
    else if (actionType == "environment-play-animation-region")
        this->actionType = ActionType::atEnvironmentPlayAnimationRegion;
    else if (actionType == "add-wall")
        this->actionType = ActionType::atAddWall;
    else if (actionType == "fog-toggle")
        this->actionType = ActionType::atFogToggle;
    else if (actionType == "add-intro-sound")
        this->actionType = ActionType::atAddIntroSound;
    else if (actionType == "play-intro-sound")
        this->actionType = ActionType::atPlayIntroSound;
    else if (actionType == "erase-world")
        this->actionType = ActionType::atEraseWorld;
    else if (actionType == "exit")
        this->actionType = ActionType::atExitTrigger;
    else if (actionType == "show-credits-label")
        this->actionType = ActionType::atShowCreditsLabel;
    else if (actionType == "toggle-control")
        this->actionType = ActionType::atToggleControl;
    else if (actionType == "toggle-extra-modes")
        this->actionType = ActionType::atToggleExtraModes;
    else if (actionType == "extra-modes-info")
        this->actionType = ActionType::atExtraModesInfo;
    else
        this->actionType = ActionType::atNone;

    this->enabled = false;
}

Action::~Action()
{
    this->text.clear();
    this->integers.clear();
    this->floats.clear();
    this->booleans.clear();
}

bool Action::execute(float timer)
{
    bool value = false;

    if (timer >= 0.f && this->enabled && ((this->singleThread && !this->isRunning) || (!this->singleThread)))
    {
        this->isRunning = true;
        try
        {
            if (this->unit == nullptr)
                this->updateUnit();

            if (!this->manager->checkDialogBox() && !this->manager->checkMessageBox())
                switch (this->actionType)
                {
                    case ActionType::atGameEventChange:
                    {
                        this->manager->currentGameEvent = CurrentGameEvent(this->integerValue);

                        if (this->booleans.size() > 0)
                            if (this->booleans.at(0))
                                achievements::checkAchievements(this->manager);

                        value = true;
                        break;
                    }

                    case ActionType::atCameraMoveUnit:
                    {
                        this->checkUnit(this->unitName, true);
                        if (this->unit != nullptr)
                        {
                            this->manager->lookedCamera = false;

                            float duration = 0.f;
                            if (this->floats.size() > 0)
                                duration = this->floats.at(0);

                            if (duration > 0.f)
                                this->manager->setCameraTimer(duration, this->unit->model->sprite->getPosition());
                            else
                            {
                                this->manager->viewPosition.x = this->unit->model->sprite->getPosition().x - (this->manager->resolution.x / 2);
                                this->manager->viewPosition.y = this->unit->model->sprite->getPosition().y - (this->manager->resolution.y / 2);
                                this->manager->setView();
                            }

                            value = true;
                        }

                        break;
                    }

                    case ActionType::atCameraLockHero:
                    {
                        this->manager->lookedCamera = this->activated;
                        value = true;
                        break;
                    }

                    case ActionType::atMenuShow:
                    {
                        value = true;

                        if (this->booleans.size() > 0)
                            if (this->booleans.at(0))
                            {
                                this->manager->unloadAllStages();
                                this->manager->currentGameEvent = CurrentGameEvent::cgeMenu;
                                this->manager->menu->selectMenuMap();
                                this->manager->menu->name = "main";
                                this->manager->menu->reset = true; 
                            }

                        this->manager->currentGameEvent = CurrentGameEvent::cgeMenu;
                        this->manager->menu->name = this->text.at(0);
                        this->manager->menu->reset = true;

                        break;
                    }

                    case ActionType::atTextDialog:
                    {
                        value = false;

                        if (this->unit != nullptr)
                        {
                            if (this->text.size() == 3)
                                if (this->text.at(2) == "USE-DIALOGBOX")
                                {
                                    this->manager->addDialogBox(this->unit->caption, this->manager->language->getDialog(this->text.at(0), this->text.at(1)), this->unit->portrait);
                                    value = true;
                                }

                            if (!value)
                            {
                                FloatingText *floatingText = new FloatingText(this->manager->language->getDialog(this->text.at(0), this->text.at(1)),
                                                                              this->unit->model->getPosition(PositionRegion::prCenterLeft),
                                                                              FloatingTextType::fttDialog,
                                                                              this->unit->owner,
                                                                              0.f,
                                                                              this->manager, false, false, true);

                                this->manager->addFloatingText(*floatingText);
                            }      
                        }

                        value = true;

                        break;
                    }

                    case ActionType::atSystemSleep:
                    {
                        this->timeElapsed += timer;
                        value = (this->timeElapsed >= this->floatValue);
                        break;
                    }

                    case ActionType::atUnitIntelligenceRangeMinChange:
                    {
                        value = true;

                        if (this->unit != nullptr)
                            this->unit->intelligence->minRange = this->floatValue;
                        break;
                    }

                    case ActionType::atSetGoldAllPlayers:
                    {
                        value = true;

                        for (auto& player : this->manager->players)
                        {
                            player->statistics.totalGoldSum += this->integerValue;
                            player->gold = this->integerValue;
                        }
                            
                        break;
                    }

                    case ActionType::atAddGoldAllPlayers:
                    {
                        value = true;

                        for (auto& player : this->manager->players)
                        {
                             player->statistics.totalGoldSum += this->integerValue;
                             player->gold += this->integerValue;
                        }
                           
                        break;
                    }

                    case ActionType::atTextMessageBox:
                    {
                        value = true;

                        MessageBoxType typeMessage = MessageBoxType::mbtInfo;
                        if (this->integers.size() > 0)
                            if (this->integers.at(0) == 1)
                                typeMessage = MessageBoxType::mbtWarning;

                        switch (this->text.size())
                        {
                            case (2):
                            {
                                this->manager->addMessageBox(typeMessage, this->text.at(0), this->text.at(1));
                                break;
                            }
                            case (3):
                            {
                                this->manager->addMessageBox(typeMessage, this->text.at(1), this->text.at(2), this->text.at(0));
                                break;
                            }
                            case (4):
                            {
                                this->manager->addMessageBox(typeMessage, this->manager->language->getField(this->text.at(0), this->text.at(1)),
                                                                          this->manager->language->getField(this->text.at(2), this->text.at(3)));
                                break;
                            }
                            case (5):
                            {
                                this->manager->addMessageBox(typeMessage, this->manager->language->getField(this->text.at(1), this->text.at(2)),
                                                                          this->manager->language->getField(this->text.at(3), this->text.at(4)), this->text.at(0));
                                break;
                            }
                            case (6):
                            {
                                this->manager->addMessageBox(typeMessage, this->manager->language->getField(this->text.at(1), this->text.at(2)),
                                                                          this->manager->language->getField(this->text.at(3), this->text.at(4)), this->text.at(0), this->text.at(5));
                                break;
                            }
                        }

                        break;
                    }
                    case ActionType::atTextDialogBox:
                    {
                        value = false;

                        int dialogId = 0;
                        
                        if (this->integers.size() > 0)
                            dialogId = this->integers.at(0);

                        switch (this->text.size())
                        {
                            case (2):
                            {
                                value = this->manager->addDialogBox(this->text.at(0), this->text.at(1));
                                break;
                            }
                            case (3):
                            {
                                value = this->manager->addDialogBox(this->text.at(1), this->text.at(2), this->text.at(0), "stand");
                                break;
                            }
                            case (4):
                            {
                                value = this->manager->addDialogBox(this->text.at(2), this->text.at(3), this->text.at(0), this->text.at(1));
                                break;
                            }
                            case (5):
                            {
                                value = this->manager->addDialogBox(this->manager->language->getField(this->text.at(1), this->text.at(2)),
                                                                    this->manager->language->getDialogBoxText(this->text.at(3), this->text.at(4)), this->text.at(0), "stand");  

                                this->manager->dialogBox->addOptions(this->manager->language->getDialogBoxOptions(this->text.at(3), this->text.at(4)));
                                break;
                            }
                            case (6):
                            {
                                value = this->manager->addDialogBox(this->manager->language->getField(this->text.at(2), this->text.at(3)),
                                                                    this->manager->language->getDialogBoxText(this->text.at(4), this->text.at(5)), this->text.at(0), this->text.at(1));

                                this->manager->dialogBox->addOptions(this->manager->language->getDialogBoxOptions(this->text.at(4), this->text.at(5)));
                                break;
                            }
                        }

                        if (value && this->manager->checkDialogBox())
                            this->manager->dialogBox->id = dialogId;

                        value = true;

                        break;
                    }

                    case ActionType::atSpawnItem:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);
                        
                        if (this->floats.size() >= 2)
                            position = sf::Vector2f(this->floats.at(0), this->floats.at(1));
                        else if (this->unit != nullptr)
                            position = this->unit->model->getPosition(PositionRegion::prCenter);

                        for (auto& stringIndex : this->text)
                        {
                            Item* item = new Item(stringIndex, position, this->manager);
                            if (this->integers.size() > 0)
                                item->stack = this->integers.at(0);
                            item->naturalSpawn = true;
                            this->manager->addItem(*item);
                        }

                        break;
                    }

                    case ActionType::atAddItem:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);

                        if (this->unit)
                            for (auto& stringIndex : this->text)
                            {
                                Item* item = new Item(stringIndex, position, this->manager);
                                item->pick(this->unit->inventory);
                                if (this->integers.size() > 0)
                                    item->stack = this->integers.at(0);
                                this->manager->addItem(*item);
                            }

                        break;
                    }

                    case ActionType::atTriggerReset:
                    {
                        value = true;
                        break;
                    }

                    case ActionType::atRemoveSkillAll:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->unit != nullptr)
                        {
                            this->unit->clearSessions();

                            for (auto& ability : this->unit->abilities)
                                this->manager->delAbility(*ability);

                            this->unit->clearMissiles();
                            this->unit->abilities.clear();

                            if (this->manager->hud->owner == this->unit)
                            {
                                this->manager->hud->loaded = false;
                                this->manager->hud->firstTime = false;
                            }
                        }
                            
                        break;
                    }

                    case ActionType::atRemovePassiveAll:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->unit != nullptr)
                        {
                            for (auto& passive : this->unit->passives)
                                this->manager->delPassive(*passive);

                            this->unit->passives.clear();

                            if (this->manager->hud->owner == this->unit)
                            {
                                this->manager->hud->loaded = false;
                                this->manager->hud->firstTime = false;
                            }
                        }

                        break;
                    }
                  
                    case ActionType::atClearStorage:
                    {
                        value = true;
                        this->manager->hud->owner->player->storage->unload();
                        break;
                    }

                    case ActionType::atAddSkill:
                    {
                        value = true;

                        if (this->booleans.size() > 0 && this->text.size() > 0)
                        {
                            if (this->booleans.at(0))
                            {
                                Ability* ability = SkillPack::load(this->text.at(0));
                                if (ability)
                                {
                                    ability->manager = this->manager;
                                    ability->loadLanguage();
                                    ability->updateSubAbilities = true;
                                    this->manager->addAbility(*ability);
                                    this->manager->hud->owner->player->storage->addItem(nullptr, ability, nullptr);
                                }     
                            }           
                        }
                        else
                        {
                            if (this->text.size() > 0)
                                this->checkUnit(this->text.at(0));

                            if (this->unit != nullptr)
                            {
                                int hotkey = 0;
                                if (this->integers.size() > 0)
                                    hotkey = this->integers.at(0);

                                if (this->unit->abilities.size() > 0 && hotkey == 0)
                                    hotkey = this->unit->getBiggestHotkeyAbility() + 1;

                                for (auto& stringIndex : this->text)
                                    if (stringIndex != this->text.at(0))
                                    {
                                        this->unit->loadAbility(stringIndex, hotkey);
                                        hotkey++;
                                    }

                                if (this->manager->hud->owner == this->unit)
                                {
                                    this->manager->hud->loaded = false;
                                    this->manager->hud->firstTime = false;
                                }
                            }
                        }

                        break;
                    }

                    case ActionType::atAddPassive:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->unit != nullptr)
                        {
                            
                            for (auto& stringIndex : this->text)
                                if (stringIndex != this->text.at(0))
                                    this->unit->loadPassive(stringIndex);

                            if (this->manager->hud->owner == this->unit)
                            {
                                this->manager->hud->loaded = false;
                                this->manager->hud->firstTime = false;
                            }
                        }

                        break;
                    }

                    case ActionType::atDisableSkill:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->unit != nullptr)
                        {
                            for (auto& stringIndex : this->text)
                                if (stringIndex != this->text.at(0))
                                    for (auto& abilityIndex : this->unit->abilities)
                                        if (abilityIndex->filename == stringIndex)
                                            abilityIndex->available = false;
                                            

                            if (this->manager->hud->owner == this->unit)
                            {
                                this->manager->hud->loaded = false;
                                this->manager->hud->firstTime = false;
                            }
                        }

                        break;
                    }

                    case ActionType::atSetGameContext:
                    {
                        value = true;
                        if (this->text.size() > 0)
                            this->manager->gameContext = this->text.at(0);
                        break;
                    }

                    case ActionType::atUnitEditStatus:
                    {
                        value = true;
                        if (this->text.size() > 1 && this->floats.size() == this->text.size() - 1)
                        {

                            this->checkUnit(this->text.at(0));

                            bool useAttribute = false;
                            bool addMode = true;
                            
                            if (this->booleans.size() > 0)
                                useAttribute = this->booleans.at(0);
                            if (this->booleans.size() > 1)
                                addMode = this->booleans.at(1);

                            int index = 0;
                            for (auto& stringIndex : this->text)
                            {
                                if (index > 0)
                                    if (useAttribute)
                                        Stats::addOrSetAttribute(Stats::AttributeType::atAttribute, this->unit->stats, this->floats.at(index - 1), stringIndex, addMode);
                                    else
                                        Stats::addOrSetAttribute(Stats::stringToAttribute(stringIndex), this->unit->stats, this->floats.at(index - 1), "", addMode);
                                index++;
                            }
                                
                        }
                        break;
                    }

                    case ActionType::atSpawnUnit:
                    {
                        value = true;
                        if (this->text.size() > 1 && this->integers.size() > 1)
                        {
                            int alliance = 1;
                            if (this->text.at(1) == "enemy")
                                alliance = 2;

                            Unit* unitIndex = new Unit(this->text.at(0),
                                                  sf::Vector2f(this->integers.at(0), this->integers.at(1)),
                                                  alliance,
                                                  this->manager);

                            if (this->integers.size() > 2)
                                unitIndex->group = this->integers.at(2);
                            if (this->booleans.size() > 0)
                                unitIndex->summonedPortal = this->booleans.at(0);
                            if (this->text.size() > 2)
                                unitIndex->setName(this->text.at(2));      
                            if (this->text.size() > 3)
                                unitIndex->itemDrops.emplace_back(this->text.at(3));

                            unitIndex->intelligence->moveAttack = true;
                            this->manager->addUnit(*unitIndex);
                        }
                        break;
                    }

                    case ActionType::atSpawnUnitRegion:
                    {
                        value = true;
                        if (this->text.size() > 1 && this->integers.size() > 0)
                        {
                            int alliance = 1;
                            if (this->text.at(1) == "enemy")
                                alliance = 2;

                            sf::Vector2f positionSpawn(0.f, 0.f);
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    positionSpawn = sf::Vector2f(region->regionFloat.left, region->regionFloat.top);
                                    break;
                                }

                            Unit* unitIndex = new Unit(this->text.at(0),
                                                       positionSpawn,
                                                       alliance,
                                                       this->manager);

                            if (this->integers.size() > 1)
                                unitIndex->group = this->integers.at(1);
                            if (this->booleans.size() > 0)
                                unitIndex->summonedPortal = this->booleans.at(0);
                            if (this->text.size() > 2)
                                unitIndex->setName(this->text.at(2));
                            if (this->text.size() > 3)
                                unitIndex->itemDrops.emplace_back(this->text.at(3));

                            unitIndex->intelligence->moveAttack = true;
                            this->manager->addUnit(*unitIndex);
                        }
                        break;
                    }

                    case ActionType::atUnitEditExp:
                    {
                        value = true;
                        if (this->text.size() > 0 && this->integers.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            bool add = true;
                            if (this->booleans.size() > 0)
                                add = this->booleans.at(0);
                            if (add)
                                this->unit->stats->experience += this->integers.at(0);
                            else
                                this->unit->stats->experience = this->integers.at(0);
                            Stats::gainExperience(this->unit->stats, 0, this->unit->manager->globalSettings.levelCap);
                        }
                        break;
                    }

                    case ActionType::atUnitPause:
                    {
                        value = true;
                        if (this->text.size() > 0 && this->floats.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            this->unit->pause = this->floats.at(0);
                        }
                        break;
                    }

                    case ActionType::atUniUnpause:
                    {
                        value = true;
                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            this->unit->pause = 0.f;
                        }
                        break;
                    }

                    case ActionType::atAddSpecialEffect:
                    {
                        value = true;
                        if (this->text.size() > 0 && this->floats.size() > 1)
                        {
                            this->checkUnit(triggerlib::getString(this->text, 3), true);

                            std::string textureName = triggerlib::getString(this->text, 0);

                            bool shapeRectangle = (textureName == "shape-rectangle");;
                            bool shapeCircle = (textureName == "shape-circle");
                            bool shape = (shapeRectangle || shapeCircle);

                            SpecialEffect* specialEffect = sfxlib::add(this->manager,
                                                                       textureName,
                                                                       triggerlib::getString(this->text, 1),
                                                                       sf::Vector2f(triggerlib::getFloat(this->floats, 0), triggerlib::getFloat(this->floats, 1)),
                                                                       triggerlib::getString(this->text, 2),
                                                                       triggerlib::getFloat(this->floats, 2),
                                                                       triggerlib::getFloat(this->floats, 3, 1.f),
                                                                       triggerlib::getFloat(this->floats, 4),
                                                                       triggerlib::getBool(this->booleans, 0, false),
                                                                       triggerlib::getBool(this->booleans, 1, false),
                                                                       this->unit,
                                                                       triggerlib::getBool(this->booleans, 2),
                                                                       !shape);

                            if (shape)
                            {
                                sf::Shape* shape = nullptr;
                                if (shapeRectangle)
                                    shape = new sf::RectangleShape(sf::Vector2f(triggerlib::getFloat(this->floats, 5), triggerlib::getFloat(this->floats, 6)));
                                else if (shapeCircle)
                                    shape = new sf::CircleShape(triggerlib::getFloat(this->floats, 5));

                                specialEffect->shape = shape;
                                specialEffect->shape->setFillColor(sf::Color(triggerlib::getInt(this->integers, 0, 255), 
                                                                             triggerlib::getInt(this->integers, 1, 255), 
                                                                             triggerlib::getInt(this->integers, 2, 255), 
                                                                             triggerlib::getInt(this->integers, 3, 255)));
                            }
                            else
                            {
                                specialEffect->model->colorChangeTrigger(sf::Color(triggerlib::getInt(this->integers, 0, 255), 
                                                                                 triggerlib::getInt(this->integers, 1, 255), 
                                                                                 triggerlib::getInt(this->integers, 2, 255), 
                                                                                 triggerlib::getInt(this->integers, 3, 255)));
                            }

                            specialEffect->hudCanvas = triggerlib::getBool(this->booleans, 3);
 
                        }
                        break;
                    }

                    case ActionType::atUnitTeleport:
                    {
                        value = true;
                        if (this->text.size() > 0 && this->floats.size() > 1)
                        {
                            this->checkUnit(this->text.at(0));
                            this->unit->model->sprite->setPosition(sf::Vector2f(triggerlib::getFloat(this->floats, 0, 0.f), triggerlib::getFloat(this->floats, 1, 0.f)));
                        }
                        break;
                    }

                    case ActionType::atUnitKill:
                    {
                        value = true;
                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit != nullptr)
                                this->unit->stats->health = 0.f;
                        }
                        break;
                    }

                    case ActionType::atUnitRemove:
                    {
                        value = true;
                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit != nullptr)
                                this->unit->removable = true;
                        }
                        break;
                    }

                    case ActionType::atUnitChangeName:
                    {
                        value = true;
                        if (this->text.size() > 1)
                        {
                            this->checkUnit(this->text.at(0), false, false);
                            this->unit->setName(this->text.at(1));
                        }
                        break;
                    }

                    case ActionType::atItemRemove:
                    {
                        value = true;
                        Item* item = finder::itemFinder(this->manager, triggerlib::getString(this->text, 0));
                        if (item != nullptr)
                        {
                            item->stack = 1;
                            item->consumible = false;
                            item->picked = true;
                            item->drop();
                            item->deathrattle = true;
                            this->manager->delItem(*item);
                        }    
                        item = nullptr;
                        break;
                    }

                    case ActionType::atUnitCastSkill:
                    {
                        value = true;
                        if (this->text.size() > 2)
                        {
                            this->checkUnit(this->text.at(0));
                            Unit* target = finder::unitFinder(this->manager, this->text.at(1));
                           
                            if (this->unit != nullptr && target != nullptr)
                                for (auto& abilityIndex : this->unit->abilities)
                                    if (abilityIndex->getName() == this->text.at(2))
                                    {
                                        abilityIndex->cast(this->unit->stats->energy, 
                                                           this->unit->model->getPosition(PositionRegion::prCenter),
                                                           target->model->getPosition(PositionRegion::prCenter));
                                        break;
                                    }
                            
                            std::string animation = triggerlib::getString(this->text, 3);
                            
                            if (animation != "")
                            {
                                this->unit->movement->setAngle(this->unit->movement->calculateAngle(this->unit->model->getPosition(PositionRegion::prCenter),
                                                                                                    target->model->getPosition(PositionRegion::prCenter)));
                                this->unit->model->playAnimation(animation, this->unit->movement->getAngle(), 0.01f, true);
                            }    

                            target = nullptr;
                        }
                        break;
                    }

                    case ActionType::atSpawnMerchant:
                    {
                        value = true;
                        if (this->text.size() > 0 && this->integers.size() > 1)
                        {
                            Merchant* merchant = new Merchant(this->text.at(0), sf::Vector2f(this->integers.at(0), this->integers.at(1)), manager);
                            this->manager->addMerchant(*merchant);
                        }
                        break;
                    }

                    case ActionType::atMerchantRemove:
                    {
                        value = true;
                        Merchant* merchant = nullptr;
                        for (auto& merchantIndex: this->manager->merchants)
                            if (merchantIndex->getName() == triggerlib::getString(this->text, 0))
                            {
                                merchant = merchantIndex;
                                break;
                            }
                        this->manager->delMerchant(*merchant);
                        merchant = nullptr;
                        break;
                    }

                    case ActionType::atMerchantRemoveAll:
                    {
                        value = true;

                        std::vector<Merchant*> merchantList = {};

                        for (auto& merchantIndex : this->manager->merchants)
                            merchantList.push_back(merchantIndex);

                        for (auto& merchantIndex : merchantList)
                            this->manager->delMerchant(*merchantIndex);

                        merchantList.clear();
                        break;
                    }

                    case ActionType::atMerchantUpdate:
                    {
                        value = true;
                        for (auto& merchantIndex : this->manager->merchants)
                            if (merchantIndex->getName() == triggerlib::getString(this->text, 0))
                            {
                                merchantIndex->loadItemList(MathLib::getRandomNumber(merchantIndex->minimum, merchantIndex->maximum), merchantIndex->list);
                                break;
                            }
                        break;
                    }

                    case ActionType::atUnitMassEnemyKill:
                    {
                        value = true;

                        for (auto& unit : this->manager->units)
                            if (unit->player->type == playerType::ptCpu)
                                unit->stats->health = 0.f;

                        break;
                    }

                    case ActionType::atUnitMassKillType:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            for (auto& unit : this->manager->units)
                                if (unit->filename == this->text.at(0) + ".json")
                                    unit->stats->health = 0.f;

                        break;
                    }

                    case ActionType::atDeleteSave:
                    {
                        value = true;

                        this->manager->deleteSave();
                        break;
                    }

                    case ActionType::atGameSelectSubclass:
                    {
                        this->timeElapsed += timer;
                        value = (this->timeElapsed >= 0.15f);

                        if (value)
                            this->manager->hud->openSelectSubclass();
                        break;
                    }

                    case ActionType::atUnitHide:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                this->unit->hiddenTimer = this->floatValue;
                        }

                        break;
                    }

                    case ActionType::atUnitUnhide:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                this->unit->hiddenTimer = 0.1f;
                        }

                        break;
                    }

                    case ActionType::atAddSfx:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            sf::Vector2f positionTarget(0.f, 0.f);

                            if (this->floats.size() > 1)
                                positionTarget = sf::Vector2f(triggerlib::getFloat(this->floats, 0), triggerlib::getFloat(this->floats, 1));
                            else if (this->integers.size() > 0)
                                for (auto& region : this->manager->portals)
                                    if (region->index == this->integers.at(0))
                                    {
                                        positionTarget = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, 
                                                                      region->regionFloat.top + region->regionFloat.height / 2.f);
                                        break;
                                    }

                            sfxlib::add(this->manager,
                                        this->text.at(0),
                                        "",
                                        sf::Vector2f(positionTarget),
                                        "",
                                        0.f,
                                        1.f,
                                        0.f,
                                        false,
                                        false,
                                        nullptr,
                                        true,
                                        true,
                                        triggerlib::getBool(this->booleans, 0, false));
                        }      

                        break;
                    }

                    case ActionType::atPlayAnimation:
                    {
                        value = true;

                        if (this->text.size() > 1)
                        {
                            this->checkUnit(this->text.at(0));
                            this->unit->model->playAnimation(this->text.at(1), 0.f, 0.01f, false);
                            if (triggerlib::getBool(this->booleans, 0, false) == true)
                                this->unit->model->animationName = this->text.at(1);
                        }

                        break;
                    }

                    case ActionType::atCallEvent:
                    {
                        value = true;

                        this->manager->triggerCallEvent = true;
                        break;
                    }

                    case ActionType::atPropPlayAnimation:
                    {
                        value = true;

                        if (this->text.size() > 1)
                            for (auto& prop : this->manager->props)
                                if (prop->variable == this->text.at(0))
                                    prop->model->animationName = this->text.at(1);
                        
                        break;
                    }

                    case ActionType::atEnvironmentPlayAnimation:
                    {
                        value = true;

                        if (this->text.size() > 1)
                            for (auto& environment : this->manager->environments)
                                if (environment->variable == this->text.at(0))
                                    environment->model->animationName = this->text.at(1);

                        break;
                    }

                    case ActionType::atCameraMoveProp:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            for (auto& prop : this->manager->props)
                                if (prop->variable == this->text.at(0))
                                {
                                    this->manager->lookedCamera = false;

                                    float duration = 0.f;
                                    if (this->floats.size() > 0)
                                        duration = this->floats.at(0);

                                    if (duration > 0.f)
                                        this->manager->setCameraTimer(duration, prop->model->sprite->getPosition());
                                    else
                                    {
                                        this->manager->viewPosition.x = prop->model->sprite->getPosition().x - (this->manager->resolution.x / 2);
                                        this->manager->viewPosition.y = prop->model->sprite->getPosition().y - (this->manager->resolution.y / 2);
                                        this->manager->setView();
                                    }

                                    break;
                                }

                        break;
                    }

                    case ActionType::atCameraMoveRegion:
                    {
                        value = true;

                        if (this->integers.size() > 0)
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    this->manager->lookedCamera = false;
                                    
                                    float duration = 0.f;
                                    if (this->floats.size() > 0)
                                        duration = this->floats.at(0);

                                    if (duration > 0.f)
                                        this->manager->setCameraTimer(duration, sf::Vector2f(region->regionFloat.left, region->regionFloat.top));
                                    else
                                    {
                                        this->manager->viewPosition.x = region->regionFloat.left - (this->manager->resolution.x / 2);
                                        this->manager->viewPosition.y = region->regionFloat.top - (this->manager->resolution.y / 2);
                                        this->manager->setView();
                                    }

                                    break;
                                }

                        break;
                    }

                    case ActionType::atCameraShake:
                    {
                        value = true;

                        if (this->floats.size() > 0)
                            this->manager->cameraShakeTime = this->floats.at(0);

                        break;
                    }

                    case ActionType::atPlaySound:
                    {
                        value = true;
                        
                        if (this->text.size() > 0)
                            this->manager->playSound(this->text.at(0));

                        break;
                    }

                    case ActionType::atPortalEnable:
                    {
                        value = true;

                        if (this->integers.size() > 0 && this->booleans.size() > 0)
                            for (auto& portal : this->manager->portals)
                                if (portal->index == this->integers.at(0))
                                {
                                    portal->active = this->booleans.at(0);
                                    break;
                                }

                        break;
                    }

                    case ActionType::atSetGlobalVariable:
                    {
                        value = false;

                        if (this->text.size() > 0 && this->booleans.size() > 0)
                            for (auto& globalVariable : this->manager->globalVariables)
                                if (globalVariable.name == this->text.at(0))
                                {
                                    value = true;
                                    globalVariable.value = this->booleans.at(0);
                                    break;
                                }

                        if (!value)
                        {
                            value = true;
                            GlobalVariable globalVariable = { this->text.at(0), this->booleans.at(0) };
                            this->manager->globalVariables.emplace_back(globalVariable);
                        }       

                        break;
                    }

                    case ActionType::atPropKill:
                    {
                        value = true;

                        std::list<Prop*> props = {};

                        if (this->text.size() > 0)
                            for (auto& prop : this->manager->props)
                                if (prop->variable == this->text.at(0))
                                    props.emplace_back(prop);

                        for (auto& prop : props)
                            this->manager->delProp(*prop);

                        props.clear();                                    

                        break;
                    }

                    case ActionType::atBlockMapTeleport:
                    {
                        value = true;

                        if (this->booleans.size() > 0)
                            this->manager->blockMapTeleport = this->booleans.at(0);

                        break;
                    }

                    case ActionType::atUnitCastSkillRegion:
                    {
                        value = true;
                        if (this->text.size() > 1 && this->integers.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));

                            sf::Vector2f positionTarget = this->unit->model->getPosition(PositionRegion::prCenter);
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    positionTarget = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                            if (this->unit != nullptr)
                                for (auto& abilityIndex : this->unit->abilities)
                                    if (abilityIndex->getName() == this->text.at(1))
                                    {
                                        abilityIndex->cast(this->unit->stats->energy, this->unit->model->getPosition(PositionRegion::prCenter), positionTarget);
                                        break;
                                    }

                            std::string animation = triggerlib::getString(this->text, 2);

                            if (animation != "")
                            {
                                this->unit->movement->setAngle(this->unit->movement->calculateAngle(this->unit->model->getPosition(PositionRegion::prCenter), positionTarget));
                                this->unit->model->playAnimation(animation, this->unit->movement->getAngle(), 0.01f, true);
                            }
                        }
                        break;
                    }

                    case ActionType::atUnitMoveUnit:
                    {
                        value = true;
                        if (this->text.size() > 1)
                        {
                            this->checkUnit(this->text.at(0));

                            sf::Vector2f positionTarget = this->unit->model->getPosition(PositionRegion::prCenter);

                            for (auto& unitIndex : this->manager->units)
                                if (this->text.at(1) == unitIndex->getName())
                                {
                                    positionTarget = unitIndex->model->getPosition(PositionRegion::prCenter);
                                    break;
                                }                                

                            this->unit->movePoint(positionTarget);

                        }
                        break;
                    }

                    case ActionType::atUnitMoveRegion:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->integers.size() > 0 && this->unit)
                        {
                            sf::Vector2f positionTarget = this->unit->model->getPosition(PositionRegion::prCenter);
                            
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    positionTarget = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                            this->unit->movePoint(positionTarget);

                        }
                        break;
                    }

                    case ActionType::atSpawnItemRegion:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);

                        if (this->integers.size() > 1)
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(1))
                                {
                                    position = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                        for (auto& stringIndex : this->text)
                        {
                            Item* item = new Item(stringIndex, position, this->manager);
                            if (this->integers.size() > 0)
                                item->stack = this->integers.at(0);
                            item->naturalSpawn = true;
                            this->manager->addItem(*item);
                        }

                        break;
                    }

                    case ActionType::atUnitTeleportRegion:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);

                        if (this->integers.size() > 0)
                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    position = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            this->unit->model->sprite->setPosition(position);
                            this->unit->movement->setMoving(false);
                        }

                        break;
                    }

                    case ActionType::atRegionTerrainAnimation:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);

                        if (this->integers.size() > 0 && this->text.size() > 0)
                        {
                            sf::FloatRect regionArea(0.f, 0.f, 0.f, 0.f);
                            for (auto& regionIndex : this->manager->portals)
                                if (regionIndex->index == this->integers.at(0))
                                {
                                    regionArea = regionIndex->regionFloat;
                                    break;
                                }

                            for (auto& terrainIndex : this->manager->terrain)
                                if (terrainIndex->model->sprite->getGlobalBounds().intersects(regionArea))
                                    terrainIndex->currentAnimation = this->text.at(0);
                        }

                        break;
                    }

                    case ActionType::atRegionTerrainRemove:
                    {
                        value = true;

                        sf::Vector2f position(-1.f, -1.f);

                        if (this->integers.size() > 0)
                        {
                            sf::FloatRect regionArea(0.f, 0.f, 0.f, 0.f);
                            for (auto& regionIndex : this->manager->portals)
                                if (regionIndex->index == this->integers.at(0))
                                {
                                    regionArea = regionIndex->regionFloat;
                                    break;
                                }

                            std::list<Terrain*> listTerrain;
                            listTerrain.clear();

                            for (auto& terrain : this->manager->terrain)
                                if (regionArea.intersects(terrain->model->sprite->getGlobalBounds()))
                                    listTerrain.emplace_back(terrain);

                            for (auto& object : listTerrain)
                                this->manager->delTerrain(*object);

                            listTerrain.clear();
                        }

                        break;
                    }

                    case ActionType::atApplyMapFog:
                    {
                        value = true;

                        if (this->integers.size() > 0)
                            this->manager->generateFog(this->integers.at(0));

                        break;
                    }

                    case ActionType::atBreakMapFog:
                    {
                        value = true;

                        this->manager->removeFog();

                        break;
                    }

                    case ActionType::atMusicChange:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->manager->worldMap->playMusic(this->text.at(0), *this->manager);

                        break;
                    }

                    case ActionType::atSpawnEnvironment:
                    {
                        value = true;
                        if (this->text.size() > 1 && this->integers.size() > 1)
                        {
                            Environment* environment = new Environment(this->text.at(0), sf::Vector2f(this->integers.at(0), this->integers.at(1)), this->manager);
                            environment->variable = this->text.at(1);
                            this->manager->addEnvironment(*environment);
                        }
                        break;
                    }

                    case ActionType::atMusicPause:
                    {
                        value = true;

                        this->manager->music->pause();

                        break;
                    }

                    case ActionType::atTravelBlock:
                    {
                        value = true;

                        if (this->booleans.size() > 0)
                            this->manager->travelBlock = this->booleans.at(0);
                        else
                            this->manager->travelBlock = true;

                        break;
                    }

                    case ActionType::atUnitSetDialogValue:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->checkUnit(this->text.at(0));

                        if (this->integers.size() > 0 && this->unit)
                            if (this->unit->dialog)
                                this->unit->dialog->value = this->integers.at(0);

                        break;
                    }

                    case ActionType::atWallRemove:
                    {
                        value = true;

                        if (this->integers.size() > 0)
                        {
                            sf::Vector2f positionTarget(0.f, 0.f);

                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    positionTarget = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                            std::vector<Portal*> portalList;
                            portalList.clear();
                            for (auto& wallIndex : this->manager->portals)
                                if (wallIndex->type == PortalType::ptWall && wallIndex->regionFloat.contains(positionTarget))
                                    portalList.emplace_back(wallIndex);
                                
                            for (auto& portalIndex : portalList)
                                this->manager->delPortal(*portalIndex);
                            portalList.clear();
                        }

                        break;
                    }

                    case ActionType::atCheckOfficialCustomMap:
                    {
                        value = true;

                        achievements::checkAchievements(this->manager, achievements::achievementType::atCustomMaps);

                        break;
                    }

                    case ActionType::atCheckCampaignEndgame:
                    {
                        value = true;

                        achievements::checkAchievements(this->manager, achievements::achievementType::atEndgame);

                        break;
                    }

                    case ActionType::atCheckCampaignFinal:
                    {
                        value = true;

                        achievements::checkAchievements(this->manager, achievements::achievementType::atFinal);

                        break;
                    }

                    case ActionType::atChangeMapParticles:
                    {
                        value = true;

                        if (this->text.size() > 0)
                            this->manager->worldMap->loadParticles(this->text.at(0), *this->manager);

                        break;
                    }

                    case ActionType::atChangeMassEnvironment:
                    {
                        value = true;

                        if (this->text.size() > 1)
                        {
                            std::vector<Environment*> environmentListOld;
                            environmentListOld.clear();

                            for (auto& environmentIndex : this->manager->environments)
                                if (environmentIndex->model->filename == this->text.at(0))
                                {
                                    Environment* environment = new Environment(this->text.at(1), environmentIndex->model->getPosition(PositionRegion::prDefault), this->manager);
                                    environment->variable = environmentIndex->variable;
                                    this->manager->addEnvironment(*environment, false, 0);
                                    
                                    environment = nullptr;

                                    environmentListOld.emplace_back(environmentIndex);
                                }

                            for (auto& environmentIndex : environmentListOld)
                                this->manager->delEnvironment(*environmentIndex);

                            environmentListOld.clear();

                            for (auto& environmentIndex : this->manager->environmentsFront)
                                if (environmentIndex->model->filename == this->text.at(0))
                                {
                                    Environment* environment = new Environment(this->text.at(1), environmentIndex->model->getPosition(PositionRegion::prDefault), this->manager);
                                    environment->variable = environmentIndex->variable;
                                    this->manager->addEnvironment(*environment, true, 0);
                                    
                                    environment = nullptr;

                                    environmentListOld.emplace_back(environmentIndex);
                                }

                            for (auto& environmentIndex : environmentListOld)
                                this->manager->delEnvironment(*environmentIndex);

                            environmentListOld.clear();
                        }

                        break;
                    } 

                    case ActionType::atShowHelpTooltip:
                    {
                        value = true;
                        this->manager->hud->showHelpTooltip();

                        break;
                    }

                    case ActionType::atResetUnit:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                this->unit->reset();
                        }

                        break;
                    }

                    case ActionType::atRemoveSkillsHotkey:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                            {
                                for (auto& index : this->integers)
                                {
                                    Ability* ability = this->unit->getAbilityByHotkey(index);

                                    if (!ability && index == 7)
                                        ability = this->unit->movementAbility;

                                    if (ability)
                                    {
                                        if (ability == this->unit->movementAbility)
                                            this->unit->movementAbility = nullptr;

                                        this->unit->removeAbilityFromList(ability);
                                        this->manager->delAbility(*ability);    
                                    }
                                    
                                }   

                                if (this->unit == this->manager->hud->owner)
                                {
                                    this->manager->hud->unloadSkills();
                                    this->manager->hud->loadSkills(sf::Vector2f(0.f, 0.f));
                                }
                            }
                        }

                        break;
                    }

                    case ActionType::atAddEnvironmentSfx:
                    {
                        value = true;
                        
                        if (this->text.at(0) != "" && this->floats.size() > 1)
                        {
                            Environment* environment = new Environment(this->text.at(0), sf::Vector2f(this->floats.at(0), this->floats.at(1)), this->manager);
                            environment->variable = this->text.size() > 1 ? this->text.at(1) : "";
                            this->manager->addEnvironment(*environment, false, 0);

                            if (this->integers.size() > 4 && this->floats.size() > 4)
                            {
                                environment->model->generateParticles(PositionRegion::prCenter,
                                                                      false,
                                                                      sf::Color(this->integers.at(0), this->integers.at(1), this->integers.at(2), this->integers.at(3)), /* color */
                                                                      this->integers.at(4), /* count */
                                                                      this->floats.at(2), /* duration */
                                                                      this->floats.at(3), /* size */
                                                                      2, 
                                                                      0.02f, 
                                                                      18.f, 
                                                                      this->floats.at(4)) /* speed */;
                            }
                        }

                        break;
                    }

                    case ActionType::atAddEnvironmentSfxRegion:
                    {
                        value = true;

                        if (this->text.at(0) != "" && this->floats.size() > 1 && this->integers.size() > 0)
                        {
                            sf::Vector2f position(-1.f, -1.f);

                            for (auto& region : this->manager->portals)
                                if (region->index == this->integers.at(0))
                                {
                                    position = sf::Vector2f(region->regionFloat.left + region->regionFloat.width / 2.f, region->regionFloat.top);
                                    break;
                                }

                            Environment* environment = new Environment(this->text.at(0), position, this->manager);
                            environment->variable = this->text.size() > 1 ? this->text.at(1) : "";
                            this->manager->addEnvironment(*environment, false, 0);

                            if (this->integers.size() > 5 && this->floats.size() > 2)
                            {
                                environment->model->generateParticles(PositionRegion::prCenter,
                                    false,
                                    sf::Color(this->integers.at(1), this->integers.at(2), this->integers.at(3), this->integers.at(4)), /* color */
                                    this->integers.at(5), /* count */
                                    this->floats.at(0), /* duration */
                                    this->floats.at(1), /* size */
                                    2,
                                    0.02f,
                                    18.f,
                                    this->floats.at(2)) /* speed */;
                            }
                        }

                        break;
                    }

                    case ActionType::atEnableSkillTree:
                    {
                        value = true;
                        this->manager->hud->showSkillTree = this->booleans.size() > 0 ? this->booleans.at(0) : !this->manager->hud->showSkillTree;

                        break;
                    }

                    case ActionType::atClearSkillTree:
                    {
                        value = true;
                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                this->unit->skillTreeChoosen.clear();
                        }

                        break;
                    }

                    case ActionType::atClearPassiveTree:
                    {
                        value = true;
                        if (this->text.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                this->unit->passiveTreeChoosen.clear();
                        }                        

                        break;
                    }

                    case ActionType::atSetFood:
                    {
                        value = true;

                        if (this->text.size() > 0 && this->integers.size() > 0)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                                Stats::addOrSetAttribute(Stats::AttributeType::atFood, this->unit->stats, this->integers.at(0), "", false);
                        }

                        break;
                    }

                    case ActionType::atMoveAllItemsRegion:
                    {
                        value = true;

                        if (this->text.size() > 0 && this->floats.size() > 1)
                        {
                            this->checkUnit(this->text.at(0));
                            if (this->unit)
                            {
                                std::vector<Item*> itemList = {};

                                for (auto& item : this->unit->inventory->items)
                                    itemList.emplace_back(item);

                                for (auto & item : itemList)
                                {
                                    item->drop();
                                    item->move(sf::Vector2f(this->floats.at(0), this->floats.at(1)));
                                    item->oldOwner = nullptr;
                                }

                                itemList.clear();

                                for (auto& item : this->unit->player->storage->listItems)
                                    itemList.emplace_back(item);

                                for (auto& item : itemList)
                                {
                                    this->unit->player->storage->removeItem(item, nullptr, nullptr, this->unit);
                                    item->drop();
                                    item->move(sf::Vector2f(this->floats.at(0), this->floats.at(1)));
                                    item->oldOwner = nullptr;
                                }

                                itemList.clear();
                            }
                            
                        }

                        break;
                    }

                    case ActionType::atTakeAllItemsRegion:
                    {
                        value = true;
                        
                        if (this->text.size() > 0 && this->floats.size() > 1)
                        {
                            this->checkUnit(this->text.at(0));

                            if (this->unit)
                                for (auto &item : this->manager->items)
                                    if (!item->picked && item->model->sprite->getGlobalBounds().contains(sf::Vector2f(this->floats.at(0), this->floats.at(1))))
                                        item->pick(this->unit->inventory);
                        }

                        break;
                    }

                    case ActionType::atMinimapDisable:
                    {
                        value = true;

                        this->manager->worldMap->minimapEnabled = false;

                        break;
                    }

                    case ActionType::atEnvironmentPlayAnimationRegion:
                    {
                        value = true;

                        if (this->integers.size() > 0 && this->text.size() > 0)
                        {
                            Portal* portal = nullptr;
                            for (auto& portalIndex : this->manager->portals)
                                if (this->integers.at(0) == portalIndex->index)
                                {
                                    portal = portalIndex;
                                    break;
                                }

                            if (portal)
                                for (auto& environment : this->manager->environments)
                                    if (environment->model->sprite->getGlobalBounds().intersects(portal->regionFloat))
                                        environment->model->animationName = this->text.at(0);
                        }
                            

                        break;
                    }

                    case ActionType::atAddWall:
                    {
                        value = true;

                        Portal* portal = nullptr;
                        for (auto& portalIndex : this->manager->portals)
                            if (this->integers.at(0) == portalIndex->index)
                            {
                                portal = portalIndex;
                                break;
                            }

                        if (portal)
                        {
                            Portal *portalIndex = new Portal(sf::IntRect(portal->regionFloat.left, portal->regionFloat.top, portal->regionFloat.width, portal->regionFloat.height));
                            portalIndex->type = PortalType::ptWall;
                            portalIndex->walkable = false;
                            portalIndex->index = 100 + portal->index;
                            this->manager->addPortal(*portalIndex);
                        }

                        break;
                    }

                    case ActionType::atFogToggle:
                    {
                        value = true;

                        this->manager->globalSettings.fog = this->booleans.size() > 0 ? this->booleans.at(0) : this->manager->globalSettings.fog;

                        break;
                    }

                    case ActionType::atAddIntroSound:
                    {
                        value = true;

                        if (this->text.size() > 0)
                        {
                            this->manager->worldMap->introSound.clear();
                            this->manager->worldMap->introSound = this->text;
                        }

                        break;
                    }

                    case ActionType::atPlayIntroSound:
                    {
                        value = true;

                        if (this->manager->worldMap->currentGuardian >= 0 && this->manager->worldMap->introSound.size() > 0 && this->manager->worldMap->introSound.size() > this->manager->worldMap->currentGuardian)
                            this->manager->playSound(this->manager->worldMap->introSound.at(this->manager->worldMap->currentGuardian));

                        break;
                    }

                    case ActionType::atEraseWorld:
                    {
                        value = true;

                        Portal* portal = nullptr;
                        for (auto& portalIndex : this->manager->portals)
                            if (this->integers.at(0) == portalIndex->index)
                            {
                                portal = portalIndex;
                                break;
                            }

                        if (!portal)
                            break;                        

                        std::list<Unit*> listUnit;
                        listUnit.clear();

                        for (auto& unitIndex : this->manager->units)
                            if (!portal->regionFloat.contains(unitIndex->model->sprite->getPosition()))
                                listUnit.emplace_back(unitIndex);

                        for (auto& object : listUnit)
                            this->manager->delUnit(*object);

                        listUnit.clear();

                        std::list<Merchant*> listMerchant;
                        listMerchant.clear();

                        for (auto& merchant : this->manager->merchants)
                            if (!portal->regionFloat.intersects(merchant->model->sprite->getGlobalBounds()))
                                listMerchant.emplace_back(merchant);

                        for (auto& object : listMerchant)
                            this->manager->delMerchant(*object);

                        listMerchant.clear();

                        std::list<Item*> listItem;
                        listItem.clear();

                        for (auto& item : this->manager->items)
                            if (!item->picked && !portal->regionFloat.intersects(item->model->sprite->getGlobalBounds()))
                                listItem.emplace_back(item);

                        for (auto& object : listItem)
                            this->manager->delItem(*object);

                        listItem.clear();

                        std::list<Prop*> listProps;
                        listProps.clear();

                        for (auto& prop : this->manager->props)
                            if (!portal->regionFloat.intersects(prop->model->sprite->getGlobalBounds()))
                                listProps.emplace_back(prop);

                        for (auto& object : listProps)
                            this->manager->delProp(*object);

                        listProps.clear();

                        std::list<Environment*> listEnvironment;
                        listEnvironment.clear();

                        for (auto& environment : this->manager->environments)
                            if (!portal->regionFloat.intersects(environment->model->sprite->getGlobalBounds()))
                                listEnvironment.emplace_back(environment);

                        for (auto& object : listEnvironment)
                            this->manager->delEnvironment(*object);

                        listEnvironment.clear();

                        for (auto& environment : this->manager->environmentsFront)
                            if (!portal->regionFloat.intersects(environment->model->sprite->getGlobalBounds()))
                                listEnvironment.emplace_back(environment);

                        for (auto& object : listEnvironment)
                            this->manager->delEnvironment(*object);

                        listEnvironment.clear();

                        std::list<Terrain*> listTerrain;
                        listTerrain.clear();

                        for (auto& terrain : this->manager->terrain)
                            if (!portal->regionFloat.intersects(terrain->model->sprite->getGlobalBounds()))
                                listTerrain.emplace_back(terrain);

                        for (auto& object : listTerrain)
                            this->manager->delTerrain(*object);

                        listTerrain.clear();

                        std::list<Portal*> listPortal;
                        listPortal.clear();

                        for (auto& portalIndex : this->manager->portals)
                            if (portal != portalIndex && !portal->regionFloat.intersects(portalIndex->regionFloat))
                                listPortal.emplace_back(portalIndex);

                        for (auto& object : listPortal)
                            this->manager->delPortal(*object);

                        listPortal.clear();

                        break;
                    }

                    case ActionType::atExitTrigger:
                    {
                        value = true;
                        this->manager->moveStage = true;
                        this->manager->stageName = this->manager->worldMap->exit;
                        this->manager->worldMap->exit = "";
                        this->manager->spawnerIndex = 0;
                        break;
                    }

                    case ActionType::atToggleControl:
                    {
                        value = true;

                        this->manager->hud->owner->player->canControl = this->booleans.size() > 0 ? this->booleans.at(0) : this->manager->hud->owner->player->canControl;

                        break;
                    }

                    case ActionType::atToggleExtraModes:
                    {
                        value = true;
                        if (this->booleans.size() > 0)
                        {
                            this->manager->worldMap->extraModeInfo = (this->booleans.at(0) && !this->manager->globalSettings.extraModes);    

                            this->manager->globalSettings.extraModes = this->booleans.at(0);
                            this->manager->menu->saveOptions("", this->manager);

                        }     

                        break;
                    }

                    case ActionType::atExtraModesInfo:
                    {
                        value = true;
                        if (this->manager->worldMap->extraModeInfo)
                        {
                            this->manager->addMessageBox(MessageBoxType::mbtInfo, this->manager->language->getField("MAIN-MENU", "INFO-CAPTION"),
                                                                                  this->manager->language->getField("HUD", "EXTRA-MODES-INFO"));
                        }

                        break;
                    }

                    

                    case ActionType::atShowCreditsLabel:
                    {
                        value = true;

                        if (this->text.size() <= 0 || this->integers.size() <= 0)
                            break;

                        std::string textDescription = "", textTitle = "";
                        int index = 0;
                        for (auto& creditsIndex : this->manager->menu->creditsFrameList)
                        {
                            if (creditsIndex == this->text.at(0))
                            {
                                textDescription = this->manager->menu->listCredits.at(index);
                                textTitle = this->manager->menu->listCreditsCaption.at(index);
                                break;
                            }
                            index++;
                        }  

                        sf::Vector2f positionSpawn(0.f, 0.f);
                        for (auto& region : this->manager->portals)
                            if (region->index == this->integers.at(0))
                            {
                                positionSpawn = sf::Vector2f(region->regionFloat.left, region->regionFloat.top);
                                break;
                            }

                        FloatingText* floatingTextTitle = new FloatingText(textTitle,
                                                                      positionSpawn,
                                                                      FloatingTextType::fttDialog,
                                                                      this->manager->hud->owner->owner,
                                                                      0.f,
                                                                      this->manager, false, false, true);
                        floatingTextTitle->text->setFillColor(sf::Color::Yellow);
                        this->manager->addFloatingText(*floatingTextTitle);
                        
                        FloatingText* floatingTextDescription = new FloatingText(textDescription,
                                                                      sf::Vector2f(positionSpawn.x, positionSpawn.y + 30.f),
                                                                      FloatingTextType::fttDialog,
                                                                      this->manager->hud->owner->owner,
                                                                      0.f,
                                                                      this->manager, false, false, true);

                        this->manager->addFloatingText(*floatingTextDescription);

                        break;
                    }
                }
        }
        catch (...)
        {
            this->manager->log->append("Destroying action...");
        }
        this->isRunning = false;
    }
    return value;
}

bool Action::checkUnit(std::string name, bool setNull, bool checkAlive)
{
    if (setNull)
        this->unit = nullptr;

    if (name == "")
        return false;

    if (this->unit != nullptr)
        this->unit = finder::checkUnit(this->manager, this->unit);

    if (this->unit != nullptr)
        if (this->unit->alive)
            return false;
        else
            this->unit = nullptr;

    return this->updateUnit(name, checkAlive);
}

bool Action::updateUnit(std::string name, bool checkAlive)
{
    if (name != "")
        this->unitName = name;

    if (this->unitName == "" || this->unit != nullptr)
        return false;

    for (auto &unitIndex : this->manager->units)
        if (unitIndex->getName() == this->unitName && (unitIndex->alive || !checkAlive))
        {
            this->unit = unitIndex;
            return true;
        }

    if (this->unitName == "hero")
    {
        int index = 0;
        for (auto& unitIndex : this->manager->units)
            if (unitIndex->hero)
            {
                if (index == this->integerValue)
                {
                    this->unit = unitIndex;
                    return true;
                }
                index++;
            }
    }

    return false;
}
