#include "sourceBar.hpp"
#include "minimap.hpp"
#include "../unit/unit.hpp"
#include "../external/RichText/RichText.hpp"

#pragma once

#ifndef HUD_HPP
#define HUD_HPP

enum class StatusType {stOther, stStun, stInvisibility, stInvulnerability, stNone};

struct LayoutPosition
{
    sf::Vector2f skill;
    sf::Vector2f passive;
    sf::Vector2f item;
    sf::Vector2f healthBar;
    sf::Vector2f energyBar;
    sf::Vector2f experienceBar;
    sf::Vector2f foodBar;
    sf::Vector2f skillTree;
    sf::Vector2f passiveTree;
    sf::Vector2f bag;
    sf::Vector2f portrait;
    sf::Vector2f status;
    sf::Vector2f info;
    sf::Vector2f gold;
    sf::Vector2f timer;
    sf::Vector2f quest;
    sf::Vector2f skillTreeInfo;
    sf::Vector2f minimap;
    sf::Vector2f movementAbility;
    sf::Vector2f adrenalineIcon;
    sf::Vector2f adrenalineBar;
    sf::Vector2f helpIcon;
    sf::Vector2f weaponSwap;
};

struct LayoutVisibility
{
    bool skill;
    bool passive;
    bool item;
    bool healthBar;
    bool energyBar;
    bool experienceBar;
    bool foodBar;
    bool skillTree;
    bool passiveTree;
    bool bag;
    bool portrait;
    bool status;
    bool info;
    bool gold;
    bool tooltip;
    bool tooltipUnit;
    bool timer;
    bool minimap;
    bool movementAbility;
};

struct LayoutScale
{
    float skill;
    float passive;
    float item;
    float healthBar;
    float energyBar;
    float experienceBar;
    float foodBar;
    float skillTree;
    float passiveTree;
    float bag;
    float portrait;
    float status;
    float info;
    float gold;
    float minimap;
    float movementAbility;
};

class SkillIcon
{
    public:
        Model* icon;
        Model* iconCooldown;
        Model* iconHotkey;
        sf::Text *labelCooldown;
        sf::CircleShape* shapeChargesBackground;
        sf::RectangleShape* shapeEnergyCost;
        sf::RectangleShape* shapeHotkey;
        sf::Text* labelHotkey;
        sf::Text *labelCharges;
        sf::Text* labelEnergyCost;
        Ability *ability;
        Passive *passive;
        int hotkey;
        std::string caption;
        std::string description;
        std::string cooldown;
        std::string energyCost;
        SpecialEffect* sfxBinded;

        SkillIcon();
        ~SkillIcon();
};

class ItemIcon
{
    public:
        Item *item;
        Model* icon;
        Model* iconCooldown;
        sf::Text *labelCooldown;
        sf::Text *labelCharges;
        sf::CircleShape* shapeChargesBackground;
        sf::RectangleShape* shapeHotkey;
        sf::Text* labelHotkey;
        bool active;

        ItemIcon();
        ~ItemIcon();
};

class StatusIcon
{
    public:
        Model *icon;
        SkillSelectUnitSession *session;
        StatusType type;
        short int fade;
        short int buffType;
        std::string caption;
        std::string description;
        std::string origin;
        int stack;
        sf::Text* labelStacks;
        sf::RectangleShape* shapeStacksBackground;

        StatusIcon();
        ~StatusIcon();
};

class StorageIcon
{
    public:
        Model* model;
        sf::CircleShape* modelStackShape;
        sf::Text* modelStackLabel;
        Item* item;

        StorageIcon(Model* model = nullptr, sf::CircleShape* modelStackShape = nullptr, sf::Text* modelStackLabel = nullptr, Item* item = nullptr);
        ~StorageIcon();
};

class MerchantItem
{
    public:
        Model* icon;
        sf::RectangleShape* frame;
        sfe::RichText* label;
        int stock;
        int cost;
        std::string name;
        std::string caption;
        std::string description;
        bool active;

        MerchantItem();
        ~MerchantItem();
};

class GameLabel
{
    public:
        Model* icon;
        sfe::RichText* label;
        sf::RectangleShape* shapeBackground;
        bool active;

        GameLabel();
        ~GameLabel();
};

class SubclassInfo
{
    public:
        std::string name;
        std::string description;
        std::vector<std::string> abilities;
        std::vector<std::string> passives;
        GameLabel* button;
        sf::Vector2f position;

        SubclassInfo();
        ~SubclassInfo();
};

struct SkillTreeItemIcon
{
    Model* icon;
    Ability* ability;
    Passive* passive;
    sf::Vector2f position;
    int index;
    std::string abilityName;
};

struct SkillTreeBranch
{
    std::vector<Model*> icons;
    int index;
};

class Manager;

class Language;

class Merchant;

class Hud
{
    public:
        Manager *manager;
        Unit *owner;
        Model *unitIcon;
        SourceBar* healthBar;
        SourceBar* energyBar;
        SourceBar* experienceBar;
        SourceBar* adrenalineBar;
        SourceBar* foodBar;
        SourceBar* bossBar;
        Model *goldIcon;
        Model *armorPhysicalIcon;
        Model *armorMagicalIcon;
        Model* movementSpeedIcon;
        Model* healthRegenerationIcon;
        Model* energyRegenerationIcon;
        LayoutPosition layoutPosition;
        LayoutVisibility layoutVisibility;
        LayoutScale layoutScale;
        sf::Color colorFrameDefault;
        Minimap* minimap;
        
        sf::FloatRect hudDimension;
        sf::RectangleShape* tooltip;
        sf::RectangleShape* tooltipSkillTree;
        sf::RectangleShape* tooltipSkillTreeChoose;
        sf::RectangleShape* unitTip;
        sf::RectangleShape* itemTip;
        sf::RectangleShape* messageTooltip;
        sf::RectangleShape* tooltipMapCaption;
        sf::RectangleShape* tooltipMapQuest;
        sf::RectangleShape* tooltipSkillChooseInfo;
        sf::RectangleShape* abilityChargeBarBackground;
        sf::RectangleShape* abilityChargeBarPower;
        sf::RectangleShape* cinematicHeader;
        sf::RectangleShape* cinematicFooter;
        sf::RectangleShape* infoFrame;
        sf::RectangleShape* infoFramePermanent;
        sf::RectangleShape* tooltipAdrenalineHotkey;
        sf::RectangleShape* tooltipWeaponSwapHotkey;
        sf::RectangleShape* tooltipFoodHotkey;
        SkillIcon* skillIconMovementAbility;
        SkillIcon* skillIconQuickCooldown;
        std::list<SkillIcon*> skillIcons;
        std::list<SkillIcon*> passiveIcons;
        std::list<ItemIcon*> itemIcons;
        std::list<ItemIcon*> itemIconsWeaponSwapHint;
        std::list<StatusIcon*> statusIcons;
        std::list<sf::CircleShape*> itemsFrame; 
        std::list<sf::RectangleShape*> skillsFrame;
        std::list<sf::RectangleShape*> passivesFrame;
        std::list<SubclassInfo*> listSubclasses;
        ItemIcon* itemIconSelected;
        ItemIcon* itemIconCurrentFood;
        sfe::RichText *labelUnitTip;
        sfe::RichText *labelBoss;
        sf::Text* labelItemTip;
        sfe::RichText *labelTooltip;
        sfe::RichText *labelMessage;
        sfe::RichText* labelMapQuest;
        sfe::RichText* labelSkillChooseInfo;
        sf::Text *labelMapCaption;
        sf::Text *labelArmor;
        sf::Text *labelArmorMagical;
        sf::Text* labelMovementSpeed;
        sf::Text* labelEnergyRegeneration;
        sf::Text* labelHealthRegeneration;
        sf::Text *labelHealth;
        sf::Text *labelEnergy;
        sf::Text *labelLevel;
        sf::Text *labelGold;
        sf::Text *labelFps;
        sf::Text* labelInfo;
        sf::Text* labelTimer;
        sf::Text* labelFood;
        sf::Text* labelAdrenalineValue;
        sf::Text* labelAdrenalineHotkey;
        sf::Text* labelWeaponSwapHotkey;
        sf::Text* labelFoodHotkey;
        sf::Font *font;

        SpecialEffect* sfxStorageButtonBinded;

        float timeShowSkillInfoChangeTooltip = 0.f;
        float cooldownEat = 0.f;

        bool loaded = false;
        bool firstTime = false;
        bool mapCaptionVisible = true;
        bool showFps = false;
        bool showTooltip;
        bool showSkillTree = false;
        bool showSkillTreeInfo = false;
        bool showSkillTreeTooltip = false;
        bool showSkillBranchTooltip = false;
        bool showPassiveBranchTooltip = false;
        bool showAdrenalineAbilityReady = false; 
        bool showSkillInfoChanged = false;
        bool showAdrenalineIcon = false;
        std::string textCooldownTime;
        std::string textCooldownSeconds;
        std::string textEnergyCost;
        std::string textAbilityDisabled;
        std::string textAbilitySilenced;
        std::wstring textLevel;
        std::string textHealthPoint;
        std::string textArmorPhysical;
        std::string textArmorMagical;
        std::string textCheck;
        std::string textHP;
        std::string textEP;
        std::string textLV;

        int skillIconQuickCooldownAlpha;
        int merchantPageLimit;
        int merchantPageLimitColumn;
        int merchantPageCurrent;
        int merchantPageTotal;
        int merchantGold;
        sf::RectangleShape *merchantFrame;
        Model* merchantButtonArrowLeft;
        Model* merchantButtonArrowRight;
        Model* merchantButtonClose;
        sfe::RichText* merchantLabelGold;
        sfe::RichText* merchantLabelPage;
        std::vector<MerchantItem*> merchantItems;
        std::vector<SkillTreeItemIcon> skillTreeItems;
        std::vector<sf::RectangleShape*> storageFrames;
        Merchant *merchant;

        bool selectSubclass;
        bool storageEnabled;
        int storageActiveIndex;
        int storageColumnCount;
        sf::RectangleShape* storageFrame;
        sf::RectangleShape* storageHoverFrame;
        sfe::RichText* storageLabelItems;
        sfe::RichText* storageLabelSkills;
        sfe::RichText* storageLabelPassives;
        sfe::RichText* storageLabelClose;
        std::list<StorageIcon*> storageItems;
        std::vector<SkillTreeBranch*> skillTreeBranches;
        std::vector<SkillTreeBranch*> passiveTreeBranches;
        Model* weaponSwapArrow;
        Model* storageButton;
        Model* foodIcon;
        Model* skillTreeChooseIcon;
        Model* skillTreeIcon;
        Model* passiveTreeIcon;
        Model* adrenalineIcon;
        Model* helpIcon;
        Model* sellConfirmationIcon;
        Model* sellConfirmationPoint;
        Model* keyIcon;
        
        GameLabel* gLabelInteract;
        GameLabel* gLabelStorageHotkey;
        GameLabel* gLabelSkillTreeBranch;
        GameLabel* gLabelPassiveTreeBranch;
        GameLabel* gLabelHelp;
        GameLabel* selectionLabel;
        sf::Vector2f positionInteract;

        Unit* unitTooltip;

        bool unload();
        bool unloadSkills();
        bool unloadPassives();
        bool load(Unit *owner, sf::Vector2f position, sf::Font *font, Language &language);
        bool loadMerchant(sf::Vector2f position, sf::Font* font);
        bool loadStorage(sf::Vector2f position, sf::Font* font);
        bool loadSkills(sf::Vector2f position);
        bool loadPassives(sf::Vector2f position);
        bool update(float timer, sf::Vector2f position);
        std::string temporaryCalculatePercentual(float percentualValue);
        bool updateTooltip(sf::Vector2f position);
        bool updateTooltipSkill(sf::Vector2f position);
        bool updateTooltipPassive(sf::Vector2f position);
        bool updateTooltipItem(sf::Vector2f position);
        bool updateTooltipMerchant(sf::Vector2f position);
        bool updateTooltipStorage(sf::Vector2f position);
        bool updateTooltipStatus(sf::Vector2f position);
        bool updateTooltipShow(sf::Vector2f position);
        bool updateTooltipStorageFrame(sf::Vector2f position);
        bool updateUnitStatus(sf::Vector2f position);
        bool updateItemStatus(sf::Vector2f position);
        bool updateInventory(float timer, sf::Vector2f position);
        bool updateMapCaption(sf::Vector2f position);
        bool clearInventoryList(std::list<ItemIcon*> listItemIcon);
        bool clearInventory();
        bool removeItemReferences(Item* item);
        bool dropItemInventory(sf::Vector2f position);
        bool dropItemInventorySelected();
        bool generateItemsHud(sf::Vector2f position);
        bool updateHudAbilityIcon(SkillIcon *skillIcon);
        bool updateHudCharges(SkillIcon *skillIcon, ItemIcon *itemIcon);
        void updateTooltipColor(std::string description);
        sf::Color stringToColor(std::string value);
        bool setItemStats(float value, std::string fieldGroup, std::string fieldName, sf::Color color, bool colorAllText = false);
        std::string descriptionLoader(Ability* ability, Item* item, Passive* passive = nullptr);
        bool updateInventoryHotkeys();

        bool addSkillIconQuickCooldown(SkillIcon* skillIconTarget);
        bool setQuickCooldown(Ability* ability);
        bool updateQuickCooldown(float timer);
        bool removeQuickCooldown();

        bool checkWeaponSwapHint();
        bool updateWeaponSwap(float timer, sf::Vector2f position);

        bool checkCurrentFood();
        bool updateCurrentFood(float timer, sf::Vector2f position);
        
        bool updateHeroAttributes(sf::Vector2f position);
        bool updateHeroAttributesSingle(sf::Vector2f position);

        bool updateStatus(float timer, sf::Vector2f position);
        bool addNewStatus(SkillSelectUnitSession *session, sf::Vector2f position, int &index, StatusType type);
        bool updateSpecialStatus(SkillSelectUnitSession *session, bool &stunned, bool &invisible);
        float getStatusIconDuration(StatusIcon *statusIcon);
        bool updateStatusFade(StatusIcon *statusIcon);
        bool checkActiveMerchant();

        bool updateItemTooltip(Item* item, Model* icon, sf::Vector2f position);
        bool updateSkills(float timer, sf::Vector2f position);
        bool updatePassives(float timer, sf::Vector2f position);
        bool updateChargedSkill(float timer, sf::Vector2f position);
        bool updateMerchant(sf::Vector2f position);
        bool updateStorage(sf::Vector2f position, float timer);
        bool updateMerchantData();
        bool updateCinematicCanvas();

        bool updateHeroHud(float timer, sf::Vector2f position);
        bool updateHeroHudIcon(float timer, sf::Vector2f position);
        bool updateHeroHudBar(float timer, sf::Vector2f position);
        bool updateHeroHudMisc(float timer, sf::Vector2f position);
        bool updateHeroHudArmor(float timer, sf::Vector2f position);
        bool updateHeroHudLabel(float timer, sf::Vector2f position);
   
        bool updateOnClick(sf::Vector2f position, sf::Event::MouseButtonEvent button);
        bool updateMerchantsClick(sf::Vector2f position, sf::Event::MouseButtonEvent button);
        bool updateStorageClick(sf::Vector2f position, sf::Event::MouseButtonEvent button);
        bool updateSkillTreeClick(sf::Vector2f position, sf::Event::MouseButtonEvent button);
        bool updateSkillTreeClickPreview(sf::Vector2f position, sf::Event::MouseButtonEvent button);
        bool updateStorageList();
        bool toggleSkillTreeBranch();
        bool togglePassiveTreeBranch();
        bool showHelpTooltip();

        bool checkSkillTree();
        bool checkPassiveTree();
        bool skillTreeClear();
        bool updateSkillTree(sf::Vector2f position);

        bool updateSkillTreeBranch(sf::Vector2f position);
        bool createSkillTreeBranch();
        bool deleteSkillTreeBranch();

        bool updatePassiveTreeBranch(sf::Vector2f position);
        bool createPassiveTreeBranch();
        bool deletePassiveTreeBranch();

        bool createSelectionLabel();
        bool destroySelectionLabel();
        bool updateSelectionLabel(std::wstring description, sf::Vector2f position, float height = 100.f);

        bool inputMessageOpen();
        bool inputMessageUpdate(sf::Vector2f position);
        bool inputMessageClose();

        bool openStorage();
        bool closeStorage();
        bool searchNearestInteraction();

        bool openSelectSubclass();
        bool chooseSelectSubclass(sf::Vector2f position);
        bool closeSelectSubclass();
        bool updateSelectSubclass(float timer, sf::Vector2f position);
        bool updateTooltipSelectSubclass(sf::Vector2f position);

        bool showMapCaption(std::string caption = "");

        bool weaponSwap();
        bool weaponSpecialCast();

        bool toggleShowSkillTreeChoose();
        bool adrenalineBarUpdate(const float value, const float valueMax);
        bool eat();

        bool setSellConfirmationPosition(Model* model);
        bool showAvailableKey();

        Hud(Manager *manager);
        ~Hud();

};

#endif

