#include "hud.hpp"
#include "../manager.hpp"
#include "../text/language.hpp"
#include "../library/textLib.hpp"
#include "../library/mathLib.hpp"
#include "../library/constant.hpp"
#include "../skill/skillpack.hpp"
#include "../passive/passivepack.hpp"
#include <boost/lexical_cast.hpp>
#include <boost/algorithm/string.hpp>
#include <iomanip>
#include <sstream>
#include <type_traits>

SkillIcon::SkillIcon()
{
    this->icon = nullptr;
    this->iconCooldown = nullptr;
    this->labelCooldown = nullptr;
    this->labelHotkey = nullptr;
    this->labelCharges = nullptr;
    this->labelEnergyCost = nullptr;
    this->shapeChargesBackground = nullptr;
    this->shapeEnergyCost = nullptr;
    this->shapeHotkey = nullptr;
    this->ability = nullptr;
    this->passive = nullptr;
    this->iconHotkey = nullptr;
    this->sfxBinded = nullptr;
    this->hotkey = -1;
}

SkillIcon::~SkillIcon()
{
    if (this->icon != nullptr)
        delete this->icon;

    if (this->iconHotkey != nullptr)
        delete this->iconHotkey;

    if (this->labelHotkey != nullptr)
        delete this->labelHotkey;

    if (this->labelCharges != nullptr)
        delete this->labelCharges;

    if (this->labelEnergyCost != nullptr)
        delete this->labelEnergyCost;

    if (this->shapeChargesBackground != nullptr)
        delete this->shapeChargesBackground;

    if (this->shapeEnergyCost != nullptr)
        delete this->shapeEnergyCost;

    if (this->shapeHotkey)
        delete this->shapeHotkey;

    delete this->iconCooldown;
    delete this->labelCooldown;
}

ItemIcon::ItemIcon()
{
    this->item = nullptr;
    this->icon = nullptr;
    this->iconCooldown = nullptr;
    this->labelCooldown = nullptr;
    this->labelCharges = nullptr;
    this->shapeChargesBackground = nullptr;
    this->shapeHotkey = nullptr;
    this->labelHotkey = nullptr;
    this->active = true;
}

ItemIcon::~ItemIcon()
{
    if (this->labelCharges != nullptr)
        delete this->labelCharges;

    if (this->shapeChargesBackground != nullptr)
        delete this->shapeChargesBackground;

    if (this->shapeHotkey)
        delete this->shapeHotkey;

    if (this->labelHotkey != nullptr)
        delete this->labelHotkey;
}

StatusIcon::StatusIcon()
{
    this->icon = nullptr;
    this->session = nullptr;
    this->labelStacks = nullptr;
    this->shapeStacksBackground = nullptr;
    this->type = StatusType::stOther;
    this->fade = 0;
    this->caption = "";
    this->description = "";
    this->origin = "";
    this->buffType = 0;
    this->stack = 1;
}

StatusIcon::~StatusIcon()
{
    if (this->icon != nullptr)
        delete this->icon;

    if (this->labelStacks != nullptr)
        delete this->labelStacks;

    if (this->shapeStacksBackground != nullptr)
        delete this->shapeStacksBackground;
}

StorageIcon::StorageIcon(Model* model, sf::CircleShape* modelStackShape, sf::Text* modelStackLabel, Item* item)
{
    this->model = model;
    this->modelStackLabel = modelStackLabel;
    this->modelStackShape = modelStackShape;
    this->item = item;
}

StorageIcon::~StorageIcon()
{
    if (this->model != nullptr)
        delete this->model;

    if (this->modelStackLabel != nullptr)
        delete this->modelStackLabel;

    if (this->modelStackShape != nullptr)
        delete this->modelStackShape;
}

MerchantItem::MerchantItem()
{
    this->icon = nullptr;
    this->label = nullptr;
    this->stock = 0;
    this->cost = 0;
    this->caption = "";
    this->description = "";
    this->name = "";
    this->active = false;
}

MerchantItem::~MerchantItem()
{
    if (this->icon != nullptr)
        delete this->icon;

    if (this->label != nullptr)
        delete this->label;
}

GameLabel::GameLabel()
{
    this->active = false;
    this->icon = nullptr;
    this->label = nullptr;
    this->shapeBackground = nullptr;
}

GameLabel::~GameLabel()
{
    if (this->icon != nullptr)
        delete this->icon;
    if (this->label != nullptr)
        delete this->label;
    if (this->shapeBackground != nullptr)
        delete this->shapeBackground;
}

SubclassInfo::SubclassInfo()
{
    this->name = "";
    this->description = "";
    this->abilities.clear();
    this->passives.clear();
    this->button = nullptr;
}

SubclassInfo::~SubclassInfo()
{
    this->name = "";
    this->description = "";
    this->abilities.clear();
    this->passives.clear();
    if (this->button)
        delete this->button;
}

Hud::Hud(Manager *manager)
{
    this->manager = manager;
    this->owner = nullptr;
    this->tooltip = nullptr;
    this->tooltipSkillTree = nullptr;
    this->tooltipSkillTreeChoose = nullptr;
    this->tooltipAdrenalineHotkey = nullptr;
    this->tooltipWeaponSwapHotkey = nullptr;
    this->tooltipFoodHotkey = nullptr;
    this->messageTooltip = nullptr;
    this->tooltipMapCaption = nullptr;
    this->infoFrame = nullptr;
    this->infoFramePermanent = nullptr;
    this->unitTip = nullptr;
    this->itemTip = nullptr;
    this->unitIcon = nullptr;
    this->healthBar = nullptr;
    this->energyBar = nullptr;
    this->experienceBar = nullptr;
    this->adrenalineBar = nullptr;
    this->foodBar = nullptr;
    this->bossBar = nullptr;
    this->tooltipMapQuest = nullptr;
    this->labelMapQuest = nullptr;
    this->tooltipSkillChooseInfo = nullptr;
    this->labelSkillChooseInfo = nullptr;
    this->goldIcon = nullptr;
    this->armorMagicalIcon = nullptr;
    this->armorPhysicalIcon = nullptr;
    this->movementSpeedIcon = nullptr;
    this->healthRegenerationIcon = nullptr;
    this->energyRegenerationIcon = nullptr;
    this->labelMessage = nullptr;
    this->labelUnitTip = nullptr;
    this->labelBoss = nullptr;
    this->labelItemTip = nullptr;
    this->labelTooltip = nullptr;
    this->labelArmor = nullptr;
    this->labelArmorMagical = nullptr;
    this->labelMovementSpeed = nullptr;
    this->labelEnergyRegeneration = nullptr;
    this->labelHealthRegeneration = nullptr;
    this->labelHealth = nullptr;
    this->labelEnergy = nullptr;
    this->labelLevel = nullptr;
    this->labelGold = nullptr;
    this->labelFps = nullptr;
    this->labelTimer = nullptr;
    this->labelMapCaption = nullptr;
    this->labelFood = nullptr;
    this->labelAdrenalineValue = nullptr;
    this->labelAdrenalineHotkey = nullptr;
    this->labelWeaponSwapHotkey = nullptr;
    this->labelFoodHotkey = nullptr;
    this->labelInfo = nullptr;
    this->font = nullptr;
    this->merchantFrame = nullptr;
    this->merchantButtonArrowLeft = nullptr;
    this->merchantButtonArrowRight = nullptr;
    this->merchantButtonClose = nullptr;
    this->merchantLabelGold = nullptr;
    this->merchantLabelPage = nullptr;
    this->weaponSwapArrow = nullptr;
    this->itemIconCurrentFood = nullptr;
    this->storageButton = nullptr;
    this->storageFrame = nullptr;
    this->storageHoverFrame = nullptr;
    this->storageLabelItems = nullptr;
    this->storageLabelSkills = nullptr;
    this->storageLabelPassives = nullptr;
    this->storageLabelClose = nullptr;
    this->foodIcon = nullptr;
    this->keyIcon = nullptr;
    this->adrenalineIcon = nullptr;
    this->skillTreeChooseIcon = nullptr;
    this->skillTreeIcon = nullptr;
    this->passiveTreeIcon = nullptr;
    this->helpIcon = nullptr;
    this->sellConfirmationIcon = nullptr;
    this->sellConfirmationPoint = nullptr;
    this->itemIconSelected = nullptr;
    this->abilityChargeBarBackground = nullptr;
    this->abilityChargeBarPower = nullptr;
    this->gLabelInteract = nullptr;
    this->gLabelStorageHotkey = nullptr;
    this->gLabelSkillTreeBranch = nullptr;
    this->gLabelPassiveTreeBranch = nullptr;
    this->gLabelHelp = nullptr;
    this->cinematicHeader = nullptr;
    this->cinematicFooter = nullptr;
    this->selectionLabel = nullptr;
    this->sfxStorageButtonBinded = nullptr;
    this->storageItems.clear();
    this->merchant = nullptr;
    this->loaded = false;
    this->firstTime = false;
    this->storageEnabled = false;
    this->mapCaptionVisible = true;
    this->showFps = false;
    this->selectSubclass = false;
    this->showTooltip = true;
    this->showSkillTree = false;
    this->showSkillTreeInfo = false;
    this->showSkillTreeTooltip = false;
    this->showSkillBranchTooltip = false;
    this->showPassiveBranchTooltip = false;
    this->showAdrenalineAbilityReady = false; 
    this->showSkillInfoChanged = false;
    this->showAdrenalineIcon = false;
    this->unitTooltip = nullptr;
    this->minimap = new Minimap(manager);
    this->skillIconMovementAbility = nullptr;
    this->skillIconQuickCooldown = nullptr;
    this->skillIcons.clear();
    this->itemIcons.clear();
    this->itemIconsWeaponSwapHint.clear();
    this->statusIcons.clear();
    this->passiveIcons.clear();
    this->itemsFrame.clear();
    this->skillsFrame.clear();
    this->passivesFrame.clear();
    this->merchantItems.clear();
    this->listSubclasses.clear();
    this->skillTreeItems.clear();
    this->storageFrames.clear();
    this->merchantPageLimit = 15;  
    this->merchantPageLimitColumn = 5;
    this->merchantPageCurrent = 0;
    this->merchantPageTotal = 0;
    this->merchantGold = 0;
    this->storageActiveIndex = 0;
    this->storageColumnCount = 8;
    this->timeShowSkillInfoChangeTooltip = 1.f;
    this->cooldownEat = 0.f;
    this->skillIconQuickCooldownAlpha = 0;

    this->colorFrameDefault = sf::Color(100, 100, 100, 100);
    
    this->hudDimension = sf::FloatRect(0.f, 0.f, 325.f, 180.f);

    this->layoutPosition.bag = sf::Vector2f(385.f, 90.f);
    this->layoutPosition.gold = sf::Vector2f(0.f, 100.f);
    this->layoutPosition.status = sf::Vector2f(485.f, 30.f);
    this->layoutPosition.portrait = sf::Vector2f(5.f, 75.f);
    this->layoutPosition.info = sf::Vector2f(285.f, 39.f);
    this->layoutPosition.foodBar = sf::Vector2f(475.f, 60.f);
    this->layoutPosition.skillTree = sf::Vector2f(475.f, 135.f);
    this->layoutPosition.passiveTree = sf::Vector2f(530.f, 135.f);
    this->layoutPosition.experienceBar = sf::Vector2f(80.f, 15.f);
    this->layoutPosition.energyBar = sf::Vector2f(80.f, 27.f);
    this->layoutPosition.healthBar = sf::Vector2f(80.f, 39.f);
    this->layoutPosition.skill = sf::Vector2f(80.f, 85.f);
    this->layoutPosition.passive = sf::Vector2f(80.f, 135.f);
    this->layoutPosition.item = sf::Vector2f(80.f, 185.f);
    this->layoutPosition.timer = sf::Vector2f(0.f, 0.f);;
    this->layoutPosition.quest = sf::Vector2f(0.f, 0.f);
    this->layoutPosition.skillTreeInfo = sf::Vector2f(0.f, 0.f);
    this->layoutPosition.minimap = sf::Vector2f(500.f, 500.f);
    this->layoutPosition.movementAbility = sf::Vector2f(1240.f, 90.f);
    this->layoutPosition.adrenalineIcon = sf::Vector2f(615.f, 800.f);
    this->layoutPosition.adrenalineBar = sf::Vector2f(615.f, 200.f);
    this->layoutPosition.helpIcon = sf::Vector2f(0.f, 0.f);

    this->layoutVisibility.bag = true;
    this->layoutVisibility.gold = true;
    this->layoutVisibility.status = true;
    this->layoutVisibility.portrait = true;
    this->layoutVisibility.info = true;
    this->layoutVisibility.foodBar = true;
    this->layoutVisibility.skillTree = true;
    this->layoutVisibility.passiveTree = true;
    this->layoutVisibility.experienceBar = true;
    this->layoutVisibility.energyBar = true;
    this->layoutVisibility.healthBar = true;
    this->layoutVisibility.skill = true;
    this->layoutVisibility.passive = true;
    this->layoutVisibility.item = true;
    this->layoutVisibility.tooltip = true;
    this->layoutVisibility.timer = true;
    this->layoutVisibility.minimap = true;
    this->layoutVisibility.movementAbility = true;

    this->layoutScale.bag = 1.f;
    this->layoutScale.gold = 1.f;
    this->layoutScale.status = 1.f;
    this->layoutScale.portrait = 1.f;
    this->layoutScale.info = 1.f;
    this->layoutScale.foodBar = 1.f;
    this->layoutScale.skillTree = 1.f;
    this->layoutScale.passiveTree = 1.f;
    this->layoutScale.experienceBar = 1.f;
    this->layoutScale.energyBar = 1.f;
    this->layoutScale.healthBar = 1.f;
    this->layoutScale.skill = 1.f;
    this->layoutScale.passive = 1.f;
    this->layoutScale.item = 1.f;
    this->layoutScale.minimap = 1.f;
    this->layoutScale.movementAbility = 1.f;
}

Hud::~Hud()
{
    this->owner->manager->log->append("Destroying hud...");

    this->font = nullptr;

    this->unload();
    this->skillTreeClear();
    this->deleteSkillTreeBranch();

    this->sellConfirmationPoint = nullptr;

    if (this->selectionLabel)
        delete this->selectionLabel;
    if (this->tooltip != nullptr)
        delete this->tooltip;
    if (this->tooltipSkillTree != nullptr)
        delete this->tooltipSkillTree;
    if (this->tooltipSkillTreeChoose != nullptr)
        delete this->tooltipSkillTreeChoose; 
    if (this->tooltipAdrenalineHotkey != nullptr)
        delete this->tooltipAdrenalineHotkey;
    if (this->tooltipWeaponSwapHotkey != nullptr)
        delete this->tooltipWeaponSwapHotkey;
    if (this->tooltipFoodHotkey != nullptr)
        delete this->tooltipFoodHotkey;
    if (this->messageTooltip != nullptr)
        delete this->messageTooltip;
    if (this->labelMessage != nullptr)
        delete this->labelMessage;
    if (this->unitTip != nullptr)
        delete this->unitTip;
    if (this->itemTip)
        delete this->itemTip;
    if (this->unitIcon != nullptr)
        delete this->unitIcon;
    if (this->healthBar != nullptr)
        delete this->healthBar;
    if (this->energyBar != nullptr)
        delete this->energyBar;
    if (this->experienceBar != nullptr)
        delete this->experienceBar;
    if (this->adrenalineBar != nullptr)
        delete this->adrenalineBar;
    if (this->foodBar != nullptr)
        delete this->foodBar;
    if (this->bossBar != nullptr)
        delete this->bossBar;
    if (this->goldIcon != nullptr)
        delete this->goldIcon;
    if (this->tooltipMapQuest != nullptr)
        delete this->tooltipMapQuest;
    if (this->labelMapQuest != nullptr)
        delete this->labelMapQuest;
    if (this->tooltipSkillChooseInfo != nullptr)
        delete this->tooltipSkillChooseInfo;
    if (this->labelSkillChooseInfo != nullptr)
        delete this->labelSkillChooseInfo;
    if (this->labelMapCaption != nullptr)
        delete this->labelMapCaption;
    if (this->armorMagicalIcon != nullptr)
        delete this->armorMagicalIcon;
    if (this->armorPhysicalIcon != nullptr)
        delete this->armorPhysicalIcon;
    if (this->movementSpeedIcon != nullptr)
        delete this->movementSpeedIcon;
    if (this->healthRegenerationIcon != nullptr)
        delete this->healthRegenerationIcon;
    if (this->energyRegenerationIcon != nullptr)
        delete this->energyRegenerationIcon;
    if (this->labelUnitTip != nullptr)
        delete this->labelUnitTip;
    if (this->labelBoss != nullptr)
        delete this->labelBoss;
    if (this->labelItemTip)
        delete this->labelItemTip;
    if (this->infoFrame != nullptr)
        delete this->infoFrame;
    if (this->labelTooltip != nullptr)
        delete this->labelTooltip;
    if (this->labelArmor != nullptr)
        delete this->labelArmor;
    if (this->labelArmorMagical != nullptr)
        delete this->labelArmorMagical;
    if (this->labelMovementSpeed != nullptr)
        delete this->labelMovementSpeed;
    if (this->labelHealthRegeneration != nullptr)
        delete this->labelHealthRegeneration;
    if (this->labelEnergyRegeneration != nullptr)
        delete this->labelEnergyRegeneration;
    if (this->labelInfo != nullptr)
        delete this->labelInfo;
    if (this->labelHealth != nullptr)
        delete this->labelHealth;
    if (this->labelEnergy != nullptr)
        delete this->labelEnergy;
    if (this->labelFood != nullptr)
        delete this->labelFood;
    if (this->labelAdrenalineValue != nullptr)
        delete this->labelAdrenalineValue;
    if (this->labelAdrenalineHotkey != nullptr)
        delete this->labelAdrenalineHotkey;
    if (this->labelWeaponSwapHotkey != nullptr)
        delete this->labelWeaponSwapHotkey;
    if (this->labelFoodHotkey != nullptr)
        delete this->labelFoodHotkey;
    if (this->labelLevel != nullptr)
        delete this->labelLevel;
    if (this->labelGold != nullptr)
        delete this->labelGold;
    if (this->labelFps != nullptr)
        delete this->labelFps;
    if (this->labelTimer != nullptr)
        delete this->labelTimer;
    if (this->merchantFrame != nullptr)
        delete this->merchantFrame;
    if (this->merchantButtonArrowLeft != nullptr)
        delete this->merchantButtonArrowLeft;
    if (this->merchantButtonArrowRight != nullptr)
        delete this->merchantButtonArrowRight;
    if (this->merchantButtonClose != nullptr)
        delete this->merchantButtonClose;
    if (this->merchantLabelGold != nullptr)
        delete this->merchantLabelGold;
    if (this->merchantLabelPage != nullptr)
        delete this->merchantLabelPage;
    if (this->storageButton != nullptr)
        delete this->storageButton;
    if (this->weaponSwapArrow != nullptr)
        delete this->weaponSwapArrow;
    if (this->itemIconCurrentFood != nullptr)
    {
        if (this->itemIconCurrentFood->icon != nullptr)
            delete this->itemIconCurrentFood->icon;
        delete this->itemIconCurrentFood;
    }
    if (this->foodIcon != nullptr)
        delete this->foodIcon;
    if (this->keyIcon != nullptr)
        delete this->keyIcon;
    if (this->adrenalineIcon != nullptr)
        delete this->adrenalineIcon;
    if (this->skillTreeChooseIcon != nullptr)
        delete this->skillTreeChooseIcon;
    if (this->skillTreeIcon != nullptr)
        delete this->skillTreeIcon;
    if (this->passiveTreeIcon != nullptr)
        delete this->passiveTreeIcon;
    if (this->helpIcon != nullptr)
        delete this->helpIcon;
    if (this->sellConfirmationIcon != nullptr)
        delete this->sellConfirmationIcon;
    if (this->storageFrame != nullptr)
        delete this->storageFrame;
    if (this->storageHoverFrame != nullptr)
        delete this->storageHoverFrame;
    if (this->storageLabelItems != nullptr)
        delete this->storageLabelItems;
    if (this->storageLabelSkills != nullptr)
        delete this->storageLabelSkills;
    if (this->storageLabelPassives != nullptr)
        delete this->storageLabelPassives;
    if (this->storageLabelClose != nullptr)
        delete this->storageLabelClose;
    if (this->abilityChargeBarBackground != nullptr)
        delete this->abilityChargeBarBackground;
    if (this->abilityChargeBarPower != nullptr)
        delete this->abilityChargeBarPower;
    if (!this->gLabelInteract)
        delete this->gLabelInteract;
    if (!this->gLabelStorageHotkey)
        delete this->gLabelStorageHotkey;
    if (!this->gLabelSkillTreeBranch)
        delete this->gLabelSkillTreeBranch;
    if (!this->gLabelHelp)
        delete this->gLabelHelp;
    if (!this->gLabelPassiveTreeBranch)
        delete this->gLabelPassiveTreeBranch;
    if (!this->cinematicHeader)
        delete this->cinematicHeader;
    if (!this->cinematicFooter)
        delete this->cinematicFooter;
    if (this->minimap)
        delete this->minimap;
}

bool Hud::inputMessageOpen()
{
    return true;
}

bool Hud::inputMessageUpdate(sf::Vector2f position)
{
    if (!this->manager->message.isTyping)
        return false;

    this->messageTooltip->setPosition(sf::Vector2f(position.x + 90.f, position.y - 245.f));
    this->labelMessage->setPosition(sf::Vector2f(position.x + 100.f, position.y - 240.f));

    this->labelMessage->clear();
    *this->labelMessage << sf::Color::Yellow << "[text]: " << sf::Color::White << this->manager->message.text;
    this->messageTooltip->setSize(sf::Vector2f(this->labelMessage->getGlobalBounds().width + 20.f, this->labelMessage->getGlobalBounds().height + 15.f));

    return true;
}

bool Hud::inputMessageClose()
{
    return true;
}

bool Hud::showMapCaption(std::string caption)
{
    if (!this->loaded)
        return false;

    std::string captionValue = caption;
    if (captionValue == "" && this->mapCaptionVisible)
        captionValue = TextLib::getStageName(this->manager->worldMap->mapname, this->manager->language);

    if (captionValue == "")
        return false;

    this->mapCaptionVisible = false;

    this->labelMapCaption->setString(TextLib::stringToWideString(captionValue));
    this->labelMapCaption->setFillColor(sf::Color(255, 255, 0, 255));
    this->tooltipMapCaption->setFillColor(sf::Color(100, 100, 100, 255));

    return true;
}

std::string Hud::descriptionLoader(Ability *ability, Item *item, Passive *passive)
{
    std::string description = "";
    std::string descriptionOriginal = "";
    if (ability != nullptr)
        description = ability->description;
    else if (item != nullptr)
        description = item->description;
    else if (passive != nullptr)
        description = passive->description;

    if (description == "")
        return "";

    descriptionOriginal = description;

    bool keywordFound = false;
    std::string keywordValue = "";
    char keywordPrefix = '[';
    char keywordSuffix = ']';

    bool keywordFoundAbility = false;
    std::string keywordValueAbility = "";
    char keywordPrefixAbility = '<';
    char keywordSuffixAbility = '>';

    Ability *subAbility = ability;
    if (item != nullptr)
        subAbility = nullptr;

    for (char& charIndex : descriptionOriginal)
    {
        if (!keywordFound)
            keywordFound = (charIndex == keywordPrefix);
        else
        {
            keywordFound = (charIndex != keywordSuffix);

            if (!keywordFoundAbility)
                keywordFoundAbility = (charIndex == keywordPrefixAbility);
            else
            {
                keywordFoundAbility = (charIndex != keywordSuffixAbility);
                if (keywordFoundAbility)
                    keywordValueAbility += charIndex;
                else if (keywordValueAbility != "")
                {
                    description = boost::algorithm::replace_first_copy(description,
                                                                       keywordPrefixAbility +
                                                                       keywordValueAbility  +
                                                                       keywordSuffixAbility,
                                                                       "");

                    if (subAbility == nullptr && item != nullptr && passive == nullptr)
                    {
                        if (item->ability->getName() == keywordValueAbility)
                            subAbility = item->ability;
                    }
                    else
                    {
                        bool usePassives = false;
                        AbilityActive* abilityActive = nullptr;
                        Ability* subAbilityPrevious = nullptr;
                        std::vector<Ability*> abilityList;
                        std::vector<Buff*> buffList;

                        if (passive != nullptr && subAbility == nullptr)
                        {
                            usePassives = true;
                            abilityList = passive->abilities;
                            buffList = passive->buffs;
                        }

                        if (dynamic_cast<AbilityActive*>(subAbility) == 0)
                            subAbility = ability;

                        if (dynamic_cast<AbilityActive*>(subAbility) != 0)
                        {
                            subAbilityPrevious = subAbility;
                            
                            abilityActive = dynamic_cast<AbilityActive*>(subAbility);
                            abilityList = abilityActive->abilities;
                            if (abilityActive->abilityPreview)
                                abilityList.push_back(abilityActive->abilityPreview);
                            buffList = abilityActive->buffs;                            
                        }

                        if (usePassives || abilityActive != nullptr)
                        {
                            for (auto& abilityIndex : abilityList)
                                if (abilityIndex->getName() == keywordValueAbility)
                                    subAbility = abilityIndex;
     
                            if (subAbility == subAbilityPrevious || usePassives)
                                for (auto& abilityIndex : buffList)
                                    if (abilityIndex->getName() == keywordValueAbility)
                                        subAbility = abilityIndex;
                                
                                                                                        
                        }  
                    }
                    keywordValueAbility = "";
                    keywordValue = "";
                    keywordFoundAbility = false;
                }
            }

            if (!keywordFound)
            {
                if (subAbility == nullptr && item != nullptr && passive == nullptr)
                    description = boost::algorithm::replace_first_copy(description,
                                                                       keywordPrefix + keywordValue + keywordSuffix,
                                                                       item->getField(keywordValue));
                else if (subAbility == nullptr && item == nullptr && passive != nullptr)
                    description = boost::algorithm::replace_first_copy(description,
                                                                       keywordPrefix + keywordValue + keywordSuffix,
                                                                       passive->getField(keywordValue));
                else if (subAbility != nullptr)
                    description = boost::algorithm::replace_first_copy(description,
                                                                       keywordPrefix + keywordValue + keywordSuffix,
                                                                       subAbility->getField(keywordValue));  
              
                keywordValue = "";
                keywordValueAbility = "";
                if (item != nullptr || passive != nullptr)
                    subAbility = nullptr;
                else if (ability != nullptr)
                    subAbility = ability;
            }
            else if (!keywordFoundAbility && charIndex != keywordSuffixAbility)
                keywordValue += charIndex;
        }
    }

    return description;
}

bool Hud::updateHudCharges(SkillIcon *skillIcon, ItemIcon *itemIcon)
{
    Ability *ability = nullptr;
    sf::CircleShape *shapeChargesBackground = nullptr;
    sf::RectangleShape *shapeEnergyCost = nullptr;
    sf::RectangleShape* shapeHotkey = nullptr;
    sf::Text *labelCharges = nullptr;
    sf::Text *labelHotkey = nullptr;
    sf::Text *labelEnergyCost = nullptr;

    if (skillIcon != nullptr)
    {
        ability = skillIcon->ability;
        shapeChargesBackground = skillIcon->shapeChargesBackground;
        shapeHotkey = skillIcon->shapeHotkey;
        shapeEnergyCost = skillIcon->shapeEnergyCost;
        labelEnergyCost = skillIcon->labelEnergyCost;
        labelHotkey = skillIcon->labelHotkey;
        labelCharges = skillIcon->labelCharges;
    }
    else if (itemIcon != nullptr)
    {
        ability = itemIcon->item->ability;
        shapeChargesBackground = itemIcon->shapeChargesBackground;
        shapeHotkey = itemIcon->shapeHotkey;
        labelHotkey = itemIcon->labelHotkey;
        labelCharges = itemIcon->labelCharges;
    }
    else
        return false;

    if (ability == nullptr)
        return false;

    std::string charges = "";

    if (itemIcon != nullptr)
    {
        if (itemIcon->item->ability != nullptr && itemIcon->item->consumible)
            if (itemIcon->item->stack > 1)
                charges = itemIcon->item->getField("stack");
            else
            {
                if (labelCharges != nullptr)
                    labelCharges->setString("");
            }
    }
    
    if (charges == "")
        charges = ability->getField("charges-current");

    if (charges != "")
    {
        if (shapeChargesBackground == nullptr)
        {
            shapeChargesBackground = new sf::CircleShape(9);
            shapeChargesBackground->setFillColor(sf::Color(100, 100, 100, 200));

            if (skillIcon != nullptr)
                skillIcon->shapeChargesBackground = shapeChargesBackground;
            else if (itemIcon != nullptr)
                itemIcon->shapeChargesBackground = shapeChargesBackground;

        }
        if (labelCharges == nullptr)
        {
            labelCharges = new sf::Text;
            labelCharges->setFont(*this->font);

            if (skillIcon != nullptr)
                skillIcon->labelCharges = labelCharges;
            else if (itemIcon != nullptr)
                itemIcon->labelCharges = labelCharges;
        }

        labelCharges->setCharacterSize(this->manager->fontSizeVeryTiny);
        labelCharges->setString(charges);
        labelCharges->setColor(sf::Color(255, 255, 255, 255));
    }

    if (!shapeHotkey)
    {
        shapeHotkey = new sf::RectangleShape(sf::Vector2f(16.f, 16.f));
        shapeHotkey->setFillColor(sf::Color(100, 100, 100, 100));
    }

    if (!labelHotkey)
    {
        labelHotkey = new sf::Text;
        labelHotkey->setFont(*this->font);
        labelHotkey->setColor(sf::Color(255, 255, 255, 255));
    }

    labelHotkey->setCharacterSize(this->manager->fontSizeNormal);
    labelHotkey->setString(this->owner->player->control->getHotkeyChar(ability->hotkey));

    if (skillIcon)
    {
        skillIcon->shapeHotkey = shapeHotkey;
        skillIcon->labelHotkey = labelHotkey;
    }   
    else if (itemIcon)
    {
        itemIcon->shapeHotkey = shapeHotkey;
        itemIcon->labelHotkey = labelHotkey;
    }    

    if (!skillIcon)
        return false;

    if (skillIcon->ability->energyCost == 0.f)
        return false;

    if (!skillIcon->shapeEnergyCost)
    {
        skillIcon->shapeEnergyCost = new sf::RectangleShape(sf::Vector2f(15.f, 15.f));
        skillIcon->shapeEnergyCost->setFillColor(sf::Color(100, 100, 100, 200));
    }

    if (!skillIcon->labelEnergyCost)
    {
        skillIcon->labelEnergyCost = new sf::Text;
        skillIcon->labelEnergyCost->setFont(*this->font);
        skillIcon->labelEnergyCost->setColor(sf::Color(100,255,200,255));
    }

    skillIcon->labelEnergyCost->setCharacterSize(this->manager->fontSizeMicro);
    skillIcon->labelEnergyCost->setString(skillIcon->ability->getField("energy-cost"));
 
    return true;
}


bool Hud::updateHudAbilityIcon(SkillIcon *skillIcon)
{
    if (!skillIcon)
        return false;

    if (skillIcon->ability != nullptr)
    {
        if (skillIcon->ability->updateTooltip)
        {
            skillIcon->ability->updateTooltip = false;

            Model* icon = new Model(this->manager);
            icon->load(skillIcon->ability->icon, skillIcon->icon->getPosition(PositionRegion::prDefault));
            icon->sprite->scale(this->layoutScale.movementAbility, this->layoutScale.movementAbility);

            delete skillIcon->icon;
            skillIcon->icon = icon;

            skillIcon->ability->loadLanguage();
            skillIcon->caption = skillIcon->ability->caption;
            skillIcon->description = skillIcon->ability->description;
            skillIcon->cooldown = skillIcon->ability->getField("cooldown");
            skillIcon->energyCost = skillIcon->ability->getField("energy-cost");
        }
    }
    else if (skillIcon->passive != nullptr)
    {
        if (skillIcon->passive->updateTooltip)
        {
            skillIcon->passive->updateTooltip = false;

            Model* icon = new Model(this->manager);
            icon->load(skillIcon->passive->icon, skillIcon->icon->getPosition(PositionRegion::prDefault));
            icon->sprite->scale(this->layoutScale.passive, this->layoutScale.passive);

            delete skillIcon->icon;
            skillIcon->icon = icon;

            skillIcon->passive->loadLanguage();
            skillIcon->caption = skillIcon->passive->caption;
            skillIcon->description = skillIcon->passive->description;
            skillIcon->cooldown = skillIcon->passive->getField("cooldown");
            skillIcon->energyCost = 0.f;
        }
    }   

    return true;
}

bool Hud::loadStorage(sf::Vector2f position, sf::Font* font)
{
    if (this->storageFrame == nullptr)
    {
        this->storageFrame = new sf::RectangleShape(sf::Vector2f(400.f, 265.f));
        this->storageFrame->setFillColor(sf::Color(200, 160, 120, 185));
        this->storageFrame->setOutlineColor(sf::Color(50, 50, 50, 250));
        this->storageFrame->setOutlineThickness(2.f);
    }

    if (this->storageHoverFrame == nullptr)
    {
        this->storageHoverFrame = new sf::RectangleShape(sf::Vector2f(1.f, 1.f));
        this->storageHoverFrame->setFillColor(sf::Color(255, 200, 50, 175));
    }

    if (this->storageButton == nullptr)
    {
        this->storageButton = new Model(this->manager);
        this->storageButton->load("interface/bag", position);
        this->storageButton->sprite->setScale(this->layoutScale.bag, this->layoutScale.bag);
    }

    if (this->weaponSwapArrow == nullptr)
    {
        this->weaponSwapArrow = new Model(this->manager);
        this->weaponSwapArrow->load("interface/weapon-swap-arrow", position);
        this->weaponSwapArrow->sprite->setScale(1.f, 1.f);
    }

    if (this->storageFrames.size() <= 0)
        for (int index = 0; index < std::stoi(constant::getField(this->manager->constantList, "STORAGE-ITEMS-LIMIT")); index++)
        {
            sf::RectangleShape* frame = new sf::RectangleShape(sf::Vector2f(32.f, 32.f));
            frame->setFillColor(sf::Color(120, 80, 60, 200));
            frame->setOutlineThickness(1.f);
            frame->setOutlineColor(sf::Color(50, 20, 30, 255));

            this->storageFrames.emplace_back(frame);
        }

    if (this->foodIcon == nullptr)
    {
        this->foodIcon = new Model(this->manager);
        this->foodIcon->load("interface/food", position);
        this->foodIcon->sprite->setScale(this->layoutScale.foodBar, this->layoutScale.foodBar);
    }

    if (this->adrenalineIcon == nullptr)
    {
        this->adrenalineIcon = new Model(this->manager);
        this->adrenalineIcon->load("interface/adrenaline", position);
        this->adrenalineIcon->sprite->setScale(1.f, 1.f);
    }

    if (this->skillTreeChooseIcon == nullptr)
    {
        this->skillTreeChooseIcon = new Model(this->manager);
        this->skillTreeChooseIcon->load("interface/exclamation-mark", position);
        this->skillTreeChooseIcon->sprite->setScale(1.f, 1.f);
    }

    if (this->skillTreeIcon == nullptr)
    {
        this->skillTreeIcon = new Model(this->manager);
        this->skillTreeIcon->load("interface/skill-tree", position);
        this->skillTreeIcon->sprite->setScale(this->layoutScale.skillTree, this->layoutScale.skillTree);
    }

    if (this->passiveTreeIcon == nullptr)
    {
        this->passiveTreeIcon = new Model(this->manager);
        this->passiveTreeIcon->load("interface/passive-tree", position);
        this->passiveTreeIcon->sprite->setScale(this->layoutScale.passiveTree, this->layoutScale.passiveTree);
    }

    if (this->helpIcon == nullptr)
    {
        this->helpIcon = new Model(this->manager);
        this->helpIcon->load("interface/help-icon", position);
        this->helpIcon->sprite->setScale(1.f, 1.f);
    }

    if (this->sellConfirmationIcon == nullptr)
    {
        this->sellConfirmationIcon = new Model(this->manager);
        this->sellConfirmationIcon->load("interface/check-in", sf::Vector2f(-1.f, 1.f));
        this->sellConfirmationIcon->sprite->setScale(1.f, 1.f);
    }

    if (this->storageLabelItems == nullptr)
    {
        this->storageLabelItems = new sfe::RichText;
        this->storageLabelItems->setFont(*font);
        this->storageLabelItems->setPosition(position);
        this->storageLabelItems->setCharacterSize(this->manager->fontSizeNormal);
        this->storageLabelItems->clear();
        *this->storageLabelItems << this->manager->language->getFieldW("HUD", "STORAGE-ITEMS");
    }

    if (this->storageLabelSkills == nullptr)
    {
        this->storageLabelSkills = new sfe::RichText;
        this->storageLabelSkills->setFont(*font);
        this->storageLabelSkills->setPosition(position);
        this->storageLabelSkills->setCharacterSize(this->manager->fontSizeNormal);
        this->storageLabelSkills->clear();
        *this->storageLabelSkills << this->manager->language->getFieldW("HUD", "STORAGE-SKILLS");
    }

    if (this->storageLabelPassives == nullptr)
    {
        this->storageLabelPassives = new sfe::RichText;
        this->storageLabelPassives->setFont(*font);
        this->storageLabelPassives->setPosition(position);
        this->storageLabelPassives->setCharacterSize(this->manager->fontSizeNormal);
        this->storageLabelPassives->clear();
        *this->storageLabelPassives << this->manager->language->getFieldW("HUD", "STORAGE-PASSIVES");
    }

    if (this->storageLabelClose == nullptr)
    {
        this->storageLabelClose = new sfe::RichText;
        this->storageLabelClose->setFont(*font);
        this->storageLabelClose->setPosition(position);
        this->storageLabelClose->setCharacterSize(this->manager->fontSizeNormal);
        this->storageLabelClose->clear();
        *this->storageLabelClose << "[ " << this->manager->language->getFieldW("HUD", "STORAGE-CLOSE") << " ]";
    }

    if (this->abilityChargeBarBackground == nullptr)
    {
        this->abilityChargeBarBackground = new sf::RectangleShape(sf::Vector2f(128.f, 12.f));
        this->abilityChargeBarBackground->setFillColor(sf::Color(50, 50, 100, 50));
    }

    if (this->abilityChargeBarPower == nullptr)
    {
        this->abilityChargeBarPower = new sf::RectangleShape(sf::Vector2f(128.f, 12.f));
        this->abilityChargeBarPower->setFillColor(sf::Color(255, 0, 0, 150));
    }

    if (!this->cinematicHeader)
    {
        this->cinematicHeader = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->cinematicHeader->setFillColor(sf::Color(0, 0, 0, 255));
    }

    if (!this->cinematicFooter)
    {
        this->cinematicFooter = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->cinematicFooter->setFillColor(sf::Color(0, 0, 0, 255));
    }

    this->storageItems.clear();

    return true;
}
 
bool Hud::loadMerchant(sf::Vector2f position, sf::Font* font)
{
    if (this->merchantFrame == nullptr)
    {
        this->merchantFrame = new sf::RectangleShape(sf::Vector2f(430.f, 300.f));
        this->merchantFrame->setFillColor(sf::Color(200, 160, 120, 185));
        this->merchantFrame->setOutlineThickness(2.f);
        this->merchantFrame->setOutlineColor(sf::Color(50, 20, 30, 255));
    }

    if (this->merchantButtonArrowLeft == nullptr)
    {
        this->merchantButtonArrowLeft = new Model(this->manager);
        this->merchantButtonArrowLeft->load("interface/arrow-left", position);
    }

    if (this->merchantButtonArrowRight == nullptr)
    {
        this->merchantButtonArrowRight = new Model(this->manager);
        this->merchantButtonArrowRight->load("interface/arrow-right", position);
    }
        
    if (this->merchantButtonClose == nullptr)
    {
        this->merchantButtonClose = new Model(this->manager);
        this->merchantButtonClose->load("interface/close", position);
    }

    if (this->merchantLabelGold == nullptr)
    {
        this->merchantLabelGold = new sfe::RichText;
        this->merchantLabelGold->setFont(*font);
        this->merchantLabelGold->setPosition(position);
        this->merchantLabelGold->setCharacterSize(this->manager->fontSizeTiny);
        this->merchantLabelGold->clear();
    }

    if (this->merchantLabelPage == nullptr)
    {
        this->merchantLabelPage = new sfe::RichText;
        this->merchantLabelPage->setFont(*font);
        this->merchantLabelPage->setPosition(position);
        this->merchantLabelPage->setCharacterSize(this->manager->fontSizeTiny);
        this->merchantLabelPage->clear();
    }

    if (this->merchantItems.size() == 0)
        for (int index = 0; index < this->merchantPageLimit; index++)
        {
            MerchantItem* item = new MerchantItem();
            
            item->label = new sfe::RichText;
            item->label->setFont(*font);
            item->label->setPosition(position);
            item->label->setCharacterSize(this->manager->fontSizeSmall);
            item->label->clear();

            item->icon = new Model(this->manager);
            item->icon->load("interface/icon-model-circle", position);
            item->icon->sprite->setScale(0.5f, 0.5f);

            item->frame = new sf::RectangleShape(sf::Vector2f(64.f, 64.f));
            item->frame->setFillColor(sf::Color(120, 80, 60, 200));
            item->frame->setOutlineThickness(2.f);
            item->frame->setOutlineColor(sf::Color(50,20,30,255));

            this->merchantItems.push_back(item);

        }

    return true;
}

bool Hud::unload()
{
    this->unloadSkills();

    this->unloadPassives();

    this->clearInventory();

    this->itemIconSelected = nullptr;
    this->sellConfirmationPoint = nullptr;
    this->storageEnabled = false;

    if (this->itemIconCurrentFood != nullptr)
    {
        if (this->itemIconCurrentFood->icon != nullptr)
            delete this->itemIconCurrentFood->icon;
        delete this->itemIconCurrentFood;
        this->itemIconCurrentFood = nullptr;
    }

    for (auto& statusIcon : this->statusIcons)
        delete statusIcon;
    this->statusIcons.clear();

    for (auto& itemFrame : this->itemsFrame)
        delete itemFrame;
    this->itemsFrame.clear();

    for (auto& skillFrame : this->skillsFrame)
        delete skillFrame;
    this->skillsFrame.clear();

    for (auto& passiveFrame : this->passivesFrame)
        delete passiveFrame;
    this->passivesFrame.clear();

    for (auto& merchantItem : this->merchantItems)
        delete merchantItem;
    this->merchantItems.clear();

    for (auto& storageItem : this->storageItems)
        delete storageItem;
    this->storageItems.clear();

    for (auto& storageFrame : this->storageFrames)
        delete storageFrame;
    this->storageFrames.clear();

    return true;
}

bool Hud::load(Unit *owner, sf::Vector2f position, sf::Font *font, Language &language)
{
    this->owner = owner;
    this->loaded = true;
    this->font = font;
    this->merchant = nullptr;

    if (this->firstTime)
        return true;

    this->textCooldownTime = language.getField("HUD", "COOLDOWN-TIME");
    this->textCooldownSeconds = language.getField("HUD", "COOLDOWN-SECONDS");
    this->textEnergyCost = language.getField("HUD", "ENERGY-COST");
    this->textAbilityDisabled = language.getField("HUD", "ABILITY-DISABLED");
    this->textAbilitySilenced = language.getField("HUD", "ABILITY-SILENCED");
    this->textLevel = language.getFieldW("HUD", "LEVEL");
    this->textHealthPoint = language.getField("HUD", "HEALTH-MAX");
    this->textArmorPhysical = language.getField("HUD", "ARMOR-PHYSICAL-MIN");
    this->textArmorMagical = language.getField("HUD", "ARMOR-MAGICAL-MIN");
    this->textCheck = language.getField("HUD", "CHECK");
    this->textHP = language.getField("HUD", "HEALTH-POINT");
    this->textEP = language.getField("HUD", "ENERGY-POINT");
    this->textLV = language.getField("HUD", "LEVEL-POINT");

    this->unload();

    if (this->skillIconMovementAbility)
    {
        delete this->skillIconMovementAbility;
        this->skillIconMovementAbility = nullptr;
    }

    if (this->skillIconQuickCooldown)
    {
        delete this->skillIconQuickCooldown;
        this->skillIconQuickCooldown = nullptr;
    }

    this->itemIcons.clear();
    this->itemIconsWeaponSwapHint.clear();
    this->skillIcons.clear();
    this->passiveIcons.clear();
    this->statusIcons.clear();

    json jsonConstants = Json::loadFromFile("data/options/constants.json");

    this->hudDimension = sf::FloatRect(0.f, 0.f, jsonConstants["HUD"]["dimension"].value("x", 325.f), jsonConstants["HUD"]["dimension"].value("y", 180.f));

    this->layoutPosition.bag = sf::Vector2f(jsonConstants["HUD"]["bag"].value("x", 385.f), jsonConstants["HUD"]["bag"].value("y", 90.f));
    this->layoutPosition.gold = sf::Vector2f(jsonConstants["HUD"]["gold"].value("x", 0.f), jsonConstants["HUD"]["gold"].value("y", 100.f));
    this->layoutPosition.status = sf::Vector2f(jsonConstants["HUD"]["status"].value("x", 485.f), jsonConstants["HUD"]["status"].value("y", 30.f));
    this->layoutPosition.portrait = sf::Vector2f(jsonConstants["HUD"]["portrait"].value("x", 5.f), jsonConstants["HUD"]["portrait"].value("y", 75.f));
    this->layoutPosition.info = sf::Vector2f(jsonConstants["HUD"]["info"].value("x", 385.f), jsonConstants["HUD"]["info"].value("y", 39.f));
    this->layoutPosition.foodBar = sf::Vector2f(jsonConstants["HUD"]["foodBar"].value("x", 475.f), jsonConstants["HUD"]["foodBar"].value("y", 70.f));
    this->layoutPosition.skillTree = sf::Vector2f(jsonConstants["HUD"]["skillTree"].value("x", 475.f), jsonConstants["HUD"]["skillTree"].value("y", 135.f));
    this->layoutPosition.passiveTree = sf::Vector2f(jsonConstants["HUD"]["passiveTree"].value("x", 530.f), jsonConstants["HUD"]["passiveTree"].value("y", 135.f));
    this->layoutPosition.experienceBar = sf::Vector2f(jsonConstants["HUD"]["experienceBar"].value("x", 80.f), jsonConstants["HUD"]["experienceBar"].value("y", 15.f));
    this->layoutPosition.energyBar = sf::Vector2f(jsonConstants["HUD"]["energyBar"].value("x", 80.f), jsonConstants["HUD"]["energyBar"].value("y", 27.f));
    this->layoutPosition.healthBar = sf::Vector2f(jsonConstants["HUD"]["healthBar"].value("x", 80.f), jsonConstants["HUD"]["healthBar"].value("y", 39.f));
    this->layoutPosition.skill = sf::Vector2f(jsonConstants["HUD"]["skill"].value("x", 80.f), jsonConstants["HUD"]["skill"].value("y", 85.f));
    this->layoutPosition.passive = sf::Vector2f(jsonConstants["HUD"]["passive"].value("x", 80.f), jsonConstants["HUD"]["passive"].value("y", 135.f));
    this->layoutPosition.item = sf::Vector2f(jsonConstants["HUD"]["item"].value("x", 80.f), jsonConstants["HUD"]["item"].value("y", 185.f));
    this->layoutPosition.timer = sf::Vector2f(jsonConstants["HUD"]["timer"].value("x", 0.f), jsonConstants["HUD"]["timer"].value("y", 100.f));
    this->layoutPosition.quest = sf::Vector2f(jsonConstants["HUD"]["quest"].value("x", 0.f), jsonConstants["HUD"]["quest"].value("y", 100.f));
    this->layoutPosition.skillTreeInfo = sf::Vector2f(jsonConstants["HUD"]["skillTreeInfo"].value("x", 0.f), jsonConstants["HUD"]["skillTreeInfo"].value("y", 100.f));
    this->layoutPosition.minimap = sf::Vector2f(jsonConstants["HUD"]["minimap"].value("x", 500.f), jsonConstants["HUD"]["minimap"].value("y", 500.f));
    this->layoutPosition.movementAbility = sf::Vector2f(jsonConstants["HUD"]["movement-ability"].value("x", 1240.f), jsonConstants["HUD"]["movement-ability"].value("y", 90.f));
    this->layoutPosition.adrenalineIcon = sf::Vector2f(jsonConstants["HUD"]["adrenalineIcon"].value("x", 615.f), jsonConstants["HUD"]["adrenalineIcon"].value("y", 800.f));
    this->layoutPosition.adrenalineBar = sf::Vector2f(jsonConstants["HUD"]["adrenalineBar"].value("x", 615.f), jsonConstants["HUD"]["adrenalineBar"].value("y", 200.f));
    this->layoutPosition.helpIcon = sf::Vector2f(jsonConstants["HUD"]["helpIcon"].value("x", 0.f), jsonConstants["HUD"]["helpIcon"].value("y", 0.f));
    this->layoutPosition.weaponSwap = sf::Vector2f(jsonConstants["HUD"]["weapon-swap"].value("x", 0.f), jsonConstants["HUD"]["weapon-swap"].value("y", 0.f));

    this->layoutVisibility.bag = jsonConstants["HUD"]["bag"].value("visible", true);
    this->layoutVisibility.gold = jsonConstants["HUD"]["gold"].value("visible", true);
    this->layoutVisibility.status = jsonConstants["HUD"]["status"].value("visible", true);
    this->layoutVisibility.portrait = jsonConstants["HUD"]["portrait"].value("visible", true);
    this->layoutVisibility.info = jsonConstants["HUD"]["info"].value("visible", true);
    this->layoutVisibility.foodBar = jsonConstants["HUD"]["foodBar"].value("visible", true);
    this->layoutVisibility.skillTree = jsonConstants["HUD"]["skillTree"].value("visible", true);
    this->layoutVisibility.passiveTree = jsonConstants["HUD"]["passiveTree"].value("visible", true);
    this->layoutVisibility.experienceBar = jsonConstants["HUD"]["experienceBar"].value("visible", true);
    this->layoutVisibility.energyBar = jsonConstants["HUD"]["energyBar"].value("visible", true);
    this->layoutVisibility.healthBar = jsonConstants["HUD"]["healthBar"].value("visible", true);
    this->layoutVisibility.skill = jsonConstants["HUD"]["skill"].value("visible", true);
    this->layoutVisibility.passive = jsonConstants["HUD"]["passive"].value("visible", true);
    this->layoutVisibility.item = jsonConstants["HUD"]["item"].value("visible", true);
    this->layoutVisibility.tooltip = jsonConstants["HUD"]["tooltip"].value("visible", true);
    this->layoutVisibility.tooltipUnit = jsonConstants["HUD"]["tooltip"].value("unit", true);
    this->layoutVisibility.timer = jsonConstants["HUD"]["timer"].value("visible", true);
    this->layoutVisibility.minimap = jsonConstants["HUD"]["minimap"].value("visible", true);
    this->layoutVisibility.movementAbility = jsonConstants["HUD"]["movement-ability"].value("visible", true);

    this->layoutScale.bag = jsonConstants["HUD"]["bag"].value("scale", 1.0);
    this->layoutScale.gold = jsonConstants["HUD"]["gold"].value("scale", 1.0);
    this->layoutScale.status = jsonConstants["HUD"]["status"].value("scale", 1.0);
    this->layoutScale.portrait = jsonConstants["HUD"]["portrait"].value("scale", 1.0);
    this->layoutScale.info = jsonConstants["HUD"]["info"].value("scale", 1.0);
    this->layoutScale.foodBar = jsonConstants["HUD"]["foodBar"].value("scale", 1.0);
    this->layoutScale.skillTree = jsonConstants["HUD"]["skillTree"].value("scale", 1.0);
    this->layoutScale.passiveTree = jsonConstants["HUD"]["passiveTree"].value("scale", 1.0);
    this->layoutScale.experienceBar = jsonConstants["HUD"]["experienceBar"].value("scale", 1.0);
    this->layoutScale.energyBar = jsonConstants["HUD"]["energyBar"].value("scale", 1.0);
    this->layoutScale.healthBar = jsonConstants["HUD"]["healthBar"].value("scale", 1.0);
    this->layoutScale.skill = jsonConstants["HUD"]["skill"].value("scale", 1.0);
    this->layoutScale.passive = jsonConstants["HUD"]["passive"].value("scale", 1.0);
    this->layoutScale.item = jsonConstants["HUD"]["item"].value("scale", 1.0);
    this->layoutScale.minimap = jsonConstants["HUD"]["minimap"].value("scale", 1.0);
    this->layoutScale.movementAbility = jsonConstants["HUD"]["movement-ability"].value("scale", 1.0);

    if (this->labelTooltip == nullptr)
    {
        sfe::RichText* labelTooltip = new sfe::RichText;
        labelTooltip->setFont(*font);
        labelTooltip->setPosition(position);
        labelTooltip->setCharacterSize(this->manager->fontSizeTiny);
        this->labelTooltip = labelTooltip;
    }
    
    if (this->labelArmor == nullptr)
    {
        sf::Text* labelArmor = new sf::Text;
        labelArmor->setFont(*font);
        labelArmor->setPosition(position);
        labelArmor->setCharacterSize(this->manager->fontSizeTiny);
        this->labelArmor = labelArmor;
    }

    if (this->labelArmorMagical == nullptr)
    {
        sf::Text* labelArmorMagical = new sf::Text;
        labelArmorMagical->setFont(*font);
        labelArmorMagical->setPosition(position);
        labelArmorMagical->setCharacterSize(this->manager->fontSizeTiny);
        this->labelArmorMagical = labelArmorMagical;
    }

    if (this->labelMovementSpeed == nullptr)
    {
        sf::Text* labelMovementSpeed = new sf::Text;
        labelMovementSpeed->setFont(*font);
        labelMovementSpeed->setPosition(position);
        labelMovementSpeed->setCharacterSize(this->manager->fontSizeTiny);
        this->labelMovementSpeed = labelMovementSpeed;
    }

    if (this->labelHealthRegeneration == nullptr)
    {
        sf::Text* labelHealthRegeneration = new sf::Text;
        labelHealthRegeneration->setFont(*font);
        labelHealthRegeneration->setPosition(position);
        labelHealthRegeneration->setCharacterSize(this->manager->fontSizeTiny);
        this->labelHealthRegeneration = labelHealthRegeneration;
    }

    if (this->labelEnergyRegeneration == nullptr)
    {
        sf::Text* labelEnergyRegeneration = new sf::Text;
        labelEnergyRegeneration->setFont(*font);
        labelEnergyRegeneration->setPosition(position);
        labelEnergyRegeneration->setCharacterSize(this->manager->fontSizeTiny);
        this->labelEnergyRegeneration = labelEnergyRegeneration;
    }

    if (this->labelFood == nullptr)
    {
        sf::Text* labelFood = new sf::Text;
        labelFood->setFont(*font);
        labelFood->setPosition(position);
        labelFood->setCharacterSize(this->manager->fontSizeTiny);
        this->labelFood = labelFood;
    }

    if (this->labelAdrenalineValue == nullptr)
    {
        sf::Text* labelAdrenalineValue = new sf::Text;
        labelAdrenalineValue->setFont(*font);
        labelAdrenalineValue->setPosition(position);
        labelAdrenalineValue->setCharacterSize(this->manager->fontSizeTiny);
        labelAdrenalineValue->setColor(sf::Color(255,255,255,160));
        this->labelAdrenalineValue = labelAdrenalineValue;
    }  

    if (this->labelAdrenalineHotkey == nullptr)
    {
        sf::Text* labelAdrenalineHotkey = new sf::Text;
        labelAdrenalineHotkey->setFont(*font);
        labelAdrenalineHotkey->setPosition(position);
        labelAdrenalineHotkey->setCharacterSize(this->manager->fontSizeLarge);
        labelAdrenalineHotkey->setColor(sf::Color::Yellow);
        this->labelAdrenalineHotkey = labelAdrenalineHotkey;
    }

    if (this->labelWeaponSwapHotkey == nullptr)
    {
        sf::Text* labelWeaponSwapHotkey = new sf::Text;
        labelWeaponSwapHotkey->setFont(*font);
        labelWeaponSwapHotkey->setPosition(position);
        labelWeaponSwapHotkey->setCharacterSize(this->manager->fontSizeLarge);
        labelWeaponSwapHotkey->setColor(sf::Color::Yellow);
        this->labelWeaponSwapHotkey = labelWeaponSwapHotkey;
    }

    if (this->labelFoodHotkey == nullptr)
    {
        sf::Text* labelFoodHotkey = new sf::Text;
        labelFoodHotkey->setFont(*font);
        labelFoodHotkey->setPosition(position);
        labelFoodHotkey->setCharacterSize(this->manager->fontSizeLarge);
        labelFoodHotkey->setColor(sf::Color::Yellow);
        this->labelFoodHotkey = labelFoodHotkey;
    }

    if (this->labelInfo == nullptr)
    {
        sf::Text* labelInfo = new sf::Text;
        labelInfo->setFont(*font);
        labelInfo->setPosition(position);
        labelInfo->setCharacterSize(this->manager->fontSizeTiny);
        labelInfo->setString(this->textCheck);
        labelInfo->setFillColor(sf::Color::Yellow);
        this->labelInfo = labelInfo;
    }
    else
        this->labelInfo->setString(this->textCheck);

    if (this->labelHealth == nullptr)
    {
        sf::Text* labelHealth = new sf::Text;
        labelHealth->setFont(*font);
        labelHealth->setPosition(position);
        labelHealth->setCharacterSize(this->manager->fontSizeTiny);
        this->labelHealth = labelHealth;
    }

    if (this->labelEnergy == nullptr)
    {
        sf::Text* labelEnergy = new sf::Text;
        labelEnergy->setFont(*font);
        labelEnergy->setPosition(position);
        labelEnergy->setCharacterSize(this->manager->fontSizeTiny);
        this->labelEnergy = labelEnergy;
    }
    
    if (this->labelLevel == nullptr)
    {
        sf::Text* labelLevel = new sf::Text;
        labelLevel->setFont(*font);
        labelLevel->setPosition(position);
        labelLevel->setCharacterSize(this->manager->fontSizeTiny);
        this->labelLevel = labelLevel;
    }
    
    if (this->labelGold == nullptr)
    {
        sf::Text* labelGold = new sf::Text;
        labelGold->setFont(*font);
        labelGold->setPosition(position);
        labelGold->setCharacterSize(this->manager->fontSizeTiny);
        labelGold->setFillColor(sf::Color(255, 255, 0, 255));
        this->labelGold = labelGold;
    }

    if (this->labelMapQuest == nullptr)
    {
        sfe::RichText* labelMapQuest = new sfe::RichText;
        labelMapQuest->setFont(*font);
        labelMapQuest->setPosition(position);
        labelMapQuest->setCharacterSize(this->manager->fontSizeNormal);
        this->labelMapQuest = labelMapQuest;
    }

    if (this->labelSkillChooseInfo == nullptr)
    {
        sfe::RichText* labelSkillChooseInfo = new sfe::RichText;
        labelSkillChooseInfo->setFont(*font);
        labelSkillChooseInfo->setPosition(position);
        labelSkillChooseInfo->setCharacterSize(this->manager->fontSizeNormal);
        this->labelSkillChooseInfo = labelSkillChooseInfo;
    }

    if (this->labelUnitTip == nullptr)
    {
        this->labelUnitTip = new sfe::RichText;
        this->labelUnitTip->setFont(*font);
        this->labelUnitTip->setPosition(position);
        this->labelUnitTip->setCharacterSize(this->manager->fontSizeSmall);
        this->labelUnitTip->clear();
    }

    if (this->labelBoss == nullptr)
    {
        this->labelBoss = new sfe::RichText;
        this->labelBoss->setFont(*font);
        this->labelBoss->setPosition(position);
        this->labelBoss->setCharacterSize(this->manager->fontSizeVeryLarge);
        this->labelBoss->clear();
    }

    if (!this->labelItemTip)
    {
        sf::Text* labelItemTip = new sf::Text;
        labelItemTip->setFont(*font);
        labelItemTip->setPosition(position);
        labelItemTip->setCharacterSize(this->manager->fontSizeLarge);
        labelItemTip->setFillColor(sf::Color(255, 255, 255, 255));
        this->labelItemTip = labelItemTip;
    }
    
    if (this->labelFps == nullptr)
    {
        sf::Text* labelFps = new sf::Text;
        labelFps->setFont(*font);
        labelFps->setPosition(position);
        labelFps->setCharacterSize(this->manager->fontSizeTiny);
        labelFps->setFillColor(sf::Color(0, 255, 0, 255));
        this->labelFps = labelFps;
    }

    if (this->labelTimer == nullptr)
    {
        sf::Text* labelTimer = new sf::Text;
        labelTimer->setFont(*font);
        labelTimer->setPosition(position);
        labelTimer->setCharacterSize(this->manager->fontSizeTiny);
        labelTimer->setFillColor(sf::Color(255, 255, 255, 255));
        this->labelTimer = labelTimer;
    }
    
    if (this->labelMessage == nullptr)
    {
        this->labelMessage = new sfe::RichText;
        this->labelMessage->setFont(*font);
        this->labelMessage->setPosition(position);
        this->labelMessage->setCharacterSize(this->manager->fontSizeTiny);
    }

    if (this->labelMapCaption == nullptr)
    {
        this->labelMapCaption = new sf::Text;
        this->labelMapCaption->setFont(*font);
        this->labelMapCaption->setPosition(position);
        this->labelMapCaption->setCharacterSize(this->manager->fontSizeMenuNormal);
    }

    if (!this->gLabelInteract)
    {
        this->gLabelInteract = new GameLabel;
        this->gLabelInteract->label = new sfe::RichText;
        this->gLabelInteract->label->setFont(*font);
        this->gLabelInteract->label->setPosition(position);
        this->gLabelInteract->label->setCharacterSize(this->manager->fontSizeMenuNormal);
        this->gLabelInteract->label->clear();
    }

    if (!this->gLabelStorageHotkey)
    {
        this->gLabelStorageHotkey = new GameLabel;
        this->gLabelStorageHotkey->label = new sfe::RichText;
        this->gLabelStorageHotkey->label->setFont(*font);
        this->gLabelStorageHotkey->label->setPosition(position);
        this->gLabelStorageHotkey->label->setCharacterSize(this->manager->fontSizeLarge);
        this->gLabelStorageHotkey->label->clear();
        this->gLabelStorageHotkey->shapeBackground = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->gLabelStorageHotkey->shapeBackground->setFillColor(sf::Color(100, 100, 100, 100));
        this->gLabelStorageHotkey->active = true;
    }

    if (!this->gLabelSkillTreeBranch)
    {
        this->gLabelSkillTreeBranch = new GameLabel;
        this->gLabelSkillTreeBranch->label = new sfe::RichText;
        this->gLabelSkillTreeBranch->label->setFont(*font);
        this->gLabelSkillTreeBranch->label->setPosition(position);
        this->gLabelSkillTreeBranch->label->setCharacterSize(this->manager->fontSizeLarge);
        this->gLabelSkillTreeBranch->label->clear();
        this->gLabelSkillTreeBranch->shapeBackground = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->gLabelSkillTreeBranch->shapeBackground->setFillColor(sf::Color(100, 100, 100, 100));
        this->gLabelSkillTreeBranch->active = true;
    }

    if (!this->gLabelPassiveTreeBranch)
    {
        this->gLabelPassiveTreeBranch = new GameLabel;
        this->gLabelPassiveTreeBranch->label = new sfe::RichText;
        this->gLabelPassiveTreeBranch->label->setFont(*font);
        this->gLabelPassiveTreeBranch->label->setPosition(position);
        this->gLabelPassiveTreeBranch->label->setCharacterSize(this->manager->fontSizeLarge);
        this->gLabelPassiveTreeBranch->label->clear();
        this->gLabelPassiveTreeBranch->shapeBackground = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->gLabelPassiveTreeBranch->shapeBackground->setFillColor(sf::Color(100, 100, 100, 100));
        this->gLabelPassiveTreeBranch->active = true;
    }

    if (!this->gLabelHelp)
    {
        this->gLabelHelp = new GameLabel;
        this->gLabelHelp->label = new sfe::RichText;
        this->gLabelHelp->label->setFont(*font);
        this->gLabelHelp->label->setPosition(position);
        this->gLabelHelp->label->setCharacterSize(this->manager->fontSizeLarge);
        this->gLabelHelp->label->clear();
        this->gLabelHelp->shapeBackground = new sf::RectangleShape(sf::Vector2f(0.f, 0.f));
        this->gLabelHelp->shapeBackground->setFillColor(sf::Color(100, 100, 100, 100));
        this->gLabelHelp->active = true;
    }
    
    if (this->tooltip == nullptr)
    {
        this->tooltip = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltip->setFillColor(sf::Color(0, 0, 0, 200));
    }

    if (this->tooltipSkillTree == nullptr)
    {
        this->tooltipSkillTree = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltipSkillTree->setFillColor(sf::Color(0, 0, 0, 150));
    }

    if (this->tooltipSkillTreeChoose == nullptr)
    {
        this->tooltipSkillTreeChoose = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltipSkillTreeChoose->setFillColor(sf::Color(0, 0, 0, 100));
    }

    if (this->tooltipAdrenalineHotkey == nullptr)
    {
        this->tooltipAdrenalineHotkey = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltipAdrenalineHotkey->setFillColor(sf::Color(0, 0, 0, 100));
    }

    if (this->tooltipWeaponSwapHotkey == nullptr)
    {
        this->tooltipWeaponSwapHotkey = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltipWeaponSwapHotkey->setFillColor(sf::Color(0, 0, 0, 100));
    }

    if (this->tooltipFoodHotkey == nullptr)
    {
        this->tooltipFoodHotkey = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->tooltipFoodHotkey->setFillColor(sf::Color(0, 0, 0, 100));
    }

    if (this->messageTooltip == nullptr)
    {
        this->messageTooltip = new sf::RectangleShape(sf::Vector2f(100.f, 10.f));
        this->messageTooltip->setFillColor(sf::Color(255, 185, 100, 150));
    }

    if (this->tooltipMapCaption == nullptr)
    {
        this->tooltipMapCaption = new sf::RectangleShape(sf::Vector2f(100.f, 10.f));
        this->tooltipMapCaption->setFillColor(sf::Color(100, 100, 100, 150));
    }

    if (this->tooltipMapQuest == nullptr)
    {
        this->tooltipMapQuest = new sf::RectangleShape(sf::Vector2f(100.f, 10.f));
        this->tooltipMapQuest->setFillColor(sf::Color(50, 50, 50, 200));
    }

    if (this->tooltipSkillChooseInfo == nullptr)
    {
        this->tooltipSkillChooseInfo = new sf::RectangleShape(sf::Vector2f(100.f, 10.f));
        this->tooltipSkillChooseInfo->setFillColor(sf::Color(50, 50, 50, 200));
    }

    if (this->unitTip == nullptr)
    {
        this->unitTip = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->unitTip->setFillColor(sf::Color(0, 0, 0, 180));
    }  

    if (this->itemTip == nullptr)
    {
        this->itemTip = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->itemTip->setFillColor(sf::Color(100, 100, 100, 150));
    }

    if (this->infoFrame == nullptr)
    {
        this->infoFrame = new sf::RectangleShape(sf::Vector2f(10.f, 10.f));
        this->infoFrame->setFillColor(sf::Color(0, 0, 0, 200));
    }

    if (this->infoFramePermanent == nullptr)
    {
        this->infoFramePermanent = new sf::RectangleShape(sf::Vector2f(200.f, 38.f));
        this->infoFramePermanent->setFillColor(sf::Color(100, 100, 100, 100));
    }

    if (this->unitIcon)
        delete this->unitIcon;

    Model* unitIcon = new Model(this->manager);
    this->unitIcon = unitIcon;
    this->unitIcon->load(this->owner->icon, position);
    this->unitIcon->sprite->scale(this->layoutScale.portrait, this->layoutScale.portrait);
    
    if (this->healthBar == nullptr)
    {
        this->healthBar = new SourceBar(this->manager, sf::Vector2f(200.f, 10.f), sf::Color(0, 150, 0, 255), sf::Color(200, 200, 255, 255));
        this->healthBar->barDelay->setFillColor(sf::Color(255, 0, 0, 255));
        this->healthBar->barBackground->setFillColor(sf::Color(100, 100, 100, 255));
    }     

    if (this->energyBar == nullptr)
    {
        this->energyBar = new SourceBar(this->manager, sf::Vector2f(200.f, 10.f), sf::Color(0, 75, 255, 255));
        this->energyBar->barDelay->setFillColor(sf::Color(255, 255, 0, 255));
        this->energyBar->barBackground->setFillColor(sf::Color(100, 100, 100, 255));
    }     

    if (this->experienceBar == nullptr)
    {
        this->experienceBar = new SourceBar(this->manager, sf::Vector2f(100.f, 10.f), sf::Color(200, 50, 255, 255));
        this->experienceBar->barBackground->setFillColor(sf::Color(100, 100, 100, 255));
        this->experienceBar->barDelay->setFillColor(sf::Color(100, 25, 150, 255));
        this->experienceBar->delay = true;
        this->experienceBar->setTransparency(0);
        this->experienceBar->transparencyTimeMax = 4.f;
    }

    if (this->adrenalineBar == nullptr)
    {
        this->adrenalineBar = new SourceBar(this->manager, sf::Vector2f(100.f, 10.f), sf::Color(200, 50, 50, 255));
        this->adrenalineBar->barBackground->setFillColor(sf::Color(100, 100, 100, 255));
        this->adrenalineBar->delay = false;
        this->adrenalineBar->setTransparency(0);
        this->adrenalineBar->transparencyTimeMax = 2.f;
    }

    if (this->foodBar == nullptr)
    {
        this->foodBar = new SourceBar(this->manager, sf::Vector2f(50.f, 10.f), sf::Color(200, 125, 0, 255));
        this->foodBar->barBackground->setFillColor(sf::Color(100, 100, 100, 255));
        this->foodBar->delay = false;
    }

    if (this->bossBar == nullptr)
    {
        this->bossBar = new SourceBar(this->manager, sf::Vector2f(400.f, 25.f), sf::Color(255, 150, 0, 160), sf::Color(200, 200, 255, 255));
        this->bossBar->barDelay->setFillColor(sf::Color(255, 0, 0, 255));
        this->bossBar->barBackground->setFillColor(sf::Color(this->bossBar->barBackground->getFillColor().r, 
                                                             this->bossBar->barBackground->getFillColor().g, 
                                                             this->bossBar->barBackground->getFillColor().b, 160));
    }  
            
    if (this->goldIcon == nullptr)
    {
        Model* goldIcon = new Model(this->manager);
        this->goldIcon = goldIcon;
        this->goldIcon->load("special/gold-coin", position);
        this->goldIcon->sprite->scale(this->layoutScale.gold, this->layoutScale.gold);
    } 

    if (!this->armorMagicalIcon)
    {
        this->armorMagicalIcon = new Model(this->manager);;
        this->armorMagicalIcon->load("interface/armor-magical", position);
        this->armorMagicalIcon->sprite->scale(this->layoutScale.info, this->layoutScale.info);
    }

    if (!this->armorPhysicalIcon)
    {
        this->armorPhysicalIcon = new Model(this->manager);;
        this->armorPhysicalIcon->load("interface/armor-physical", position);
        this->armorPhysicalIcon->sprite->scale(this->layoutScale.info, this->layoutScale.info);
    }

    if (!this->movementSpeedIcon)
    {
        this->movementSpeedIcon = new Model(this->manager);;
        this->movementSpeedIcon->load("interface/movement-speed", position);
        this->movementSpeedIcon->sprite->scale(this->layoutScale.info, this->layoutScale.info);
    }

    if (!this->healthRegenerationIcon)
    {
        this->healthRegenerationIcon = new Model(this->manager);;
        this->healthRegenerationIcon->load("interface/health-regeneration", position);
        this->healthRegenerationIcon->sprite->scale(this->layoutScale.info, this->layoutScale.info);
    }

    if (!this->energyRegenerationIcon)
    {
        this->energyRegenerationIcon = new Model(this->manager);;
        this->energyRegenerationIcon->load("interface/energy-regeneration", position);
        this->energyRegenerationIcon->sprite->scale(this->layoutScale.info, this->layoutScale.info);
    }

    this->loadSkills(position);
    this->loadPassives(position);

    for (auto& itemFrame : this->itemsFrame)
        delete itemFrame;
    this->itemsFrame.clear();

    for (int count = 0; count < std::stoi(constant::getField(manager->constantList, "INVENTORY-ITEMS-LIMIT")); count++)
    {
        sf::CircleShape *circle = new sf::CircleShape(16.f);
        circle->setFillColor(this->colorFrameDefault);
        this->itemsFrame.push_back(circle);
    }

    for (auto& skillFrame : this->skillsFrame)
        delete skillFrame;
    this->skillsFrame.clear();

    for (int count = 0; count < std::stoi(constant::getField(manager->constantList, "ABILITIES-LIMIT")) + 1; count++)
    {
        sf::RectangleShape* rectangle = new sf::RectangleShape(sf::Vector2f(32.f, 32.f));
        rectangle->setFillColor(this->colorFrameDefault);
        this->skillsFrame.push_back(rectangle);
    }

    for (auto& passiveFrame : this->passivesFrame)
        delete passiveFrame;
    this->passivesFrame.clear();

    for (int count = 0; count < std::stoi(constant::getField(manager->constantList, "PASSIVES-LIMIT")); count++)
    {
        sf::RectangleShape* rectangle = new sf::RectangleShape(sf::Vector2f(32.f, 32.f));
        rectangle->setFillColor(this->colorFrameDefault);
        this->passivesFrame.push_back(rectangle);
    }

    this->loadMerchant(position, font);
    this->loadStorage(position, font);

    this->firstTime = true;
    this->checkSkillTree();
    this->createSkillTreeBranch();
    this->createPassiveTreeBranch();

    jsonConstants.clear();

    this->manager->clientFreezeClick = false;

    for (auto& merchantIndex : this->manager->merchants)
        merchantIndex->angle = MathLib::getAngle(merchantIndex->model->getPosition(PositionRegion::prDefault), this->manager->hud->owner->model->getPosition(PositionRegion::prDefault));
    
    return true;
}

bool Hud::unloadPassives()
{
    for (auto& passiveIcon : this->passiveIcons)
        delete passiveIcon;
    this->passiveIcons.clear();

    return true;
}

bool Hud::unloadSkills()
{
    if (this->skillIconMovementAbility)
    {
        delete this->skillIconMovementAbility;
        this->skillIconMovementAbility = nullptr;
    }

    if (this->skillIconQuickCooldown)
    {
        delete this->skillIconQuickCooldown;
        this->skillIconQuickCooldown = nullptr;
    }

    for (auto& skillIcon : this->skillIcons)
        delete skillIcon;
    this->skillIcons.clear();

    return true;
}

bool Hud::loadPassives(sf::Vector2f position)
{
    this->unloadPassives();

    for (auto& passive : this->owner->passives)
    {
        if (passive->hidden) continue;

        SkillIcon* skillIcon = new SkillIcon;
        skillIcon->hotkey = passive->getId();
        skillIcon->caption = passive->caption;
        skillIcon->description = this->descriptionLoader(nullptr, nullptr, passive);
        skillIcon->cooldown = TextLib::floatToString(passive->cooldownMax, 2);
        skillIcon->energyCost = 0.f;

        Model* icon = new Model(this->manager);
        icon->load(passive->icon, position);
        icon->sprite->scale(this->layoutScale.passive, this->layoutScale.passive);

        Model* iconCooldown = new Model(this->manager);
        iconCooldown->load("interface/cooldown", position);
        iconCooldown->sprite->scale(this->layoutScale.skill, this->layoutScale.skill);
        iconCooldown->colorChangeTrigger(sf::Color(iconCooldown->sprite->getColor().r,
                                                 iconCooldown->sprite->getColor().g,
                                                 iconCooldown->sprite->getColor().b,
                                                 196.f));
        sf::Text* labelCooldown = new sf::Text;
        labelCooldown->setFont(*font);
        labelCooldown->setPosition(position);
        labelCooldown->setCharacterSize(this->manager->fontSizeVeryTiny);

        skillIcon->icon = icon;
        skillIcon->iconCooldown = iconCooldown;
        skillIcon->labelCooldown = labelCooldown;
        skillIcon->passive = passive;

        this->passiveIcons.push_back(skillIcon);
    }

    return true;
}

bool Hud::loadSkills(sf::Vector2f position)
{
    this->unloadSkills();

    for (auto& ability : this->owner->abilities)
    {
        SkillIcon* skillIcon = new SkillIcon;
        skillIcon->hotkey = ability->hotkey;
        skillIcon->caption = ability->caption;
        skillIcon->description = this->descriptionLoader(ability, nullptr);
        skillIcon->cooldown = TextLib::floatToString(ability->cooldownMax, 2);
        skillIcon->energyCost = boost::lexical_cast<std::string>(ability->energyCost);

        Model* icon = new Model(this->manager);
        icon->load(ability->icon, position);
        icon->sprite->scale(this->layoutScale.skill, this->layoutScale.skill);

        Model* iconCooldown = new Model(this->manager);
        iconCooldown->load("interface/cooldown", position);
        iconCooldown->sprite->scale(this->layoutScale.skill, this->layoutScale.skill);
        iconCooldown->colorChangeTrigger(sf::Color(iconCooldown->sprite->getColor().r,
            iconCooldown->sprite->getColor().g,
            iconCooldown->sprite->getColor().b,
            196.f));
        sf::Text* labelCooldown = new sf::Text;
        labelCooldown->setFont(*this->font);
        labelCooldown->setPosition(position);
        labelCooldown->setCharacterSize(this->manager->fontSizeTiny);

        skillIcon->icon = icon;
        skillIcon->iconCooldown = iconCooldown;
        skillIcon->labelCooldown = labelCooldown;
        skillIcon->ability = ability;

        this->skillIcons.push_back(skillIcon);
    }

    if (this->owner->movementAbility)
    {
        SkillIcon* skillIcon = new SkillIcon;
        skillIcon->hotkey = this->owner->movementAbility->hotkey;
        skillIcon->caption = this->owner->movementAbility->caption;
        skillIcon->description = this->descriptionLoader(this->owner->movementAbility, nullptr);
        skillIcon->cooldown = TextLib::floatToString(this->owner->movementAbility->cooldownMax, 2);
        skillIcon->energyCost = boost::lexical_cast<std::string>(this->owner->movementAbility->energyCost);

        Model* icon = new Model(this->manager);
        icon->load(this->owner->movementAbility->icon, position);
        icon->sprite->scale(this->layoutScale.movementAbility, this->layoutScale.movementAbility);

        Model* iconCooldown = new Model(this->manager);
        iconCooldown->load("interface/cooldown", position);
        iconCooldown->sprite->scale(this->layoutScale.movementAbility, this->layoutScale.movementAbility);
        iconCooldown->colorChangeTrigger(sf::Color(iconCooldown->sprite->getColor().r,
            iconCooldown->sprite->getColor().g,
            iconCooldown->sprite->getColor().b,
            196.f));
        sf::Text* labelCooldown = new sf::Text;
        labelCooldown->setFont(*this->font);
        labelCooldown->setPosition(position);
        labelCooldown->setCharacterSize(this->manager->fontSizeTiny);

        skillIcon->icon = icon;
        skillIcon->iconCooldown = iconCooldown;
        skillIcon->labelCooldown = labelCooldown;
        skillIcon->ability = this->owner->movementAbility;
        this->skillIconMovementAbility = skillIcon;
    }

    return true;
}

bool Hud::addSkillIconQuickCooldown(SkillIcon* skillIconTarget)
{
    if (!this->skillIconQuickCooldown || this->skillIconQuickCooldown->ability != skillIconTarget->ability)
    {
        delete this->skillIconQuickCooldown;
        this->skillIconQuickCooldown = nullptr;

        SkillIcon* skillIcon = new SkillIcon;
        skillIcon->hotkey = skillIconTarget->hotkey;
        skillIcon->caption = skillIconTarget->caption;
        skillIcon->description = "";
        skillIcon->cooldown = skillIconTarget->cooldown;
        skillIcon->energyCost = skillIconTarget->energyCost;

        Model* icon = new Model(this->manager);
        icon->load(skillIconTarget->ability->icon, sf::Vector2f(0.f, 0.f));
        icon->sprite->scale(this->layoutScale.skill, this->layoutScale.skill);

        Model* iconCooldown = new Model(this->manager);
        iconCooldown->load("interface/cooldown", sf::Vector2f(0.f, 0.f));
        iconCooldown->sprite->scale(this->layoutScale.skill, this->layoutScale.skill);
        iconCooldown->colorChangeTrigger(sf::Color(iconCooldown->sprite->getColor().r,
                                                   iconCooldown->sprite->getColor().g,
                                                   iconCooldown->sprite->getColor().b,
                                                   196.f));
        sf::Text* labelCooldown = new sf::Text;
        labelCooldown->setFont(*this->font);
        labelCooldown->setPosition(sf::Vector2f(0.f, 0.f));
        labelCooldown->setCharacterSize(this->manager->fontSizeTiny);

        skillIcon->icon = icon;
        skillIcon->iconCooldown = iconCooldown;
        skillIcon->labelCooldown = labelCooldown;
        skillIcon->ability = skillIconTarget->ability;

        this->skillIconQuickCooldownAlpha = 255;
        this->skillIconQuickCooldown = skillIcon;
    } 

    return true;
}

bool Hud::setQuickCooldown(Ability* ability)
{
    for (auto& skillIconIndex : this->skillIcons)
        if (skillIconIndex->ability == ability )
        {
            this->addSkillIconQuickCooldown(skillIconIndex);

            return true;
            break;
        }

    return false;
}

bool Hud::updateQuickCooldown(float timer)
{
    if (!this->skillIconQuickCooldown || this->skillIconQuickCooldownAlpha <= 0 || this->skillIconQuickCooldown->ability->cooldownTime >= (this->skillIconQuickCooldown->ability->cooldownMax + this->skillIconQuickCooldown->ability->cooldownMaxBonus))
    {
        delete this->skillIconQuickCooldown;
        this->skillIconQuickCooldown = nullptr;
        return false;
    }

    float statusPercentValue = 0.f;
    std::string statusAnimation = "";

    sf::Vector2f positionIcon = sf::Vector2f(this->owner->model->getPosition(PositionRegion::prCenter).x - 16.f, this->owner->model->getPosition(PositionRegion::prCenter).y - 72.f);

    this->skillIconQuickCooldown->icon->playAnimation("stand", 0.f, timer);
    this->skillIconQuickCooldown->icon->sprite->setPosition(positionIcon);

    if (this->skillIconQuickCooldown->ability->cooldownMax + this->skillIconQuickCooldown->ability->cooldownMaxBonus >= 0.f)
        statusPercentValue = 1 - (this->skillIconQuickCooldown->ability->cooldownTime / (this->skillIconQuickCooldown->ability->cooldownMax + this->skillIconQuickCooldown->ability->cooldownMaxBonus));
    else
        statusPercentValue = 0.f;
    statusAnimation = "stand" + this->temporaryCalculatePercentual(statusPercentValue);

    float cooldownTime = this->skillIconQuickCooldown->ability->cooldownMax + this->skillIconQuickCooldown->ability->cooldownMaxBonus - this->skillIconQuickCooldown->ability->cooldownTime;
    float cooldownScale = 0.f;

    int precision = 0;
    if (cooldownTime < 5.f)
    {
        precision = 1;
        cooldownScale = 0.35f;
    }
    else
    {
        precision = 0;
        if (cooldownTime < 10.f)
            cooldownScale = 0.8f;
        else if (cooldownTime > 99.9f)
            cooldownScale = 0.30f;
        else
            cooldownScale = 0.5f;
    }

    std::string cooldownText = TextLib::floatToString(cooldownTime, precision);

    if (cooldownTime > 0.f)
        this->skillIconQuickCooldown->labelCooldown->setString(cooldownText);
    else
        this->skillIconQuickCooldown->labelCooldown->setString("");

    this->skillIconQuickCooldown->labelCooldown->setPosition(
        this->skillIconQuickCooldown->icon->sprite->getPosition().x +
        this->skillIconQuickCooldown->icon->currentAnimation->centerPosition.x * this->skillIconQuickCooldown->icon->sprite->getScale().x * cooldownScale,
        this->skillIconQuickCooldown->icon->sprite->getPosition().y +
        (this->skillIconQuickCooldown->icon->currentAnimation->centerPosition.y * this->skillIconQuickCooldown->icon->sprite->getScale().y) / 2.f);

    this->skillIconQuickCooldown->iconCooldown->playAnimation(statusAnimation, 0.f, timer);
    this->skillIconQuickCooldown->iconCooldown->sprite->setPosition(positionIcon);

    this->skillIconQuickCooldownAlpha = this->skillIconQuickCooldownAlpha - 6 > 0 ? this->skillIconQuickCooldownAlpha - 6 : 0;

    this->skillIconQuickCooldown->icon->sprite->setColor(sf::Color(255, 255, 255, this->skillIconQuickCooldownAlpha));
    this->skillIconQuickCooldown->iconCooldown->sprite->setColor(sf::Color(255, 255, 255, this->skillIconQuickCooldownAlpha));

    return true;
}

bool Hud::removeQuickCooldown()
{
    delete this->skillIconQuickCooldown;
    this->skillIconQuickCooldown = nullptr;

    return true;
}

bool Hud::checkWeaponSwapHint()
{
    std::vector<ItemIcon*> items = {};
    
    for (auto& itemIndex : this->itemIcons)
        if (itemIndex->item->weapons.size() > 0)
        {
            items.emplace_back(itemIndex);
            if (items.size() >= 2)
                break;
        }

    for (auto& itemIndex : this->itemIconsWeaponSwapHint)
    {
        if (itemIndex->icon != nullptr)
            delete itemIndex->icon;
        delete itemIndex;
    }
    this->itemIconsWeaponSwapHint.clear();

    if (items.size() < 2)
        return false;

    for (auto& itemIconIndex : items)
    {
        ItemIcon *itemIcon = new ItemIcon;
        itemIcon->item = itemIconIndex->item;

        Model *icon = new Model(this->manager);
        icon->load(itemIconIndex->item->icon, sf::Vector2f(0.f, 0.f));
        icon->sprite->scale(this->layoutScale.item, this->layoutScale.item);

        itemIcon->icon = icon;

        itemIcon->iconCooldown = nullptr;
        itemIcon->labelCooldown = nullptr;

        this->itemIconsWeaponSwapHint.push_back(itemIcon);
    }

    return true;
}
bool Hud::updateWeaponSwap(float timer, sf::Vector2f position)
{
    if (this->itemIconsWeaponSwapHint.size() < 2)
        return false;
    
    int index = 0;

    for (auto& itemIcon : this->itemIconsWeaponSwapHint)
    {
        itemIcon->icon->playAnimation("stand", 0.f, timer);
        itemIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.weaponSwap.x + (index > 0 ? 106.f : 42.f), position.y - this->layoutPosition.weaponSwap.y + (index == 0 ? 32.f : 0.f)));

        index++;
    }

    this->weaponSwapArrow->playAnimation("stand", 0.f, timer);
    this->weaponSwapArrow->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.weaponSwap.x + 74.f, position.y - this->layoutPosition.weaponSwap.y));

    this->labelWeaponSwapHotkey->setPosition(sf::Vector2f(position.x + this->layoutPosition.weaponSwap.x + 82.f, position.y - this->layoutPosition.weaponSwap.y + 24.f));
    this->labelWeaponSwapHotkey->setString(this->owner->player->control->getHotkeyChar(85));

    this->tooltipWeaponSwapHotkey->setSize(sf::Vector2f(this->labelWeaponSwapHotkey->getGlobalBounds().width + 2.f, this->labelWeaponSwapHotkey->getGlobalBounds().height + 2.f));
    this->tooltipWeaponSwapHotkey->setPosition(sf::Vector2f(this->labelWeaponSwapHotkey->getGlobalBounds().left - 1.f,
                                                            this->labelWeaponSwapHotkey->getGlobalBounds().top - 1.f));

    return true;
}

bool Hud::checkCurrentFood()
{
    Item* itemSelected = nullptr;

    for (auto& item : this->owner->inventory->items)
        if (item->potionType == "food" && item->ability)
        {
            if (!itemSelected)
                itemSelected = item;
            else if (itemSelected->priority > item->priority)
                itemSelected = item;
        }

    if (!itemSelected)
        for (auto& item : this->owner->player->storage->listItems)
            if ((item->potionType == "food") && item->useAbility)
            {
                itemSelected = item;
                break;
            }

    if (this->itemIconCurrentFood != nullptr)
    {
        if (this->itemIconCurrentFood->icon != nullptr)
            delete this->itemIconCurrentFood->icon;
        delete this->itemIconCurrentFood;
    }
    this->itemIconCurrentFood = nullptr;

    if (!itemSelected)
        return false;


    this->itemIconCurrentFood = new ItemIcon;
    this->itemIconCurrentFood->item = nullptr;

    this->itemIconCurrentFood->icon = new Model(this->manager);
    this->itemIconCurrentFood->icon->load(itemSelected->icon, sf::Vector2f(0.f, 0.f));
    this->itemIconCurrentFood->icon->sprite->scale(this->layoutScale.item, this->layoutScale.item);

    this->itemIconCurrentFood->iconCooldown = nullptr;
    this->itemIconCurrentFood->labelCooldown = nullptr;

    return true;
}

bool Hud::updateCurrentFood(float timer, sf::Vector2f position)
{
    if (!this->itemIconCurrentFood || this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    this->itemIconCurrentFood->icon->playAnimation("stand", 0.f, timer);
    this->itemIconCurrentFood->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.weaponSwap.x + 8.f, position.y - this->layoutPosition.weaponSwap.y));

    this->labelFoodHotkey->setPosition(sf::Vector2f(position.x + this->layoutPosition.weaponSwap.x + 16.f, position.y - this->layoutPosition.weaponSwap.y + 24.f));
    this->labelFoodHotkey->setString(this->owner->player->control->getHotkeyChar(88));

    this->tooltipFoodHotkey->setSize(sf::Vector2f(this->labelFoodHotkey->getGlobalBounds().width + 2.f, this->labelFoodHotkey->getGlobalBounds().height + 2.f));
    this->tooltipFoodHotkey->setPosition(sf::Vector2f(this->labelFoodHotkey->getGlobalBounds().left - 1.f,
                                                      this->labelFoodHotkey->getGlobalBounds().top - 1.f));

    return true;
}

bool Hud::updateInventory(float timer, sf::Vector2f position)
{

    int index = 0;
    float statusPercentValue = 0.f;
    std::string statusAnimation = "";

    std::list<ItemIcon*> listItemIcon;
    listItemIcon.clear();

    this->updateQuickCooldown(timer);
    this->updateWeaponSwap(timer, position);
    this->updateCurrentFood(timer, position);

    for (auto& itemFrame : this->itemsFrame)
    {
        itemFrame->setPosition(sf::Vector2f(position.x + this->layoutPosition.item.x +
                                           (index * (4.f + (itemFrame->getGlobalBounds().width))),
                                            position.y - this->layoutPosition.item.y));
        index++;
    }
        
    index = 0;
    this->showAdrenalineIcon = false;
    for (auto &itemIcon : this->itemIcons)
    {
        bool itemFound = false;
        for (auto &item : this->owner->inventory->items)
            if (!itemFound && itemIcon->item->getId() == item->getId())
                itemFound = true;

        if (itemFound)
        {
            itemIcon->icon->playAnimation("stand", 0.f, timer);
            itemIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.item.x +
                                                            (index * (4.f + (itemIcon->icon->sprite->getTexture()->getSize().x *
                                                                             itemIcon->icon->sprite->getScale().x))),
                                                             position.y - this->layoutPosition.item.y));
            if (itemIcon->item->useAbility &&
                itemIcon->item->ability != nullptr &&
                itemIcon->labelCooldown != nullptr &&
                itemIcon->iconCooldown != nullptr)
            {

                if (itemIcon->item->ability->cooldownMax + itemIcon->item->ability->cooldownMaxBonus >= 0.f)
                    statusPercentValue = 1 - (itemIcon->item->ability->cooldownTime / (itemIcon->item->ability->cooldownMax +
                                                                                       itemIcon->item->ability->cooldownMaxBonus));
                else
                    statusPercentValue = 0.f;

                statusAnimation = "stand" + temporaryCalculatePercentual(statusPercentValue);

                float cooldownTime = itemIcon->item->ability->cooldownMax +
                                     itemIcon->item->ability->cooldownMaxBonus - itemIcon->item->ability->cooldownTime;
                float cooldownScale = 0.f;

                int precision = 0;

                if (cooldownTime < 5.f)
                {
                    precision = 1;
                    cooldownScale = 0.35f;
                }
                else
                {
                    precision = 0;
                    if (cooldownTime < 10.f)
                        cooldownScale = 0.8f;
                    else if (cooldownTime > 99.9f)
                        cooldownScale = 0.30f;
                    else
                        cooldownScale = 0.5f;
                }

                std::string cooldownText = TextLib::floatToString(cooldownTime, precision);

                bool abilityAvaiable = true;
                if (itemIcon->item->ability)
                    abilityAvaiable = itemIcon->item->ability->available;
           
                if (!abilityAvaiable || this->owner->disabled || (this->owner->chargingAbility && this->owner->chargingAbility != itemIcon->item->ability))
                    itemIcon->icon->colorChangeTrigger(sf::Color(125.f, 100.f, 100.f));
                else if (cooldownTime > 0.f)
                {
                    itemIcon->icon->colorChangeTrigger(sf::Color(32.f, 32.f, 255.f));
                    itemIcon->labelCooldown->setString(cooldownText);
                }
                else if (itemIcon->item->adrenalineCost > 0 && itemIcon->item->adrenalineCost <= itemIcon->item->adrenalineValue)
                {
                    if (!this->showAdrenalineAbilityReady && itemIcon == this->itemIcons.front())
                    {
                        this->showAdrenalineAbilityReady = true;
                        this->manager->playSound("hud/special-ability-ready");

                        this->owner->model->generateParticles(PositionRegion::prCenter,
                                                           false,
                                                           sf::Color(255, 100, 100, 50),
                                                           8,
                                                           3.f,
                                                           80.f);

                        FloatingText *floatingText = new FloatingText(constant::getField(this->manager->constantList, "SPECIAL-ABILITY-READY", "HUD"),
                                                          this->owner->model->getPosition(PositionRegion::prCenter),
                                                          FloatingTextType::fttDialog,
                                                          this->owner->owner,
                                                          0.f,
                                                          this->manager);

                        floatingText->timespan = 1.f;
                        floatingText->speed = 0.6f;
                        floatingText->speedFade = 3.0f;

                        this->manager->addFloatingText(*floatingText);
                         
                    }
                    this->showAdrenalineIcon = true;
                    this->adrenalineIcon->playAnimation("stand", 0.f, timer);
                    itemIcon->icon->colorChangeTrigger(sf::Color(255.f, 255.f, 255.f));
                }
                else
                {
                    this->showAdrenalineAbilityReady = itemIcon == this->itemIcons.front() ? false : this->showAdrenalineAbilityReady;
                    itemIcon->icon->colorChangeTrigger(sf::Color(255.f, 255.f, 255.f));
                    itemIcon->labelCooldown->setString("");
                }

                itemIcon->labelCooldown->setPosition(itemIcon->icon->sprite->getPosition().x +
                                          itemIcon->icon->currentAnimation->centerPosition.x * itemIcon->icon->sprite->getScale().x * cooldownScale,
                                          itemIcon->icon->sprite->getPosition().y +
                                          itemIcon->icon->currentAnimation->centerPosition.y * itemIcon->icon->sprite->getScale().y);

                itemIcon->iconCooldown->playAnimation(statusAnimation, 0.f, timer);
                itemIcon->iconCooldown->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.item.x +
                                                                        (index * (4.f + (32.f * itemIcon->iconCooldown->sprite->getScale().x))),
                                                                         position.y - this->layoutPosition.item.y));

                this->updateHudCharges(nullptr, itemIcon);

                if (itemIcon->shapeChargesBackground != nullptr)
                    itemIcon->shapeChargesBackground->setPosition(sf::Vector2f(
                    itemIcon->icon->sprite->getPosition().x + itemIcon->icon->sprite->getGlobalBounds().width * 0.95 -
                                                              itemIcon->shapeChargesBackground->getGlobalBounds().width,

                    itemIcon->icon->sprite->getPosition().y + itemIcon->icon->sprite->getGlobalBounds().height * 0.95 -
                                                              itemIcon->shapeChargesBackground->getGlobalBounds().height));

                if (itemIcon->labelCharges && itemIcon->shapeChargesBackground)
                    itemIcon->labelCharges->setPosition(sf::Vector2f(
                    itemIcon->icon->sprite->getPosition().x + itemIcon->icon->sprite->getGlobalBounds().width * 0.95 -
                    (itemIcon->shapeChargesBackground->getGlobalBounds().width * (0.55 + itemIcon->labelCharges->getString().getSize() * 0.15)),

                    itemIcon->icon->sprite->getPosition().y + itemIcon->icon->sprite->getGlobalBounds().height * 0.95 -
                    itemIcon->shapeChargesBackground->getGlobalBounds().height * 1.f));


                if (itemIcon->shapeHotkey && itemIcon->labelHotkey)
                {
                    itemIcon->shapeHotkey->setSize(sf::Vector2f(itemIcon->labelHotkey->getGlobalBounds().width + 10.f, itemIcon->shapeHotkey->getSize().y));
                    itemIcon->shapeHotkey->setPosition(sf::Vector2f(
                        itemIcon->icon->sprite->getPosition().x + itemIcon->icon->sprite->getGlobalBounds().width * 0.5f -
                        itemIcon->shapeHotkey->getGlobalBounds().width * 0.5f,

                        itemIcon->icon->sprite->getPosition().y - itemIcon->shapeHotkey->getGlobalBounds().height + 2.f));
                }

                if (itemIcon->labelHotkey && itemIcon->shapeHotkey)
                    itemIcon->labelHotkey->setPosition(sf::Vector2f(
                        itemIcon->shapeHotkey->getPosition().x + 4.f,

                        itemIcon->shapeHotkey->getPosition().y - 3.f));
            }

            index++;
        }
        else
            listItemIcon.emplace_back(itemIcon);
    }

    this->clearInventoryList(listItemIcon);

    listItemIcon.clear();

    this->generateItemsHud(position);

    return true;
}

bool Hud::clearInventoryList(std::list<ItemIcon*> listItemIcon)
{
    for (auto& itemIcon : listItemIcon)
    {
        if (this->itemIconSelected == itemIcon)
            this->itemIconSelected = nullptr;

        if (this->sellConfirmationPoint == itemIcon->icon)
            this->sellConfirmationPoint = nullptr;

        this->manager->delModel(itemIcon->icon);
        if (itemIcon->item->useAbility)
        {
            this->manager->delModel(itemIcon->iconCooldown);
            delete itemIcon->labelCooldown;
        }
        this->itemIcons.remove(itemIcon);
        delete itemIcon;
    }

    return true;
}

bool Hud::clearInventory()
{
    std::list<ItemIcon*> listItemIcon;
    listItemIcon.clear();

    for (auto& itemIcon : this->itemIcons)
        listItemIcon.emplace_back(itemIcon);

    for (auto& itemIcon : listItemIcon)
    {
        this->manager->delModel(itemIcon->icon);
        if (itemIcon->item)
            if (itemIcon->item->useAbility)
            {
                this->manager->delModel(itemIcon->iconCooldown);
                delete itemIcon->labelCooldown;
            }
        this->itemIcons.remove(itemIcon);
        delete itemIcon;
    }

    for (auto& itemIcon : this->itemIconsWeaponSwapHint)
    {
        if (itemIcon->icon != nullptr)
            delete itemIcon->icon;
        delete itemIcon;
    }
    this->itemIconsWeaponSwapHint.clear();

    this->itemIconSelected = nullptr;
    this->sellConfirmationPoint = nullptr;

    listItemIcon.clear();

    return true;
}

bool Hud::removeItemReferences(Item* item)
{
    if (item == nullptr)
        return false;

    std::list<ItemIcon*> listItemIcon;
    for (auto& itemIcon : this->itemIcons)
        if (itemIcon->item == item)
            listItemIcon.emplace_back(itemIcon);

    if (!listItemIcon.empty())
        this->clearInventoryList(listItemIcon);

    for (auto iterator = this->itemIconsWeaponSwapHint.begin(); iterator != this->itemIconsWeaponSwapHint.end();)
        if ((*iterator)->item == item)
        {
            if ((*iterator)->icon != nullptr)
                delete (*iterator)->icon;
            delete *iterator;
            iterator = this->itemIconsWeaponSwapHint.erase(iterator);
        }
        else
            ++iterator;

    return true;
}

bool Hud::generateItemsHud(sf::Vector2f position)
{
    bool itemNotFoundOnce = false;
    for (auto &item : this->owner->inventory->items)
    {
        bool itemFound = false;

        for (auto &itemIcon : this->itemIcons)
            if (itemIcon->item != nullptr)
                if (!itemFound && itemIcon->item->getId() == item->getId())
                    itemFound = true;

        if (!itemFound)
        {
            itemNotFoundOnce = true;
            ItemIcon *itemIcon = new ItemIcon;
            itemIcon->item = item;

            Model *icon = new Model(this->manager);
            icon->load(item->icon, position);
            icon->sprite->scale(this->layoutScale.item, this->layoutScale.item);

            itemIcon->icon = icon;

            if (item->useAbility)
            {
                Model *iconCooldown = new Model(this->manager);
                iconCooldown->load("interface/cooldown-item", position);
                iconCooldown->sprite->scale(this->layoutScale.item * 1.f, this->layoutScale.item * 1.f);
                iconCooldown->colorChangeTrigger(sf::Color(iconCooldown->sprite->getColor().r,
                                                         iconCooldown->sprite->getColor().g,
                                                         iconCooldown->sprite->getColor().b,
                                                         196.f));
                sf::Text *labelCooldown = new sf::Text;
                labelCooldown->setFont(*this->manager->font);
                labelCooldown->setPosition(position);
                labelCooldown->setCharacterSize(this->manager->fontSizeTiny);

                itemIcon->iconCooldown = iconCooldown;
                itemIcon->labelCooldown = labelCooldown;
            }

            this->itemIcons.push_back(itemIcon);
        }

    } 

    if (itemNotFoundOnce)
    {
        this->checkWeaponSwapHint();
        this->checkCurrentFood();
    }    

    return true;
}

bool Hud::addNewStatus(SkillSelectUnitSession *session, sf::Vector2f position, int &index, StatusType type)
{
    if (!this->manager->globalSettings.hudStatus || (session == nullptr && type == StatusType::stOther))
        return false;

    std::string iconPath, caption, description, origin = "";
    short int buffType = 0;

    if (session == nullptr)
    {
        switch (type)
        {
            case (StatusType::stStun):
            {
                iconPath = constant::getField(this->manager->constantList, "ICON-STUN");
                caption = this->manager->language->getField("STATUS", "STUN-CAPTION");
                description = this->manager->language->getField("STATUS", "STUN-DESCRIPTION");
                origin = "stun";
                buffType = 1;
                break;
            }
            case (StatusType::stInvisibility):
            {
                iconPath = constant::getField(this->manager->constantList, "ICON-INVISIBILITY");
                caption = this->manager->language->getField("STATUS", "INVISIBILITY-CAPTION");
                description = this->manager->language->getField("STATUS", "INVISIBILITY-DESCRIPTION");
                origin = "invisibility";
                buffType = 0;
                break;
            }
            case (StatusType::stInvulnerability):
            {
                iconPath = constant::getField(this->manager->constantList, "ICON-INVULNERABILITY");
                caption = this->manager->language->getField("STATUS", "INVULNERABILITY-CAPTION");
                description = this->manager->language->getField("STATUS", "INVULNERABILITY-DESCRIPTION");
                origin = "invulnerability";
                buffType = 0;
                break;
            }
        }
    }
    else
    {
        session->parent->loadLanguage();
        iconPath = session->parent->icon;
        buffType = 0;
        origin = session->parent->getName();
        std::string buffTypeString = session->parent->getField("buff-type");
        if (buffTypeString != "")
        {
            short int buffValue = boost::lexical_cast<int>(buffTypeString);
            buffType = buffValue;
        }
    }

    for (auto& statusIcon : this->statusIcons)
        if (statusIcon->origin == origin)
            return true;

    StatusIcon *statusIcon = new StatusIcon;

    statusIcon->caption = caption;
    statusIcon->description = description;
    statusIcon->origin = origin;
    statusIcon->buffType = buffType;

    Model *icon = new Model(this->manager);
    icon->load(iconPath, sf::Vector2f(position.x + 30.f * index, position.y));
    icon->sprite->scale(this->layoutScale.status, this->layoutScale.status);

    if (session != nullptr)
        if (session->parent != nullptr)
            if (session->parent->stackable && !session->parent->silentStack)
            {
                statusIcon->labelStacks = new sf::Text;
                statusIcon->labelStacks->setFont(*this->font);
                statusIcon->labelStacks->setCharacterSize(this->manager->fontSizeTiny);

                statusIcon->shapeStacksBackground = new sf::RectangleShape(sf::Vector2f(15.f, 15.f));
                statusIcon->shapeStacksBackground->setFillColor(sf::Color(100, 100, 100, 200));
            }

    statusIcon->icon = icon;
    statusIcon->session = session;
    statusIcon->type = type;

    this->statusIcons.emplace_back(statusIcon);

    return true;
}

bool Hud::updateSpecialStatus(SkillSelectUnitSession *session, bool &stunned, bool &invisible)
{
    if (session != nullptr)
    {
        if (session->parent == nullptr)
            return false;

        std::string statusString = session->parent->getField("stun");
        if (statusString != "")
        {
            float stunTime = 0.f;
            stunTime = boost::lexical_cast<float>(statusString);
            stunned = (stunTime > 0.f);
        }

        statusString = session->parent->getField("invisible");
        if (statusString != "")
        {
            float invisibleTime = 0.f;
            invisibleTime = boost::lexical_cast<float>(statusString);
            invisible = (invisibleTime > 0.f);
        }
    }
    else
        return false;

    return true;
}

float Hud::getStatusIconDuration(StatusIcon *statusIcon)
{
    if (statusIcon->session == nullptr)
    {
        float duration = 0.f;

        duration = this->owner->pause;

        if (this->owner->invisibilityTimer > duration)
            duration = this->owner->invisibilityTimer;

        if (this->owner->hiddenTimer > duration)
            duration = this->owner->hiddenTimer;

        return duration;
    }
    
    if (statusIcon->stack <= 1)
        return statusIcon->session->duration;

    float currentDuration = statusIcon->session->duration;
    for (auto& session : this->owner->sessions)
        if (session->parent->getName() == statusIcon->session->parent->getName() && session->duration < currentDuration)
            currentDuration = session->duration;

    return currentDuration;        
}

bool Hud::updateStatusFade(StatusIcon *statusIcon)
{
    if (this->getStatusIconDuration(statusIcon) <= 5.f)
    {
        if (statusIcon->fade == 0)
            statusIcon->fade = -1;

        statusIcon->icon->colorChangeTrigger(sf::Color(statusIcon->icon->sprite->getColor().r,
                                                     statusIcon->icon->sprite->getColor().g,
                                                     statusIcon->icon->sprite->getColor().b,
                                                     statusIcon->icon->sprite->getColor().a + (10.f * statusIcon->fade)));

        if (statusIcon->icon->sprite->getColor().a <= 40)
            statusIcon->fade = 1;
        else if (statusIcon->icon->sprite->getColor().a >= 255)
            statusIcon->fade = -1;
    }
    else
        statusIcon->icon->colorChangeTrigger(sf::Color(statusIcon->icon->sprite->getColor().r,
                                                     statusIcon->icon->sprite->getColor().g,
                                                     statusIcon->icon->sprite->getColor().b,
                                                     255));

    return true;
}

bool Hud::updateStatus(float timer, sf::Vector2f position)
{
    if (!this->manager->globalSettings.hudStatus || owner == nullptr)
        return false;

    position = sf::Vector2f(position.x + this->layoutPosition.status.x, position.y - this->layoutPosition.status.y);

    std::vector<StatusIcon*> statusIconList;
    statusIconList.clear();

    int statusCount = 0;
    bool stunned = false;
    bool invisible = false;
    bool invulnerable = false;
    for (auto &statusIcon : this->statusIcons)
    {
        bool sessionFound = false;

        if (statusIcon->type != StatusType::stNone)
        for (auto &session : this->owner->sessions)
            if (!sessionFound)
                sessionFound = (session == statusIcon->session);

        if (statusIcon->type != StatusType::stOther && statusIcon->type != StatusType::stNone)
        {
            switch(statusIcon->type)
            {
                case StatusType::stStun:
                {
                    sessionFound = (this->owner->pause > 0.f);
                    stunned = sessionFound;
                    break;
                }

                case StatusType::stInvisibility:
                {
                    sessionFound = (this->owner->invisibilityTimer > 0.f);
                    invisible = sessionFound;
                    break;
                }

                case StatusType::stInvulnerability:
                {
                    sessionFound = (this->owner->hiddenTimer > 0.f);
                    invulnerable = sessionFound;
                    break;
                }
            }
        }

        if (sessionFound)
        {
            statusIcon->icon->sprite->setPosition(position.x + 30.f * statusCount, position.y);
            statusCount++;

            if (statusIcon->shapeStacksBackground != nullptr && statusIcon->labelStacks != nullptr)
            {
                int stack = 0;
                for (auto& session : this->owner->sessions)
                    if (session->parent->getName() == statusIcon->origin)
                        stack++;

                statusIcon->labelStacks->setString(boost::lexical_cast<std::string>(stack));
                statusIcon->stack = stack;

                statusIcon->shapeStacksBackground->setPosition(sf::Vector2f(
                    statusIcon->icon->sprite->getPosition().x + statusIcon->icon->sprite->getGlobalBounds().width - statusIcon->shapeStacksBackground->getGlobalBounds().width,
                    statusIcon->icon->sprite->getPosition().y + statusIcon->icon->sprite->getGlobalBounds().height - statusIcon->shapeStacksBackground->getGlobalBounds().height));
                
                statusIcon->labelStacks->setPosition(sf::Vector2f(
                    statusIcon->shapeStacksBackground->getPosition().x + 
                    ((statusIcon->shapeStacksBackground->getGlobalBounds().width - statusIcon->labelStacks->getGlobalBounds().width) * 0.5f),

                    statusIcon->shapeStacksBackground->getPosition().y));
            }

            this->updateSpecialStatus(statusIcon->session, stunned, invisible);
            this->updateStatusFade(statusIcon);
        }  
        else
        {
            statusIcon->type = StatusType::stNone;
            statusIconList.emplace_back(statusIcon);
        }
    }

    this->statusIcons.erase(std::remove_if(this->statusIcons.begin(),
                                           this->statusIcons.end(),
                                           [](StatusIcon* statusIcon) { return statusIcon->type == StatusType::stNone; }),
                                           this->statusIcons.end());
    for (auto& statusIcon : statusIconList)
        delete statusIcon;
    statusIconList.clear();

    for (auto &session : this->owner->sessions)
    {
        bool sessionFound = false;

        for (auto &statusIcon : this->statusIcons)
            if (!sessionFound)
                sessionFound = (session == statusIcon->session);

        if (!sessionFound)
        {
            this->addNewStatus(session, position, statusCount, StatusType::stOther);
            this->updateSpecialStatus(session, stunned, invisible);
        }
    }

    if (this->owner->pause >= 0.20f && !stunned)
        this->addNewStatus(nullptr, position, statusCount, StatusType::stStun);

    if (this->owner->invisibilityTimer > 0.f && !invisible)
        this->addNewStatus(nullptr, position, statusCount, StatusType::stInvisibility);

    if (this->owner->hiddenTimer > 0.f && !invulnerable)
        this->addNewStatus(nullptr, position, statusCount, StatusType::stInvulnerability);

    return true;
}

bool Hud::updateMapCaption(sf::Vector2f position)
{
    if (this->mapCaptionVisible)
        this->showMapCaption();

    if (this->labelMapCaption->getFillColor().a <= 10)
        return false;

    sf::Vector2f screenPosition = sf::Vector2f(position.x + 20.f, position.y - this->manager->view->getSize().y + 10.f);

    this->labelMapCaption->setPosition(sf::Vector2f(screenPosition.x + (this->manager->resolution.x * 0.5f) - this->labelMapCaption->getGlobalBounds().width * 0.5f, screenPosition.y + 100.f));

    this->tooltipMapCaption->setPosition(sf::Vector2f(this->labelMapCaption->getPosition().x - 5.f, this->labelMapCaption->getPosition().y - 5.f));

    this->tooltipMapCaption->setSize(sf::Vector2f(this->labelMapCaption->getGlobalBounds().width + 20.f, this->labelMapCaption->getGlobalBounds().height + 20.f));
    this->tooltipMapCaption->setFillColor(sf::Color(this->tooltipMapCaption->getFillColor().r, 
                                                    this->tooltipMapCaption->getFillColor().g, 
                                                    this->tooltipMapCaption->getFillColor().b,
                                                    this->tooltipMapCaption->getFillColor().a - 1));

    this->labelMapCaption->setFillColor(sf::Color(this->labelMapCaption->getFillColor().r,
                                                  this->labelMapCaption->getFillColor().g,
                                                  this->labelMapCaption->getFillColor().b,
                                                  this->labelMapCaption->getFillColor().a - 1));
    return true;
}

bool Hud::update(float timer, sf::Vector2f position)
{
    if (this->manager->stageLoading)
        return false;
    
    this->updateHeroHud(timer, position);
    this->updateSkills(timer, position);
    this->updatePassives(timer, position);
    this->updateChargedSkill(timer, position);
    this->updateMerchant(position);
    this->updateStorage(position, timer);
    this->updateTooltipSelectSubclass(position);

    this->updateInventory(timer, position);
    this->updateStatus(timer, position);
    this->inputMessageUpdate(position);
    this->updateMapCaption(position);
    this->searchNearestInteraction();
    
    return true;
}

bool Hud::updateHeroHud(float timer, sf::Vector2f position)
{
    this->updateHeroHudIcon(timer, position);
    this->updateHeroHudArmor(timer, position);
    this->updateHeroHudBar(timer, position);
    this->updateHeroHudLabel(timer, position);
    this->updateHeroHudMisc(timer, position);

    return true;
}

bool Hud::updateHeroHudIcon(float timer, sf::Vector2f position)
{
    this->unitIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.portrait.x, position.y - this->layoutPosition.portrait.y));
    this->labelInfo->setPosition(sf::Vector2f(this->unitIcon->sprite->getGlobalBounds().left + this->unitIcon->sprite->getGlobalBounds().width / 2.f - 
                                              this->labelInfo->getGlobalBounds().width / 2.f, 
                                              this->unitIcon->sprite->getGlobalBounds().top + this->unitIcon->sprite->getGlobalBounds().height - 10.f));
    this->infoFrame->setPosition(sf::Vector2f(this->labelInfo->getGlobalBounds().left - 3.f, this->labelInfo->getGlobalBounds().top - 3.f));
    this->infoFrame->setSize(sf::Vector2f(this->labelInfo->getGlobalBounds().width + 6.f, this->labelInfo->getGlobalBounds().height + 6.f));
    return true;
}

bool Hud::updateHeroHudArmor(float timer, sf::Vector2f position)
{
    this->infoFramePermanent->setPosition(sf::Vector2f(position.x + this->layoutPosition.info.x - 3.f, position.y - this->layoutPosition.info.y));

    this->movementSpeedIcon->playAnimation("stand", 0.f, timer);
    this->movementSpeedIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.info.x, position.y - this->layoutPosition.info.y));

    this->labelMovementSpeed->setString(TextLib::floatToString(this->owner->movement->getMovementSpeedTotal() * 100.f, 0));
    this->labelMovementSpeed->setPosition(sf::Vector2f(this->movementSpeedIcon->sprite->getGlobalBounds().left + this->movementSpeedIcon->sprite->getGlobalBounds().width + 5.f,
        this->movementSpeedIcon->sprite->getGlobalBounds().top - 3.f));

    this->healthRegenerationIcon->playAnimation("stand", 0.f, timer);
    this->healthRegenerationIcon->sprite->setPosition(sf::Vector2f(this->movementSpeedIcon->sprite->getGlobalBounds().left + this->movementSpeedIcon->sprite->getGlobalBounds().width + 50.f,
        this->movementSpeedIcon->sprite->getGlobalBounds().top));

    this->labelHealthRegeneration->setString(TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atHealthRegeneration, owner->stats), 2));
    this->labelHealthRegeneration->setPosition(sf::Vector2f(this->healthRegenerationIcon->sprite->getGlobalBounds().left + this->healthRegenerationIcon->sprite->getGlobalBounds().width + 5.f,
        this->healthRegenerationIcon->sprite->getGlobalBounds().top - 3.f));
    
    this->energyRegenerationIcon->playAnimation("stand", 0.f, timer);
    this->energyRegenerationIcon->sprite->setPosition(sf::Vector2f(this->healthRegenerationIcon->sprite->getGlobalBounds().left + this->healthRegenerationIcon->sprite->getGlobalBounds().width + 50.f,
                                                                   this->healthRegenerationIcon->sprite->getGlobalBounds().top));

    this->labelEnergyRegeneration->setString(TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atEnergyRegeneration, owner->stats), 2));
    this->labelEnergyRegeneration->setPosition(sf::Vector2f(this->energyRegenerationIcon->sprite->getGlobalBounds().left + this->energyRegenerationIcon->sprite->getGlobalBounds().width + 5.f,
        this->energyRegenerationIcon->sprite->getGlobalBounds().top - 3.f));

    this->armorPhysicalIcon->playAnimation("stand", 0.f, timer);
    this->armorPhysicalIcon->sprite->setPosition(sf::Vector2f(this->energyRegenerationIcon->sprite->getGlobalBounds().left + this->energyRegenerationIcon->sprite->getGlobalBounds().width + 50.f,
                                                              this->energyRegenerationIcon->sprite->getGlobalBounds().top));

    float armor = Stats::getAttribute(Stats::AttributeType::atPhysicalArmor, owner->stats);
    this->labelArmor->setString(TextLib::floatToString(armor, 1));
    this->labelArmor->setPosition(sf::Vector2f(this->armorPhysicalIcon->sprite->getGlobalBounds().left + this->armorPhysicalIcon->sprite->getGlobalBounds().width + 5.f, 
                                               this->armorPhysicalIcon->sprite->getGlobalBounds().top - 3.f));

    if (owner->stats->armorPhysicalBonus > 0.f)
        this->labelArmor->setFillColor(sf::Color(0, 255, 0, 255));
    else if (owner->stats->armorPhysicalBonus < 0.f)
        this->labelArmor->setFillColor(sf::Color(255, 0, 0, 255));
    else
        this->labelArmor->setFillColor(sf::Color(255, 255, 255, 255));

    this->armorMagicalIcon->playAnimation("stand", 0.f, timer);
    this->armorMagicalIcon->sprite->setPosition(sf::Vector2f(this->armorPhysicalIcon->sprite->getGlobalBounds().left + this->armorPhysicalIcon->sprite->getGlobalBounds().width + 50.f,
                                                             this->armorPhysicalIcon->sprite->getGlobalBounds().top));

    float armorMagical = Stats::getAttribute(Stats::AttributeType::atMagicalArmor, owner->stats);
    this->labelArmorMagical->setString(TextLib::floatToString(armorMagical, 1));
    this->labelArmorMagical->setPosition(sf::Vector2f(this->armorMagicalIcon->sprite->getGlobalBounds().left + this->armorMagicalIcon->sprite->getGlobalBounds().width + 5.f,
                                                      this->armorMagicalIcon->sprite->getGlobalBounds().top - 3.f));

    if (owner->stats->armorMagicalBonus > 0.f)
        this->labelArmorMagical->setFillColor(sf::Color(0, 255, 0, 255));
    else if (owner->stats->armorMagicalBonus < 0.f)
        this->labelArmorMagical->setFillColor(sf::Color(255, 0, 0, 255));
    else
        this->labelArmorMagical->setFillColor(sf::Color(255, 255, 255, 255));

    return true;
}

bool Hud::updateHeroHudLabel(float timer, sf::Vector2f position)
{
    this->labelHealth->setString(boost::lexical_cast<std::string>(round(Stats::getAttribute(Stats::AttributeType::atHealth, this->owner->stats) + Stats::getAttribute(Stats::AttributeType::atShield, this->owner->stats))) + "/" + boost::lexical_cast<std::string>(round(Stats::getAttribute(Stats::AttributeType::atHealthMax, this->owner->stats) + Stats::getAttribute(Stats::AttributeType::atShield, this->owner->stats))));
    this->labelHealth->setPosition(sf::Vector2f(this->healthBar->barBackground->getGlobalBounds().left +
                                                this->healthBar->barBackground->getGlobalBounds().width / 2.f - this->labelHealth->getGlobalBounds().width / 2.f,
                                                this->healthBar->barBackground->getGlobalBounds().top - 5.f));

    if (Stats::getAttribute(Stats::AttributeType::atShield, this->owner->stats) > 1.f)
        this->labelHealth->setFillColor(sf::Color(0, 255, 0, 255));
    else
        this->labelHealth->setFillColor(sf::Color(255, 255, 255, 255));

    this->labelEnergy->setString(boost::lexical_cast<std::string>(round(Stats::getAttribute(Stats::AttributeType::atEnergy, this->owner->stats))) + "/" + boost::lexical_cast<std::string>(round(Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->owner->stats))));
    this->labelEnergy->setPosition(sf::Vector2f(this->energyBar->barBackground->getGlobalBounds().left +
                                                this->energyBar->barBackground->getGlobalBounds().width / 2.f - this->labelEnergy->getGlobalBounds().width / 2.f,
                                                this->energyBar->barBackground->getGlobalBounds().top - 5.f));

    this->labelLevel->setString(boost::lexical_cast<std::string>(round(this->owner->stats->level)));
    this->labelLevel->setPosition(sf::Vector2f(this->experienceBar->barBackground->getGlobalBounds().left +
                                               this->experienceBar->barBackground->getGlobalBounds().width / 2.f - this->labelLevel->getGlobalBounds().width / 2.f,
                                               this->experienceBar->barBackground->getGlobalBounds().top - 5.f));

    this->labelFood->setString(boost::lexical_cast<std::string>(round(Stats::getAttribute(Stats::AttributeType::atFood, this->owner->stats))));
    this->labelFood->setPosition(sf::Vector2f(this->foodBar->barBackground->getGlobalBounds().left +
                                              this->foodBar->barBackground->getGlobalBounds().width / 2.f - this->labelFood->getGlobalBounds().width / 2.f,
                                              this->foodBar->barBackground->getGlobalBounds().top - 5.f));

    this->labelAdrenalineValue->setString(boost::lexical_cast<std::string>(round(this->adrenalineBar->getPercentage()))+"%");
    this->labelAdrenalineValue->setPosition(sf::Vector2f(this->adrenalineBar->barBackground->getGlobalBounds().left +
                                               this->adrenalineBar->barBackground->getGlobalBounds().width / 2.f - this->labelAdrenalineValue->getGlobalBounds().width / 2.f,
                                               this->adrenalineBar->barBackground->getGlobalBounds().top - 5.f));
    
    return true;
}

bool Hud::updateHeroHudBar(float timer, sf::Vector2f position)
{
    this->healthBar->update(timer, sf::Vector2f(position.x + this->layoutPosition.healthBar.x, position.y - this->layoutPosition.healthBar.y),
                            Stats::getAttribute(Stats::AttributeType::atHealth, this->owner->stats),
                            Stats::getAttribute(Stats::AttributeType::atHealthMax, this->owner->stats),
                            Stats::getAttribute(Stats::AttributeType::atShield, this->owner->stats));  

    this->energyBar->update(timer, sf::Vector2f(position.x + this->layoutPosition.energyBar.x, position.y - this->layoutPosition.energyBar.y),
                            Stats::getAttribute(Stats::AttributeType::atEnergy, this->owner->stats),
                            Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->owner->stats));

    this->foodBar->update(timer, sf::Vector2f(position.x + this->layoutPosition.foodBar.x, position.y - this->layoutPosition.foodBar.y),
                          Stats::getAttribute(Stats::AttributeType::atFood, this->owner->stats),
                          Stats::getAttribute(Stats::AttributeType::atFoodMax, this->owner->stats));

    this->foodIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.foodBar.x + 6.f, position.y - this->layoutPosition.foodBar.y - 32.f));

    if (this->keyIcon)
        this->keyIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.item.x + 280.f, position.y - this->layoutPosition.item.y - 0.f));

    if (this->showAdrenalineIcon)
    {
        this->adrenalineIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.adrenalineIcon.x, position.y - this->layoutPosition.adrenalineIcon.y));

        this->labelAdrenalineHotkey->setString(this->owner->player->control->getHotkeyChar(86));
        this->labelAdrenalineHotkey->setPosition(sf::Vector2f(position.x + this->layoutPosition.adrenalineIcon.x + this->adrenalineIcon->sprite->getGlobalBounds().width * 0.5f - 5.f, 
                                                              position.y - this->layoutPosition.adrenalineIcon.y + this->adrenalineIcon->sprite->getGlobalBounds().height * 0.6f));

        this->tooltipAdrenalineHotkey->setSize(sf::Vector2f(this->labelAdrenalineHotkey->getGlobalBounds().width + 2.f, this->labelAdrenalineHotkey->getGlobalBounds().height + 2.f));
        this->tooltipAdrenalineHotkey->setPosition(sf::Vector2f(this->labelAdrenalineHotkey->getGlobalBounds().left - 1.f,
                                                                this->labelAdrenalineHotkey->getGlobalBounds().top - 1.f));
    }  

    if (this->unitTooltip)
            if (this->unitTooltip->elite)
                this->bossBar->update(timer, sf::Vector2f(position.x + this->manager->getWindowDimension().width * 0.35f, 
                                                          position.y - this->manager->getWindowDimension().height * 0.95f),
                                      Stats::getAttribute(Stats::AttributeType::atHealth, this->unitTooltip->stats),
                                      Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unitTooltip->stats),
                                      Stats::getAttribute(Stats::AttributeType::atShield, this->unitTooltip->stats));
            
    float experienceValue = owner->stats->experience;
    float experienceLevel = Stats::getLevelExperience(owner->stats->level+1, this->manager->globalSettings.levelCap);
    if (owner->stats->level > 1 && owner->stats->level < 30)
    {
        float experienceReduction = Stats::getLevelExperience(owner->stats->level, this->manager->globalSettings.levelCap);
        experienceValue -= experienceReduction;
        experienceLevel -= experienceReduction;
    }

    this->experienceBar->update(timer, sf::Vector2f(position.x + this->layoutPosition.experienceBar.x, position.y - this->layoutPosition.experienceBar.y), experienceValue + 0.1f, experienceLevel);
    this->adrenalineBar->update(timer, sf::Vector2f(position.x + this->layoutPosition.adrenalineBar.x, position.y - this->layoutPosition.adrenalineBar.y));

    return true;
}
bool Hud::updateHeroHudMisc(float timer, sf::Vector2f position)
{
    this->hudDimension.left = position.x + 75.f;
    this->hudDimension.top = position.y - this->hudDimension.height;

    int goldValue = 0;
    for (auto &player : this->manager->players)
        if (player->id == this->owner->owner)
            goldValue = player->gold;

    this->goldIcon->playAnimation("stand", 0.f, timer);
    this->goldIcon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.gold.x, position.y - this->layoutPosition.gold.y + 2.f));

    this->labelGold->setString(boost::lexical_cast<std::string>(goldValue));
    this->labelGold->setPosition(sf::Vector2f(position.x + this->layoutPosition.gold.x + this->goldIcon->sprite->getGlobalBounds().width + 3.f, position.y - this->layoutPosition.gold.y));

    this->labelFps->setString(boost::lexical_cast<std::string>(round(this->manager->fpsValue)));
    this->labelFps->setPosition(sf::Vector2f(this->manager->viewPosition.x + 5.f, this->manager->viewPosition.y + 5.f));

    this->labelTimer->setString(boost::lexical_cast<std::string>(MathLib::formatTimer(round(this->owner->player->statistics.timePlayed))));
    this->labelTimer->setPosition(sf::Vector2f(position.x + this->layoutPosition.timer.x, position.y - this->layoutPosition.timer.y));

    this->helpIcon->sprite->setPosition(sf::Vector2f(this->manager->viewPosition.x + this->layoutPosition.helpIcon.x,
                                                     this->manager->view->getSize().y + this->manager->viewPosition.y - this->layoutPosition.helpIcon.y));

    if (this->gLabelHelp)
    {
        this->gLabelHelp->label->clear();
        *this->gLabelHelp->label << this->owner->player->control->getHotkeyChar(84);
        this->gLabelHelp->shapeBackground->setPosition(sf::Vector2f(this->helpIcon->sprite->getPosition().x + this->helpIcon->sprite->getGlobalBounds().width * 0.5f,
                                                                               this->helpIcon->sprite->getPosition().y));
        this->gLabelHelp->shapeBackground->setSize(sf::Vector2f(this->gLabelHelp->label->getGlobalBounds().width * 1.25f,
                                                                this->gLabelHelp->label->getGlobalBounds().height * 1.10f));
        this->gLabelHelp->shapeBackground->move(sf::Vector2f(-this->gLabelHelp->shapeBackground->getGlobalBounds().width / 2.f,
                                                             -this->gLabelHelp->shapeBackground->getGlobalBounds().height / 2.f));
        this->gLabelHelp->label->setPosition(sf::Vector2f(this->gLabelHelp->shapeBackground->getPosition().x +
                                                          this->gLabelHelp->shapeBackground->getGlobalBounds().width * 0.125f,
                                                          this->gLabelHelp->shapeBackground->getPosition().y)); 
    }

    if (this->manager->worldMap->quest.active)
    {
        this->labelMapQuest->clear();

        if (this->manager->worldMap->quest.completed)
            *this->labelMapQuest << sf::Color::Green << constant::getFieldW(this->manager->constantList, "QUEST-ACCOMPLISHED", "HUD");
            
        else if (this->manager->worldMap->quest.enemiesDefeatCount > 0 && this->manager->worldMap->quest.enemiesDefeated < this->manager->worldMap->quest.enemiesDefeatCount)
            *this->labelMapQuest << sf::Color::White << 
            boost::algorithm::replace_first_copy(boost::algorithm::replace_first_copy(constant::getFieldW(this->manager->constantList, "QUEST-ENEMIES-DEFEAT", "HUD"), "&", boost::lexical_cast<std::string>(this->manager->worldMap->quest.enemiesDefeatCount)), "#", boost::lexical_cast<std::string>(this->manager->worldMap->quest.enemiesDefeated));
        else if (this->manager->worldMap->quest.getItemName != "")
            *this->labelMapQuest << sf::Color::White << 
            boost::algorithm::replace_first_copy(
            boost::algorithm::replace_first_copy(
            boost::algorithm::replace_first_copy(constant::getFieldW(this->manager->constantList, "QUEST-KEY-NAME", "HUD"), "&", this->manager->language->getField("ITEMS", boost::lexical_cast<std::string>(this->manager->worldMap->quest.itemCaption))), 
            "#", boost::lexical_cast<std::string>(this->manager->worldMap->quest.itemTotalGet)), "@", boost::lexical_cast<std::string>(this->manager->worldMap->quest.itemTotal));
        else if (this->manager->worldMap->quest.guardianName != "")
            *this->labelMapQuest << sf::Color::White <<
            boost::algorithm::replace_first_copy(constant::getFieldW(this->manager->constantList, "QUEST-GUARDIAN-NAME", "HUD"), "&", this->manager->language->getField("UNITS", boost::lexical_cast<std::string>(this->manager->worldMap->quest.guardianCaption)));

        this->labelMapQuest->setPosition(sf::Vector2f(position.x + this->layoutPosition.quest.x, position.y - this->layoutPosition.quest.y));
        this->tooltipMapQuest->setPosition(sf::Vector2f(this->labelMapQuest->getPosition().x - 5.f, this->labelMapQuest->getPosition().y - 5.f));
        this->tooltipMapQuest->setSize(sf::Vector2f(this->labelMapQuest->getGlobalBounds().width + 20.f, this->labelMapQuest->getGlobalBounds().height + 20.f));
    } 

    if (!this->showSkillTreeInfo && this->showSkillTree)
    {
        this->timeShowSkillInfoChangeTooltip = this->timeShowSkillInfoChangeTooltip <= 0.f ? 0.5f : this->timeShowSkillInfoChangeTooltip - timer;
        this->showSkillInfoChanged = this->timeShowSkillInfoChangeTooltip <= 0.f ? !this->showSkillInfoChanged : this->showSkillInfoChanged;

        sf::Color tooltipColor = this->showSkillInfoChanged ? sf::Color::Yellow : sf::Color::White;

        this->labelSkillChooseInfo->clear();
       
        *this->labelSkillChooseInfo << tooltipColor << constant::getFieldW(this->manager->constantList, "SKILL-TREE-UNCHOOSE", "HUD");

        this->labelSkillChooseInfo->setPosition(sf::Vector2f(position.x + this->manager->view->getSize().x * 0.5f - this->labelSkillChooseInfo->getGlobalBounds().width * 0.5f, position.y - this->layoutPosition.skillTreeInfo.y));

        this->tooltipSkillChooseInfo->setPosition(sf::Vector2f(this->labelSkillChooseInfo->getPosition().x - 37.f, this->labelSkillChooseInfo->getPosition().y - 5.f));
        this->tooltipSkillChooseInfo->setSize(sf::Vector2f(this->labelSkillChooseInfo->getGlobalBounds().width + 52.f, this->labelSkillChooseInfo->getGlobalBounds().height + 20.f));
        this->skillTreeChooseIcon->sprite->setPosition(sf::Vector2f(this->labelSkillChooseInfo->getPosition().x - 32.f, this->labelSkillChooseInfo->getPosition().y));
    }

    return true;
}

bool Hud::updateSkills(float timer, sf::Vector2f position)
{
    int index = 0;
    bool abilityFound = false;
    float statusPercentValue = 0.f;
    std::string statusAnimation = "";

    for (auto& skillFrame : this->skillsFrame)
    {
        skillFrame->setPosition(sf::Vector2f(position.x + this->layoutPosition.skill.x +
                                             (index * (4.f + (skillFrame->getGlobalBounds().width))),
                                             position.y - this->layoutPosition.skill.y));
        index++;
    }

    index = 0;

    std::vector<SkillIcon*> skillIconList = {};
    if (this->skillIconMovementAbility)
        skillIconList.emplace_back(this->skillIconMovementAbility);
    skillIconList.insert(skillIconList.end(), this->skillIcons.begin(), this->skillIcons.end());

    for (auto& skillIcon : skillIconList)
    {
        skillIcon->icon->playAnimation("stand", 0.f, timer);

        if (skillIcon == this->skillIconMovementAbility)
            skillIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.movementAbility.x,
                                                              position.y - this->layoutPosition.movementAbility.y));
        else if (skillIcon->hotkey == 8)
            skillIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.skill.x,
                                                              position.y - this->layoutPosition.skill.y - 16.f - skillIcon->icon->sprite->getGlobalBounds().height));
        else
            skillIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.skill.x +
                                                              (skillIcon->hotkey * (4.f + (skillIcon->icon->sprite->getGlobalBounds().width))),
                                                              position.y - this->layoutPosition.skill.y));

        if (skillIcon->sfxBinded)
            skillIcon->sfxBinded->model->sprite->setPosition(skillIcon->icon->sprite->getPosition());

        abilityFound = false;

        std::vector<Ability*> abilitiesList = {};
        if (this->skillIconMovementAbility)
            abilitiesList.emplace_back(this->skillIconMovementAbility->ability);
        abilitiesList.insert(abilitiesList.end(), this->owner->abilities.begin(), this->owner->abilities.end());

        for (auto& ability : abilitiesList)
        {
            if (ability->hotkey == skillIcon->hotkey && !abilityFound)
            {
                if (!ability->available || ability->blocked || this->owner->disabled || (this->owner->chargingAbility && this->owner->chargingAbility != ability))
                    skillIcon->icon->colorChangeTrigger(sf::Color(125.f, 100.f, 100.f));
                else if (this->owner->stats->energy < ability->getEnergyCost())
                    skillIcon->icon->colorChangeTrigger(sf::Color(32.f, 32.f, 255.f));
                else
                    skillIcon->icon->colorChangeTrigger(sf::Color(255.f, 255.f, 255.f));

                abilityFound = true;
                if (ability->cooldownMax + ability->cooldownMaxBonus >= 0.f)
                    statusPercentValue = 1 - (ability->cooldownTime / (ability->cooldownMax + ability->cooldownMaxBonus));
                else
                    statusPercentValue = 0.f;
                statusAnimation = "stand" + temporaryCalculatePercentual(statusPercentValue);

                float cooldownTime = ability->cooldownMax + ability->cooldownMaxBonus - ability->cooldownTime;
                float cooldownScale = 0.f;

                int precision = 0;
                if (cooldownTime < 5.f)
                {
                    precision = 1;
                    cooldownScale = 0.35f;
                }
                else
                {
                    precision = 0;
                    if (cooldownTime < 10.f)
                        cooldownScale = 0.8f;
                    else if (cooldownTime > 99.9f)
                        cooldownScale = 0.30f;
                    else
                        cooldownScale = 0.5f;
                }

                std::string cooldownText = TextLib::floatToString(cooldownTime, precision);

                if (cooldownTime > 0.f)
                    skillIcon->labelCooldown->setString(cooldownText);
                else
                    skillIcon->labelCooldown->setString("");

                skillIcon->labelCooldown->setPosition(
                    skillIcon->icon->sprite->getPosition().x +
                    skillIcon->icon->currentAnimation->centerPosition.x * skillIcon->icon->sprite->getScale().x * cooldownScale,
                    skillIcon->icon->sprite->getPosition().y +
                    (skillIcon->icon->currentAnimation->centerPosition.y * skillIcon->icon->sprite->getScale().y) / 2.f);

                this->updateHudCharges(skillIcon, nullptr);

                if (skillIcon->shapeChargesBackground != nullptr)
                    skillIcon->shapeChargesBackground->setPosition(sf::Vector2f(
                        skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width * 0.45f -
                        skillIcon->shapeChargesBackground->getGlobalBounds().width,

                        skillIcon->icon->sprite->getPosition().y + skillIcon->icon->sprite->getGlobalBounds().height * 1.00f -
                        skillIcon->shapeChargesBackground->getGlobalBounds().height));

                if (skillIcon->labelCharges != nullptr && skillIcon->shapeChargesBackground != nullptr)
                    skillIcon->labelCharges->setPosition(sf::Vector2f(
                        skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width * 0.45f -
                        (skillIcon->shapeChargesBackground->getGlobalBounds().width * (0.55 + skillIcon->labelCharges->getString().getSize() * 0.15)),

                        skillIcon->icon->sprite->getPosition().y + skillIcon->icon->sprite->getGlobalBounds().height * 1.f -
                        skillIcon->shapeChargesBackground->getGlobalBounds().height * 0.85f));

                if (skillIcon->shapeEnergyCost != nullptr)
                    skillIcon->shapeEnergyCost->setPosition(sf::Vector2f(
                        skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width -
                        skillIcon->shapeEnergyCost->getGlobalBounds().width,

                        skillIcon->icon->sprite->getPosition().y + skillIcon->icon->sprite->getGlobalBounds().height -
                        skillIcon->shapeEnergyCost->getGlobalBounds().height));

                if (skillIcon->labelEnergyCost != nullptr && skillIcon->shapeEnergyCost != nullptr)
                    skillIcon->labelEnergyCost->setPosition(sf::Vector2f(
                        skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width -
                        (skillIcon->shapeEnergyCost->getGlobalBounds().width * (0.55 + skillIcon->labelEnergyCost->getString().getSize() * 0.15)),

                        skillIcon->icon->sprite->getPosition().y + skillIcon->icon->sprite->getGlobalBounds().height * 0.95f -
                        skillIcon->shapeEnergyCost->getGlobalBounds().height * 0.85f));

                if (skillIcon->shapeHotkey && skillIcon->labelHotkey)
                {
                    if (skillIcon->labelHotkey->getString() == "Mouse-Right" || skillIcon->labelHotkey->getString() == "Mouse-Left" || skillIcon->labelHotkey->getString() == "Mouse-Middle" || skillIcon->labelHotkey->getString() == "SPACE")
                    {
                        if (!skillIcon->iconHotkey)
                        {
                            skillIcon->iconHotkey = new Model(this->manager);
                            if (skillIcon->labelHotkey->getString() == "Mouse-Right")
                                skillIcon->iconHotkey->load("interface/mouse-right-click", skillIcon->labelHotkey->getPosition());
                            else if (skillIcon->labelHotkey->getString() == "Mouse-Left")
                                skillIcon->iconHotkey->load("interface/mouse-left-click", skillIcon->labelHotkey->getPosition());
                            else if (skillIcon->labelHotkey->getString() == "Mouse-Middle")
                                skillIcon->iconHotkey->load("interface/mouse-middle-click", skillIcon->labelHotkey->getPosition());
                            else if (skillIcon->labelHotkey->getString() == "SPACE")
                                skillIcon->iconHotkey->load("interface/space-click", skillIcon->labelHotkey->getPosition());
                        }
                        
                        skillIcon->iconHotkey->sprite->setScale(1.f, 1.f);
                        skillIcon->shapeHotkey->setSize(sf::Vector2f(skillIcon->iconHotkey->sprite->getGlobalBounds().width + 10.f, skillIcon->shapeHotkey->getSize().y));
                        skillIcon->shapeHotkey->setPosition(sf::Vector2f(skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width * 0.5f -
                                                                         skillIcon->shapeHotkey->getGlobalBounds().width * 0.5f,
                                                                         skillIcon->icon->sprite->getPosition().y - skillIcon->shapeHotkey->getGlobalBounds().height + 2.f));
                    }
                    else
                    {
                        skillIcon->shapeHotkey->setSize(sf::Vector2f(skillIcon->labelHotkey->getGlobalBounds().width + 10.f, skillIcon->shapeHotkey->getSize().y));
                        skillIcon->shapeHotkey->setPosition(sf::Vector2f(skillIcon->icon->sprite->getPosition().x + skillIcon->icon->sprite->getGlobalBounds().width * 0.5f -
                                                                         skillIcon->shapeHotkey->getGlobalBounds().width * 0.5f,
                                                                         skillIcon->icon->sprite->getPosition().y - skillIcon->shapeHotkey->getGlobalBounds().height + 2.f));
                    }
                    
                }    

                if (skillIcon->iconHotkey && skillIcon->shapeHotkey)
                    skillIcon->iconHotkey->sprite->setPosition(sf::Vector2f(skillIcon->shapeHotkey->getPosition().x + 4.f,
                                                                            skillIcon->shapeHotkey->getPosition().y - 0.f));
                else if (skillIcon->labelHotkey && skillIcon->shapeHotkey)
                    skillIcon->labelHotkey->setPosition(sf::Vector2f(skillIcon->shapeHotkey->getPosition().x + 4.f,
                                                                     skillIcon->shapeHotkey->getPosition().y - 3.f));

            }
        }
        skillIcon->iconCooldown->playAnimation(statusAnimation, 0.f, timer);
        if (skillIcon == this->skillIconMovementAbility)
            skillIcon->iconCooldown->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.movementAbility.x,
                                                                      position.y - this->layoutPosition.movementAbility.y));
        else
            skillIcon->iconCooldown->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.skill.x +
                                                                      (skillIcon->hotkey * (4.f + (32.f * skillIcon->iconCooldown->sprite->getScale().x))),
                                                                      position.y - this->layoutPosition.skill.y));
        index++;
    }
    return true;
}

bool Hud::updateChargedSkill(float timer, sf::Vector2f position)
{
    if (!this->owner->chargingAbility)
        return false;
    if (this->owner->chargingAbility->loadTimeMax <= 0.f)
        return false;

    this->abilityChargeBarBackground->setPosition(sf::Vector2f(this->owner->model->getPosition(PositionRegion::prCenter).x - this->abilityChargeBarBackground->getGlobalBounds().width / 2.f,
                                                               this->owner->model->getPosition(PositionRegion::prBottom).y + 20.f));
    this->abilityChargeBarPower->setPosition(this->abilityChargeBarBackground->getPosition());

    this->abilityChargeBarPower->setSize(sf::Vector2f(this->owner->chargingAbility->loadTime / (this->owner->chargingAbility->loadTimeMax + 
                                                                                                this->owner->chargingAbility->getAttributesValue("load-time")) * 
                                                                                                this->abilityChargeBarBackground->getSize().x, 
                                                      this->abilityChargeBarPower->getSize().y));

    return true;
}

bool Hud::checkActiveMerchant()
{
    return (this->merchant != nullptr);
}

bool Hud::updateMerchantData()
{
    this->merchantLabelGold->clear();
    this->merchantLabelPage->clear();
    
    bool showLabelMerchantItem = true;
    if (this->merchant != nullptr)
        showLabelMerchantItem = (this->merchant->type == StockItemType::sitItem);

    if (showLabelMerchantItem)
    {
        int goldValue = 0;
        for (auto& player : this->manager->players)
            if (player->id == this->owner->owner)
                goldValue = player->gold;

        *this->merchantLabelGold << sf::Color::Yellow << 
                                    constant::getFieldW(this->manager->constantList, "GOLD-MERCHANT", "HUD") << ": " << 
                                    sf::Color::White << boost::lexical_cast<std::string>(this->merchantGold) << " / " << 
                                    sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "PLAYER-MERCHANT", "HUD") << ": " << 
                                    sf::Color::White << boost::lexical_cast<std::string>(goldValue);
    }     

    *this->merchantLabelPage << sf::Color::Yellow << 
                                constant::getFieldW(this->manager->constantList, "PAGE", "HUD") << ": " << 
                                sf::Color::White << boost::lexical_cast<std::string>(this->merchantPageCurrent) << "/" << boost::lexical_cast<std::string>(this->merchantPageTotal);

    for (auto& item : this->merchantItems)
    {
        item->label->clear();
        if (item->active)
        {     
            if (showLabelMerchantItem && item->stock > 1)
                *item->label << sf::Color::White << (item->stock > 9 ? "+9" : boost::lexical_cast<std::string>(item->stock)) << " - ";

            *item->label << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "GOLD-HOTKEY", "HUD") << "" << 
                            boost::lexical_cast<std::string>(item->cost);  
        }
    }
    return true;
}

bool Hud::updateStorage(sf::Vector2f position, float timer)
{
    this->cooldownEat = this->cooldownEat > 0.f ? this->cooldownEat - timer : this->cooldownEat;

    std::string animationName = "stand";
    
    if (this->storageEnabled)
        animationName = "open";

    this->storageButton->animationName = animationName;
    this->storageButton->playAnimation(animationName, 0.f, timer, false);

    this->storageButton->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.bag.x, position.y - this->layoutPosition.bag.y));
    if (this->sfxStorageButtonBinded)
        this->sfxStorageButtonBinded->model->sprite->setPosition(this->storageButton->sprite->getPosition());
    if (this->gLabelStorageHotkey)
    {
        this->gLabelStorageHotkey->label->clear();
        *this->gLabelStorageHotkey->label << this->owner->player->control->getHotkeyChar(81);
        this->gLabelStorageHotkey->shapeBackground->setPosition(sf::Vector2f(this->storageButton->sprite->getPosition().x + this->storageButton->sprite->getGlobalBounds().width * 0.5f, 
                                                                             this->storageButton->sprite->getPosition().y));
        this->gLabelStorageHotkey->shapeBackground->setSize(sf::Vector2f(this->gLabelStorageHotkey->label->getGlobalBounds().width * 1.25f, 
                                                                         this->gLabelStorageHotkey->label->getGlobalBounds().height * 1.10f));
        this->gLabelStorageHotkey->shapeBackground->move(sf::Vector2f(-this->gLabelStorageHotkey->shapeBackground->getGlobalBounds().width / 2.f,
                                                                      -this->gLabelStorageHotkey->shapeBackground->getGlobalBounds().height / 2.f));
        this->gLabelStorageHotkey->label->setPosition(sf::Vector2f(this->gLabelStorageHotkey->shapeBackground->getPosition().x + 
                                                                   this->gLabelStorageHotkey->shapeBackground->getGlobalBounds().width * 0.125f,
                                                                   this->gLabelStorageHotkey->shapeBackground->getPosition().y));
    }

    if (!this->storageEnabled)
    {
        this->itemIconSelected = nullptr;
        return false;
    } 

    this->storageFrame->setPosition(sf::Vector2f(position.x + 15.f,
                                                 position.y - 715.f));
    
    this->storageLabelItems->setPosition(sf::Vector2f(this->storageFrame->getGlobalBounds().left + 10.f, this->storageFrame->getGlobalBounds().top + 10.f));
    
    this->storageLabelClose->setPosition(sf::Vector2f(this->storageFrame->getGlobalBounds().left + 
                                                      this->storageFrame->getGlobalBounds().width - this->storageLabelClose->getGlobalBounds().width - 10.f, 
                                                      this->storageFrame->getGlobalBounds().top + 10.f));
    
    this->storageLabelSkills->setPosition(sf::Vector2f(this->storageLabelItems->getGlobalBounds().left + this->storageLabelItems->getGlobalBounds().width + 10.f,
                                                       this->storageLabelItems->getGlobalBounds().top));
    
    this->storageLabelPassives->setPosition(sf::Vector2f(this->storageLabelSkills->getGlobalBounds().left + this->storageLabelSkills->getGlobalBounds().width + 10.f,
                                                         this->storageLabelSkills->getGlobalBounds().top));
    
    this->storageLabelItems->clear();
    this->storageLabelSkills->clear();
    this->storageLabelPassives->clear();

    sf::Color colorItems = sf::Color(255, 255, 255, 255);
    sf::Color colorSkills = sf::Color(255, 255, 255, 255);
    sf::Color colorPassives = sf::Color(255, 255, 255, 255);

    switch (this->storageActiveIndex)
    {
        case 0:
        {
            colorItems = sf::Color(255, 255, 0, 255);
            break;
        }
        case 1:
        {
            colorSkills = sf::Color(255, 255, 0, 255);
            break;
        }
        case 2:
        {
            colorPassives = sf::Color(255, 255, 0, 255);
            break;
        }
    }

    *this->storageLabelItems << sf::Color::White << "[ " << colorItems << this->manager->language->getFieldW("HUD", "STORAGE-ITEMS") << sf::Color::White << " ]";
    *this->storageLabelSkills << sf::Color::White << "[ " << colorSkills << this->manager->language->getFieldW("HUD", "STORAGE-SKILLS") << sf::Color::White << " ]";
    *this->storageLabelPassives << sf::Color::White << "[ " << colorPassives << this->manager->language->getFieldW("HUD", "STORAGE-PASSIVES") << sf::Color::White << " ]";

    sf::Vector2f positionStart(this->storageLabelItems->getPosition().x, this->storageLabelItems->getPosition().y + 35.f);
    int itemsCount = 0;
    int itemsLineCount = 0;
    int itemsLineSizeMax = 8;
    sf::Vector2f frameSize = sf::Vector2f(0.f, 0.f);

    for (auto& frame : this->storageFrames)
    {
        frame->setPosition(sf::Vector2f(positionStart.x + ((frame->getGlobalBounds().width + 10.f) * itemsCount),
                                        positionStart.y + ((frame->getGlobalBounds().height + 10.f) * itemsLineCount)));

        frameSize = sf::Vector2f(frame->getGlobalBounds().width, frame->getGlobalBounds().height);

        itemsCount++;

        if (itemsCount > itemsLineSizeMax)
        {
            itemsCount = 0;
            itemsLineCount++;
        }
    }

    itemsCount = 0;
    itemsLineCount = 0;

    for (auto& item : this->storageItems)
    {    
        item->model->sprite->setPosition(sf::Vector2f(positionStart.x + ((frameSize.x + 10.f) * itemsCount),
                                                      positionStart.y + ((frameSize.y + 10.f) * itemsLineCount)));

        if (item->modelStackShape != nullptr)
            item->modelStackShape->setPosition(sf::Vector2f(item->model->sprite->getPosition().x + item->model->sprite->getGlobalBounds().width * 0.95 -
                                                                       item->modelStackShape->getGlobalBounds().width,

                                                                       item->model->sprite->getPosition().y + item->model->sprite->getGlobalBounds().height * 0.95 -
                                                                       item->modelStackShape->getGlobalBounds().height));


        if (item->modelStackLabel != nullptr && item->modelStackShape != nullptr && item->item != nullptr)
        {
            item->modelStackLabel->setString(boost::lexical_cast<std::string>(item->item->stack));
            item->modelStackLabel->setPosition(sf::Vector2f(item->model->sprite->getPosition().x + item->model->sprite->getGlobalBounds().width * 0.95 -
                                                           (item->modelStackShape->getGlobalBounds().width * (0.55 + item->modelStackLabel->getString().getSize() * 0.15)),

                                                           item->model->sprite->getPosition().y + item->model->sprite->getGlobalBounds().height * 0.95 -
                                                           item->modelStackShape->getGlobalBounds().height * 1.f));
        }    

        itemsCount++;

        if (itemsCount > itemsLineSizeMax)
        {
            itemsCount = 0;
            itemsLineCount++;
        }
    }     

    return true;
}

bool Hud::updateMerchant(sf::Vector2f position)
{
    if (this->checkActiveMerchant())
        this->itemIconSelected = nullptr;

    this->merchantFrame->setPosition(sf::Vector2f(position.x + 425.f, position.y - 410.f - this->merchantFrame->getGlobalBounds().height));

    this->merchantButtonArrowLeft->sprite->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + 5.f,
                                                                    this->merchantFrame->getGlobalBounds().top - 3.f - this->merchantButtonArrowLeft->sprite->getGlobalBounds().height + this->merchantFrame->getGlobalBounds().height));

    this->merchantButtonArrowRight->sprite->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + this->merchantFrame->getGlobalBounds().width -
                                                                    this->merchantButtonArrowRight->sprite->getGlobalBounds().width - 5.f,
                                                                    this->merchantFrame->getGlobalBounds().top - 3.f - this->merchantButtonArrowRight->sprite->getGlobalBounds().height + this->merchantFrame->getGlobalBounds().height));

    this->merchantLabelPage->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + 40.f,
                                                      this->merchantFrame->getGlobalBounds().top + this->merchantFrame->getGlobalBounds().height -
                                                      this->merchantLabelPage->getGlobalBounds().height - 11.f));

    this->merchantButtonClose->sprite->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + this->merchantFrame->getGlobalBounds().width - 2.f -
                                                                this->merchantButtonClose->sprite->getGlobalBounds().width,
                                                                this->merchantFrame->getGlobalBounds().top + 2.f));

    this->merchantLabelGold->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + 10.f,
                                                      this->merchantFrame->getGlobalBounds().top + 5.f));
    
    int index = 0, subIndex = 0;
    for (auto& item : this->merchantItems)
    {
        if (item->icon == nullptr)
            continue;

        item->icon->sprite->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + 35.f + ((item->icon->sprite->getGlobalBounds().width + 50.f) * index),
                                                     this->merchantFrame->getGlobalBounds().top + 38.f + ((item->icon->sprite->getGlobalBounds().width + 48.f) * subIndex)));

        item->frame->setPosition(sf::Vector2f(this->merchantFrame->getGlobalBounds().left + 20.f + ((item->icon->sprite->getGlobalBounds().width + 50.f) * index),
                                              this->merchantFrame->getGlobalBounds().top + 38.f + ((item->icon->sprite->getGlobalBounds().width + 48.f) * subIndex)));

        item->label->setPosition(this->merchantFrame->getGlobalBounds().left + 20.f + ((item->icon->sprite->getGlobalBounds().width + 50.f) * index), item->icon->sprite->getPosition().y + item->icon->sprite->getGlobalBounds().height + 10.f);

        index++;

        if (index >= this->merchantPageLimitColumn)
        {
            index = 0;
            subIndex++;
        } 
    }

    return true;
}

bool Hud::updatePassives(float timer, sf::Vector2f position)
{
    int index = 0;
    bool passiveFound = false;
    float statusPercentValue = 0.f;
    std::string statusAnimation = "";

    for (auto& passiveFrame : this->passivesFrame)
    {
        passiveFrame->setPosition(sf::Vector2f(position.x + this->layoutPosition.passive.x +
                                        (index * (4.f + (passiveFrame->getSize().x))),
                                        position.y - this->layoutPosition.passive.y));
        index++;
    }

    index = 0;

    for (auto& passiveIcon : this->passiveIcons)
    {
        passiveIcon->icon->playAnimation("stand", 0.f, timer);
        passiveIcon->icon->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.passive.x +
                                                            (index * (4.f + (passiveIcon->icon->sprite->getTexture()->getSize().x *
                                                                             passiveIcon->icon->sprite->getScale().x))),
                                                            position.y - this->layoutPosition.passive.y));

        passiveFound = false;
        for (auto& passive : this->owner->passives)
        {
            if (passive->getId() == passiveIcon->hotkey && !passiveFound)
            {
                passiveFound = true;
                if (passive->cooldownMax >= 0.f)
                    statusPercentValue = 1 - (passive->cooldownTime / (passive->cooldownMax));
                else
                    statusPercentValue = 0.f;
                statusAnimation = "stand" + temporaryCalculatePercentual(statusPercentValue);

                float cooldownTime = passive->cooldownMax - passive->cooldownTime;
                float cooldownScale = 0.f;

                int precision = 0;
                if (cooldownTime < 5.f)
                {
                    precision = 1;
                    cooldownScale = 0.35f;
                }
                else
                {
                    precision = 0;
                    if (cooldownTime < 10.f)
                        cooldownScale = 0.8f;
                    else if (cooldownTime > 99.9f)
                        cooldownScale = 0.30f;
                    else
                        cooldownScale = 0.5f;
                }

                std::string cooldownText = TextLib::floatToString(cooldownTime, precision);

                if (cooldownTime > 0.f)
                    passiveIcon->labelCooldown->setString(cooldownText);
                else
                    passiveIcon->labelCooldown->setString("");

                passiveIcon->labelCooldown->setPosition(passiveIcon->icon->sprite->getPosition().x +
                                                        passiveIcon->icon->currentAnimation->centerPosition.x * passiveIcon->icon->sprite->getScale().x * cooldownScale,
                                                        passiveIcon->icon->sprite->getPosition().y +
                                                        (passiveIcon->icon->currentAnimation->centerPosition.y * passiveIcon->icon->sprite->getScale().y) / 2.f);
            }
        }
        passiveIcon->iconCooldown->playAnimation(statusAnimation, 0.f, timer);
        passiveIcon->iconCooldown->sprite->setPosition(sf::Vector2f(position.x + this->layoutPosition.passive.x +
                                                                   (index * (4.f + (32.f * passiveIcon->iconCooldown->sprite->getScale().x))),
                                                                   position.y - this->layoutPosition.passive.y));


        index++;
    }
    return true;
}

std::string Hud::temporaryCalculatePercentual(float percentualValue)
{
    if (percentualValue < 0.10f && percentualValue >= 0.f)
        return "0";
    else if (percentualValue >= 0.10f && percentualValue < 0.20f)
        return "1";
    else if (percentualValue >= 0.20f && percentualValue < 0.30f)
        return "2";
    else if (percentualValue >= 0.30f && percentualValue < 0.40f)
        return "3";
    else if (percentualValue >= 0.40f && percentualValue < 0.50f)
        return "4";
    else if (percentualValue >= 0.50f && percentualValue < 0.60f)
        return "5";
    else if (percentualValue >= 0.60f && percentualValue < 0.70f)
        return "6";
    else if (percentualValue >= 0.70f && percentualValue < 0.80f)
        return "7";
    else if (percentualValue >= 0.80f && percentualValue < 0.90f)
        return "8";
    else if (percentualValue >= 0.90f && percentualValue < 0.95f)
        return "9";
    else if (percentualValue >= 0.95f && percentualValue <= 1.f)
       return "10";
    else
       return "0";
}

sf::Color Hud::stringToColor(std::string value)
{
    return TextLib::stringToColor(value, this->manager);
}

void Hud::updateTooltipColor(std::string description)
{
    TextLib::updateLabelColor(this->labelTooltip, description, this->manager);
}

bool Hud::setItemStats(float value,
                       std::string fieldGroup,
                       std::string fieldName,
                       sf::Color color,
                       bool colorAllText)
{
    if (value == 0.f)
        return false;

    if (value > 0.f)
        *this->labelTooltip << color << "+ " << TextLib::floatToString(value, 2);
    else
        *this->labelTooltip << sf::Color::Red << "- " << TextLib::floatToString(value * -1.f, 2);

    if (!colorAllText)
        *this->labelTooltip << sf::Color::White;

    *this->labelTooltip << " " << this->manager->language->getFieldW(fieldGroup, fieldName) << "\n";

    return true;
}

bool Hud::createSelectionLabel()
{
    if (this->selectionLabel)
        return false;

    this->selectionLabel = new GameLabel;
    this->selectionLabel->label = new sfe::RichText;
    this->selectionLabel->label->setFont(*this->font);
    this->selectionLabel->label->setPosition(sf::Vector2f(0.f, 0.f));
    this->selectionLabel->label->setCharacterSize(this->manager->fontSizeLarge);
    this->selectionLabel->label->clear();

    return true;
}

bool Hud::destroySelectionLabel()
{
    if (this->selectionLabel)
        delete this->selectionLabel;
    this->selectionLabel = nullptr;
    return true;
}

bool Hud::updateSelectionLabel(std::wstring description, sf::Vector2f position, float height)
{
    if (!this->selectionLabel)
        return false;

    this->selectionLabel->label->clear();
    *this->selectionLabel->label << description << ":";
    this->selectionLabel->label->setPosition(sf::Vector2f(position.x + (this->manager->getWindowDimension().width / 2.f) -
                                                            (this->selectionLabel->label->getGlobalBounds().width / 2.f), position.y + height));
    
    return true;
}

bool Hud::createSkillTreeBranch()
{
    this->deleteSkillTreeBranch();

    int index = 0;
    for (auto& skillItem : this->owner->skillTree)
    {
        if (!skillItem.visible)
        {
            index++; 
            continue;
        }

        SkillTreeBranch *skillTreeBranch = new SkillTreeBranch();

        int selectedAbility = -1;
        if (index < this->owner->skillTreeChoosen.size())
            selectedAbility = this->owner->skillTreeChoosen.at(index)-1;

        skillTreeBranch->index = selectedAbility;
        skillTreeBranch->icons.clear();

        for (int skillIndex = 0; skillIndex < skillItem.skills.size(); skillIndex++)
        {
            std::string iconPath = "icon/skill/unknown";
            float scale = 1.f;

            if (selectedAbility == skillIndex)
            {
                Ability* ability = SkillPack::load(skillItem.skills[skillIndex], this->manager);
                ability->available = false;
                scale = 1.f;

                iconPath = ability->icon;
                delete ability;
            }

            Model* model = new Model(this->manager);
            model->load(iconPath, sf::Vector2f(0.f, 0.f));
            model->sprite->setScale(scale, scale);

            skillTreeBranch->icons.emplace_back(model);
        }

        this->skillTreeBranches.emplace_back(skillTreeBranch);

        index++;
    }

    return true;
}

bool Hud::deleteSkillTreeBranch()
{
    this->showSkillBranchTooltip = false;

    for (auto&& skillBranch : this->skillTreeBranches)
    {
        for (auto&& icon : skillBranch->icons)
            delete icon;

        skillBranch->icons.clear();

        delete skillBranch;
    }
        
    this->skillTreeBranches.clear();

    return true;
}

bool Hud::updateSkillTreeBranch(sf::Vector2f position)
{
    if (this->owner->skillTree.size() <= 0 || !this->layoutVisibility.skillTree)
        return false;

    this->skillTreeIcon->sprite->setPosition(sf::Vector2f(this->manager->viewPosition.x + this->layoutPosition.skillTree.x, 
                                                          this->manager->view->getSize().y + this->manager->viewPosition.y - this->layoutPosition.skillTree.y));
    this->manager->draw(*this->skillTreeIcon);

    if (this->gLabelSkillTreeBranch)
    {
        this->gLabelSkillTreeBranch->label->clear();
        *this->gLabelSkillTreeBranch->label << this->owner->player->control->getHotkeyChar(82);
        this->gLabelSkillTreeBranch->shapeBackground->setPosition(sf::Vector2f(this->skillTreeIcon->sprite->getPosition().x + this->skillTreeIcon->sprite->getGlobalBounds().width * 0.5f,
                                                                               this->skillTreeIcon->sprite->getPosition().y));
        this->gLabelSkillTreeBranch->shapeBackground->setSize(sf::Vector2f(this->gLabelSkillTreeBranch->label->getGlobalBounds().width * 1.25f,
                                                                           this->gLabelSkillTreeBranch->label->getGlobalBounds().height * 1.10f));
        this->gLabelSkillTreeBranch->shapeBackground->move(sf::Vector2f(-this->gLabelSkillTreeBranch->shapeBackground->getGlobalBounds().width / 2.f,
                                                                        -this->gLabelSkillTreeBranch->shapeBackground->getGlobalBounds().height / 2.f));
        this->gLabelSkillTreeBranch->label->setPosition(sf::Vector2f(this->gLabelSkillTreeBranch->shapeBackground->getPosition().x +
                                                                     this->gLabelSkillTreeBranch->shapeBackground->getGlobalBounds().width * 0.125f,
                                                                     this->gLabelSkillTreeBranch->shapeBackground->getPosition().y));
        this->manager->draw(*this->gLabelSkillTreeBranch->shapeBackground);
        if (this->gLabelSkillTreeBranch->icon)
            this->manager->draw(*this->gLabelSkillTreeBranch->icon);
        if (this->gLabelSkillTreeBranch->label)
            this->manager->draw(*this->gLabelSkillTreeBranch->label);
    }

    if (!this->showSkillBranchTooltip || this->showPassiveBranchTooltip)
        return false;

    sf::Vector2f positionSpace(16.f, 16.f), positionSize(32.f, 32.f), iconSize(32.f, 32.f);
    sf::Vector2f positionStart(this->skillTreeIcon->sprite->getPosition().x - 125.f, this->skillTreeIcon->sprite->getPosition().y - 64.f);
    sf::Vector2f positionCurrent = positionStart, positionLast(0.f, 0.f);
    std::vector<Model*> modelList;
    modelList.clear();
    std::vector<std::tuple<sf::Vector2f, sf::Vector2f>> lineList;
    lineList.clear();

    this->tooltipSkillTree->setSize(sf::Vector2f(0.f, positionSize.y));

    int index = 0, subIndex = 0, subIndexRecord = 0;
    for (auto& skillBranch : this->skillTreeBranches)
    {
        subIndex = 0;
        float height = 0.f;
        for (auto& model : skillBranch->icons)
        {
            positionCurrent = sf::Vector2f(positionCurrent.x + model->sprite->getGlobalBounds().width + positionSpace.x, positionCurrent.y);
            model->sprite->setPosition(positionCurrent);
            
            modelList.emplace_back(model);
            if (subIndex == skillBranch->index)
            {          
                if (index > 0)
                    lineList.emplace_back(model->getPosition(PositionRegion::prMiddle), positionLast);  

                positionLast = model->getPosition(PositionRegion::prMiddle);
            }

            subIndex++;
            height = model->sprite->getGlobalBounds().height;

            if (subIndex > subIndexRecord)
            {
                subIndexRecord = subIndex;
                this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x + model->sprite->getGlobalBounds().width + positionSpace.x, this->tooltipSkillTree->getSize().y));
            }
            
        }
         
        positionCurrent = sf::Vector2f(positionStart.x, positionCurrent.y - height - positionSpace.y);
        this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x, this->tooltipSkillTree->getSize().y + positionSize.y));
        this->tooltipSkillTree->setPosition(positionCurrent);

        index++;
    }

    this->tooltipSkillTree->setPosition(sf::Vector2f(this->tooltipSkillTree->getPosition().x + iconSize.x * 0.5f + positionSpace.x, this->tooltipSkillTree->getPosition().y + iconSize.y * 0.3f + positionSpace.y));
    this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x + positionSpace.x * 1.f, this->tooltipSkillTree->getSize().y + positionSpace.y * 3.0f));

    this->manager->draw(*this->tooltipSkillTree);

    for (auto& linePosition : lineList)
    {
        
        sf::Vertex line[] =
        {
            sf::Vertex(std::get<0>(linePosition)),
            sf::Vertex(std::get<1>(linePosition))
        };

        line->color = sf::Color::Yellow;

        this->manager->window->draw(line, 2, sf::Lines);
    }

    for (auto& model : modelList)
        this->manager->draw(*model);

    modelList.clear();

    return true;
}

bool Hud::updateSkillTreeClickPreview(sf::Vector2f position, sf::Event::MouseButtonEvent button)
{
    if (!this->showSkillTreeInfo || !this->skillTreeIcon || !this->passiveTreeIcon)
        return false;

    bool found = false;
    for (auto& skillTreeItem : this->skillTreeItems)
        if (skillTreeItem.icon->sprite->getGlobalBounds().contains(position.x, position.y))
            return true;

    return false;
}

bool Hud::toggleSkillTreeBranch()
{
    if (!this->skillTreeIcon)
        return false;
    
    this->showSkillBranchTooltip = !this->showSkillBranchTooltip;
    this->showPassiveBranchTooltip = false;
    return true;
}

bool Hud::togglePassiveTreeBranch()
{
    if (!this->passiveTreeIcon)
        return false;

    this->showSkillBranchTooltip = false;
    this->showPassiveBranchTooltip = !this->showPassiveBranchTooltip;

    return true;
}

bool Hud::showHelpTooltip()
{
    this->manager->addMessageBox(MessageBoxType::mbtInfo, 
                                 this->manager->language->getField("HELP", "CAPTION"),
                                 this->manager->language->getField("HELP", "DESCRIPTION"));
    return true;
}

bool Hud::updateSkillTreeClick(sf::Vector2f position, sf::Event::MouseButtonEvent button)
{
    if (!this->showSkillTreeInfo || !this->skillTreeIcon || !this->passiveTreeIcon)
        return false;

    bool found = false;

    for (auto& skillTreeItem : this->skillTreeItems)
        if (skillTreeItem.icon->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            if (skillTreeItem.ability)
            {
                this->owner->loadAbility(skillTreeItem.abilityName);
                this->owner->skillTreeChoosen.emplace_back(skillTreeItem.index);
            }
            else if (skillTreeItem.passive)
            {
                this->owner->loadPassive(skillTreeItem.abilityName, false, true);
                this->owner->passiveTreeChoosen.emplace_back(skillTreeItem.index);
            }

            this->loaded = false;
            this->firstTime = false;

            found = true;

            break;
        }

    if (found)
    {
        this->skillTreeClear();
        this->checkSkillTree();
        return true;
    }
    
    return false;
}

bool Hud::skillTreeClear()
{
    this->showSkillTree = false;
    this->showSkillTreeTooltip = false;
    this->showSkillTreeInfo = false;
    this->destroySelectionLabel();

    for (auto& skillTreeItem : this->skillTreeItems)
    {
        if (skillTreeItem.ability)
        {
            this->manager->delAbility(*skillTreeItem.ability);
            skillTreeItem.ability = nullptr;
        }
        if (skillTreeItem.passive)
        {
            this->manager->delPassive(*skillTreeItem.passive);
            skillTreeItem.passive = nullptr;
        }
            
        delete skillTreeItem.icon;
    }

    this->skillTreeItems.clear();

    return true;
}

bool Hud::updateSkillTree(sf::Vector2f position)
{
    if (!this->showSkillTree || !this->showSkillTreeInfo)
        return false;

    this->labelMapCaption->setFillColor(sf::Color(this->labelMapCaption->getFillColor().r, this->labelMapCaption->getFillColor().g, this->labelMapCaption->getFillColor().b, 0));

    this->showSkillTreeTooltip = false;

    this->tooltipSkillTreeChoose->setSize(sf::Vector2f(0.f, 64.f));
    
    std::string skillTreeCaption = "SKILLTREE-CHOOSE";

    if (this->skillTreeItems.size() > 0)
    {
        this->tooltipSkillTreeChoose->setPosition(sf::Vector2f(this->manager->viewPosition.x + this->skillTreeItems.at(0).position.x - 16.f, this->manager->viewPosition.y + this->skillTreeItems.at(0).position.y - 16.f));
        if (this->skillTreeItems.at(0).passive)
            skillTreeCaption = "PASSIVETREE-CHOOSE";
    }   

    this->updateSelectionLabel(this->manager->language->getFieldW("HUD", skillTreeCaption), sf::Vector2f(this->manager->viewPosition.x + 30.f, this->manager->viewPosition.y + 150.f), 25.f);
    if (this->selectionLabel)
        this->manager->draw(*this->selectionLabel->label);

    for (auto& skillTreeItem : this->skillTreeItems)
    {   
        skillTreeItem.icon->sprite->setPosition(sf::Vector2f(this->manager->viewPosition.x + skillTreeItem.position.x, this->manager->viewPosition.y + skillTreeItem.position.y));
        this->tooltipSkillTreeChoose->setSize(sf::Vector2f(this->tooltipSkillTreeChoose->getSize().x + std::stoi(constant::getField(this->manager->constantList, "SKILLTREE-LINE-DISTANCE")), this->tooltipSkillTreeChoose->getSize().y));

        if (skillTreeItem.icon->sprite->getGlobalBounds().contains(position.x, position.y) && !this->showSkillTreeTooltip)
        {
            this->labelTooltip->clear();
            if (skillTreeItem.ability)
            {
                *this->labelTooltip << sf::Color::Cyan << TextLib::stringToWideString(skillTreeItem.ability->caption) << "\n"; 

                if (skillTreeItem.ability->cooldownMax > 0.f)
                    *this->labelTooltip << sf::Color::Yellow << this->textCooldownTime << ": " <<
                                        sf::Color::White << skillTreeItem.ability->getField("cooldown") << " " <<
                                        this->textCooldownSeconds << ". \n";               

                this->updateTooltipColor(this->descriptionLoader(skillTreeItem.ability, nullptr, nullptr));
            }
            else if (skillTreeItem.passive)
            {
                *this->labelTooltip << sf::Color::Cyan << TextLib::stringToWideString(skillTreeItem.passive->caption) << "\n";
                                       

                if (skillTreeItem.passive->cooldownMax > 0.f)
                    *this->labelTooltip << sf::Color::Yellow << this->textCooldownTime << ": " <<
                                           sf::Color::White << skillTreeItem.passive->getField("cooldown") << " " <<
                                           this->textCooldownSeconds << ". \n";

                this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, skillTreeItem.passive));
            }
            
            *this->labelTooltip << "\n";

            this->labelTooltip->setPosition(skillTreeItem.icon->sprite->getGlobalBounds().left, skillTreeItem.icon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height); 
            this->showSkillTreeTooltip = true;
        }
    }

    this->manager->draw(*this->tooltipSkillTreeChoose);
    for (auto& skillTreeItem : this->skillTreeItems)
        this->manager->draw(*skillTreeItem.icon);
    
    return true;
}

bool Hud::checkSkillTree()
{
    if (this->owner->skillTree.size() <= 0)
    {
        this->checkPassiveTree();
        return false;
    }

    bool skillTreeFound = false;
    int skillTreeSelected = this->owner->skillTreeChoosen.size(), skillTreeIndex = 0;

    for (auto& skillTreeItem : this->owner->skillTree)
    {
        if (this->owner->stats->level >= skillTreeItem.levelRequired)
        {
            skillTreeIndex++;
            if (skillTreeSelected < skillTreeIndex)
            {
                this->skillTreeClear();
                this->createSelectionLabel();      

                int limitX = std::stoi(constant::getField(this->manager->constantList, "SKILLTREE-LINE-LIMIT")),
                    limitXIndex = 0,
                    spaceBetweenIconX = std::stoi(constant::getField(this->manager->constantList, "SKILLTREE-LINE-DISTANCE")),
                    iconSize = 32.f,
                    index = 0;
               
                for (auto& skill : skillTreeItem.skills)
                {
                    float initialX = 80.f + this->manager->getWindowDimension().width / 2.f - (((skillTreeItem.skills.size() * spaceBetweenIconX) + (iconSize * skillTreeItem.skills.size())) / 1.33f);
                    sf::Vector2f position(initialX, 215.f), spaceBetweenIcons(spaceBetweenIconX * (limitXIndex + 1), 16.f);

                    Ability* ability = SkillPack::load(skill, this->manager);
                    ability->loadLanguage();
                    ability->available = false;
                    ability->unit = nullptr;

                    this->manager->addAbility(*ability);

                    Model* model = new Model(this->manager);
                    model->load(ability->icon, position);

                    limitXIndex++;
                    index++;
                    if (limitXIndex > limitX)
                    {
                        limitXIndex = 0;
                        position.y += spaceBetweenIcons.y + model->sprite->getGlobalBounds().height;
                    }
                    else
                        position.x += spaceBetweenIcons.x + model->sprite->getGlobalBounds().width;

                    this->skillTreeItems.emplace_back(SkillTreeItemIcon{ model, ability, nullptr, position, index, skill });
                }

                this->showSkillTree = true;
                this->showSkillTreeInfo = false;
                break;
            }
        }
    }

    if (!this->showSkillTree)
        this->checkPassiveTree();

    return true;
}

bool Hud::checkPassiveTree()
{
    if (this->owner->passiveTree.size() <= 0)
        return false;

    bool passiveTreeFound = false;
    int passiveTreeSelected = this->owner->passiveTreeChoosen.size(), passiveTreeIndex = 0;

    for (auto& passiveTreeItem : this->owner->passiveTree)
    {
        if (this->owner->stats->level >= passiveTreeItem.levelRequired)
        {
            passiveTreeIndex++;
            if (passiveTreeSelected < passiveTreeIndex)
            {
                this->skillTreeClear();
                this->createSelectionLabel();

                int limitX = std::stoi(constant::getField(this->manager->constantList, "SKILLTREE-LINE-LIMIT")),
                    limitXIndex = 0,
                    spaceBetweenIconX = std::stoi(constant::getField(this->manager->constantList, "SKILLTREE-LINE-DISTANCE")),
                    iconSize = 32.f,
                    index = 0;

                for (auto& passive : passiveTreeItem.skills)
                {
                    float initialX = (passiveTreeItem.skills.size() == limitX ? 40.f : 0.f) + this->manager->getWindowDimension().width / 2.f - ((((passiveTreeItem.skills.size() * spaceBetweenIconX) * 0.5f) + (iconSize * passiveTreeItem.skills.size())) / 1.33f);
                    sf::Vector2f position(initialX, 215.f), spaceBetweenIcons(spaceBetweenIconX * (limitXIndex + 1), 16.f);

                    Passive* passiveLoaded = PassivePack::load(passive, this->manager);
                    passiveLoaded->unit = nullptr;
                    passiveLoaded->available = false;
                    passiveLoaded->loadLanguage();

                    this->manager->addPassive(*passiveLoaded);

                    Model* model = new Model(this->manager);
                    model->load(passiveLoaded->icon, position);

                    limitXIndex++;
                    index++;
                    if (limitXIndex > limitX)
                    {
                        limitXIndex = 0;
                        position.y += spaceBetweenIcons.y + model->sprite->getGlobalBounds().height;
                    }
                    else
                        position.x += spaceBetweenIcons.x + model->sprite->getGlobalBounds().width;

                    this->skillTreeItems.emplace_back(SkillTreeItemIcon{ model, nullptr, passiveLoaded, position, index, passive });
                }

                this->showSkillTree = true;
                this->showSkillTreeInfo = false;
                break;
            }
        }
    }

    return true;
}

bool Hud::updatePassiveTreeBranch(sf::Vector2f position)
{
    if (this->owner->passiveTree.size() <= 0 || !this->layoutVisibility.passiveTree)
        return false;

    this->passiveTreeIcon->sprite->setPosition(sf::Vector2f(this->manager->viewPosition.x + this->layoutPosition.passiveTree.x,
                                                            this->manager->view->getSize().y + this->manager->viewPosition.y - this->layoutPosition.passiveTree.y));
    this->manager->draw(*this->passiveTreeIcon);

    if (this->gLabelPassiveTreeBranch)
    {
        this->gLabelPassiveTreeBranch->label->clear();
        *this->gLabelPassiveTreeBranch->label << this->owner->player->control->getHotkeyChar(83);
        this->gLabelPassiveTreeBranch->shapeBackground->setPosition(sf::Vector2f(this->passiveTreeIcon->sprite->getPosition().x + this->passiveTreeIcon->sprite->getGlobalBounds().width * 0.5f,
                                                                               this->passiveTreeIcon->sprite->getPosition().y));
        this->gLabelPassiveTreeBranch->shapeBackground->setSize(sf::Vector2f(this->gLabelPassiveTreeBranch->label->getGlobalBounds().width * 1.25f,
                                                                           this->gLabelPassiveTreeBranch->label->getGlobalBounds().height * 1.10f));
        this->gLabelPassiveTreeBranch->shapeBackground->move(sf::Vector2f(-this->gLabelPassiveTreeBranch->shapeBackground->getGlobalBounds().width / 2.f,
                                                                        -this->gLabelPassiveTreeBranch->shapeBackground->getGlobalBounds().height / 2.f));
        this->gLabelPassiveTreeBranch->label->setPosition(sf::Vector2f(this->gLabelPassiveTreeBranch->shapeBackground->getPosition().x +
                                                                     this->gLabelPassiveTreeBranch->shapeBackground->getGlobalBounds().width * 0.125f,
                                                                     this->gLabelPassiveTreeBranch->shapeBackground->getPosition().y));
        this->manager->draw(*this->gLabelPassiveTreeBranch->shapeBackground);
        if (this->gLabelPassiveTreeBranch->icon)
            this->manager->draw(*this->gLabelPassiveTreeBranch->icon);
        if (this->gLabelPassiveTreeBranch->label)
            this->manager->draw(*this->gLabelPassiveTreeBranch->label);
    }

    if (!this->showPassiveBranchTooltip || this->showSkillBranchTooltip)
        return false;

    sf::Vector2f positionSpace(16.f, 16.f), positionSize(32.f, 32.f), iconSize(32.f, 32.f);
    sf::Vector2f positionStart(this->passiveTreeIcon->sprite->getPosition().x - 160.f, this->passiveTreeIcon->sprite->getPosition().y - 64.f);
    sf::Vector2f positionCurrent = positionStart, positionLast(0.f, 0.f);
    std::vector<Model*> modelList;
    modelList.clear();
    std::vector<std::tuple<sf::Vector2f, sf::Vector2f>> lineList;
    lineList.clear();

    this->tooltipSkillTree->setSize(sf::Vector2f(0.f, positionSize.y));

    int index = 0, subIndex = 0, subIndexRecord = 0;
    for (auto& passiveBranch : this->passiveTreeBranches)
    {
        subIndex = 0;
        float height = 0.f;
        for (auto& model : passiveBranch->icons)
        {
            positionCurrent = sf::Vector2f(positionCurrent.x + model->sprite->getGlobalBounds().width + positionSpace.x, positionCurrent.y);
            model->sprite->setPosition(positionCurrent);

            modelList.emplace_back(model);
            if (subIndex == passiveBranch->index)
            {
                if (index > 0)
                    lineList.emplace_back(model->getPosition(PositionRegion::prMiddle), positionLast);

                positionLast = model->getPosition(PositionRegion::prMiddle);
            }

            subIndex++;
            height = model->sprite->getGlobalBounds().height;

            if (subIndex > subIndexRecord)
            {
                subIndexRecord = subIndex;
                this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x + model->sprite->getGlobalBounds().width + positionSpace.x, this->tooltipSkillTree->getSize().y));
            }

        }

        positionCurrent = sf::Vector2f(positionStart.x, positionCurrent.y - height - positionSpace.y);
        this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x, this->tooltipSkillTree->getSize().y + positionSize.y));
        this->tooltipSkillTree->setPosition(positionCurrent);

        index++;
    }

    this->tooltipSkillTree->setPosition(sf::Vector2f(this->tooltipSkillTree->getPosition().x + iconSize.x * 0.5f + positionSpace.x, this->tooltipSkillTree->getPosition().y + iconSize.y * 0.3f + positionSpace.y));
    this->tooltipSkillTree->setSize(sf::Vector2f(this->tooltipSkillTree->getSize().x + positionSpace.x * 1.f, this->tooltipSkillTree->getSize().y + positionSpace.y * 5.0f));

    this->manager->draw(*this->tooltipSkillTree);

    for (auto& linePosition : lineList)
    {

        sf::Vertex line[] =
        {
            sf::Vertex(std::get<0>(linePosition)),
            sf::Vertex(std::get<1>(linePosition))
        };

        line->color = sf::Color::Yellow;

        this->manager->window->draw(line, 2, sf::Lines);
    }

    for (auto& model : modelList)
        this->manager->draw(*model);

    modelList.clear();

    return true;
}

bool Hud::createPassiveTreeBranch()
{
    this->deletePassiveTreeBranch();

    int index = 0;
    for (auto& passiveItem : this->owner->passiveTree)
    {
        if (!passiveItem.visible)
        {
            index++;
            continue;
        }

        SkillTreeBranch* passiveTreeBranch = new SkillTreeBranch();

        int selectedAbility = -1;
        if (index < this->owner->passiveTreeChoosen.size())
            selectedAbility = this->owner->passiveTreeChoosen.at(index) - 1;

        passiveTreeBranch->index = selectedAbility;
        passiveTreeBranch->icons.clear();

        for (int passiveIndex = 0; passiveIndex < passiveItem.skills.size(); passiveIndex++)
        {
            std::string iconPath = "icon/skill/unknown";
            float scale = 1.f;

            if (selectedAbility == passiveIndex)
            {
                Passive* passiveLoaded = PassivePack::load(passiveItem.skills[passiveIndex]);
                passiveLoaded->available = false;
                scale = 1.f;

                iconPath = passiveLoaded->icon;
                delete passiveLoaded;
            }

            Model* model = new Model(this->manager);
            model->load(iconPath, sf::Vector2f(0.f, 0.f));
            model->sprite->setScale(scale, scale);

            passiveTreeBranch->icons.emplace_back(model);
        }

        this->passiveTreeBranches.emplace_back(passiveTreeBranch);

        index++;
    }

    return true;
}

bool Hud::deletePassiveTreeBranch()
{
    this->showPassiveBranchTooltip = false;

    for (auto&& passiveBranch : this->passiveTreeBranches)
    {
        for (auto&& icon : passiveBranch->icons)
            delete icon;

        passiveBranch->icons.clear();

        delete passiveBranch;
    }

    this->passiveTreeBranches.clear();

    return true;
}

bool Hud::updateStorageList()
{
    if (!this->storageEnabled)
        return false;

    this->sellConfirmationPoint = nullptr;

    for (auto& item : this->storageItems)
        delete item;

    this->storageItems.clear();

    switch (this->storageActiveIndex)
    {
        case (0):
        {
            for (auto& item : this->owner->player->storage->listItems)
            {
                Model* model = new Model(this->manager);
                model->load(item->icon, sf::Vector2f(0.f, 0.f), ModelDivision::mdDefault);
                model->sprite->setScale(layoutScale.item, layoutScale.item);
                model->name = item->getName();

                sf::CircleShape* shapeStack = nullptr;
                sf::Text* labelStack = nullptr;

                if (item->consumible)
                {
                    shapeStack = new sf::CircleShape(8.f);
                    shapeStack->setFillColor(sf::Color(100, 100, 100, 200));

                    labelStack = new sf::Text();
                    labelStack->setFont(*this->font);
                    labelStack->setPosition(sf::Vector2f(0.f, 0.f));
                    labelStack->setCharacterSize(this->manager->fontSizeVeryTiny);
                    labelStack->setString(boost::lexical_cast<std::string>(item->stack));
                }

                this->storageItems.emplace_back(new StorageIcon(model, shapeStack, labelStack, item));
            }

            break;
        }

        case (1):
        {
            for (auto& ability : this->owner->player->storage->listAbilities)
            {
                Model* model = new Model(this->manager);
                model->load(ability->icon, sf::Vector2f(0.f, 0.f), ModelDivision::mdDefault);
                model->sprite->setScale(layoutScale.skill, layoutScale.skill);
                model->name = ability->getName();
                this->storageItems.emplace_back(new StorageIcon(model, nullptr, nullptr, nullptr));
            }

            break;
        }

        case (2):
        {
            for (auto& passive : this->owner->player->storage->listPassives)
            {
                Model* model = new Model(this->manager);
                model->load(passive->icon, sf::Vector2f(0.f, 0.f), ModelDivision::mdDefault);
                model->sprite->setScale(layoutScale.passive, layoutScale.passive);
                model->name = passive->getName();
                this->storageItems.emplace_back(new StorageIcon(model, nullptr, nullptr, nullptr));
            }

            break;
        }
    }

    return true;
}

bool Hud::updateOnClick(sf::Vector2f position, sf::Event::MouseButtonEvent button)
{
    bool activated = false;

    if (!activated)
        activated = this->chooseSelectSubclass(position);
    if (!activated)
        activated = this->updateStorageClick(position, button);
    if (!activated)
        activated = this->updateMerchantsClick(position, button);

    if (this->updateSkillTreeClickPreview(position, button))
    {
        activated = true;
        this->manager->clientFreezeClick = true;
    }
    
    return activated;
}

bool Hud::searchNearestInteraction()
{
    if (!this->owner || this->manager->currentGameEvent != CurrentGameEvent::cgeStage)
        return false;

    float distanceRange = -1.f, labelHeight = 1.f;
    sf::Vector2f positionLabel(0.f, 0.f);
    Model* target = nullptr;
    for (auto& merchant : this->manager->merchants)
        if (merchant->checkDistance(this->owner))
            if ((MathLib::getDistance(this->owner->model->getPosition(PositionRegion::prCenter), merchant->model->getPosition(PositionRegion::prCenter)) < distanceRange || distanceRange == -1.f) &&
                this->owner->sight->entitySighted(merchant->model->sprite->getGlobalBounds(), this->owner->model->getPosition(PositionRegion::prSight)))
            {
                this->positionInteract = merchant->model->getPosition(PositionRegion::prCenter);
                distanceRange = MathLib::getDistance(this->owner->model->getPosition(PositionRegion::prCenter), merchant->model->getPosition(PositionRegion::prCenter));

                positionLabel = merchant->model->getPosition(PositionRegion::prTop);
                labelHeight = 1.2f;

                this->gLabelInteract->label->clear();
                merchant->angle = MathLib::getAngle(merchant->model->getPosition(PositionRegion::prDefault), this->owner->model->getPosition(PositionRegion::prDefault));
                target = merchant->model;
                
            }

    if (distanceRange == -1.f)
        for (auto& unit : this->manager->units)
            if (unit->npc && unit->dialog)
            {
                float distanceUnit = MathLib::getDistance(this->owner->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter));
                if ((distanceUnit < distanceRange || distanceRange == -1.f) && distanceUnit <= 150.f &&
                     this->owner->sight->entitySighted(unit->model->sprite->getGlobalBounds(), this->owner->model->getPosition(PositionRegion::prSight)))
                {
                    this->positionInteract = unit->model->getPosition(PositionRegion::prCenter);
                    distanceRange = MathLib::getDistance(this->owner->model->getPosition(PositionRegion::prCenter), unit->model->getPosition(PositionRegion::prCenter));

                    positionLabel = unit->model->getPosition(PositionRegion::prTop);
                    labelHeight = 1.2f;

                    this->gLabelInteract->label->clear();
                    
                    if (unit->movement->getMoving())
                        unit->movement->setAngle(MathLib::getAngle(unit->model->getPosition(PositionRegion::prDefault), this->owner->model->getPosition(PositionRegion::prDefault)));

                    target = unit->model;

                }
            }
                

    this->gLabelInteract->active = (distanceRange > -1.f);

    if (this->gLabelInteract->active)
    {
        this->gLabelInteract->label->setPosition(positionLabel);
        this->gLabelInteract->label->clear();
        *this->gLabelInteract->label << sf::Color::Yellow << "!";
        this->gLabelInteract->label->move(sf::Vector2f(-this->gLabelInteract->label->getGlobalBounds().width, -this->gLabelInteract->label->getGlobalBounds().height * labelHeight));

        if (target)
        {
            this->labelUnitTip->setPosition(target->getPosition(PositionRegion::prDefault).x,
                                            target->getPosition(PositionRegion::prDefault).y + target->sprite->getGlobalBounds().height);
                
            this->labelUnitTip->clear();
            *this->labelUnitTip << sf::Color(255,255,255,200) << constant::getFieldW(this->manager->constantList, "INTERACT", "HUD");
        }
    }   

    return true;
}

bool Hud::openStorage()
{
    if (this->storageEnabled)
        return false;

    this->manager->playSound("hud/zipper-open");
    this->storageEnabled = true;
    this->updateStorageList();

    return true;
}

bool Hud::closeStorage()
{
    this->setSellConfirmationPosition(nullptr);
    this->manager->playSound("hud/zipper-close");
    this->storageEnabled = false; 
    this->checkWeaponSwapHint();
    this->checkCurrentFood();
    return true;
}

bool Hud::updateStorageClick(sf::Vector2f position, sf::Event::MouseButtonEvent button)
{
    bool rightClick = (this->owner->player->control->recognizeButton(button) == 1);
    
    if (this->owner->player->control->recognizeButton(button) != 0 && !rightClick)
        return false;

    if (!this->storageEnabled)
        return false;

    if ((this->storageLabelClose->getGlobalBounds().contains(position.x, position.y)) || (this->storageButton->sprite->getGlobalBounds().contains(position.x, position.y)))
    {
        this->closeStorage();
        return true;
    }

    if (this->storageLabelItems->getGlobalBounds().contains(position.x, position.y) && this->storageActiveIndex != 0)
    {
        this->storageActiveIndex = 0;
        this->updateStorageList();
        return true;
    }
    if (this->manager->globalSettings.storageAbilityPassive)
    {
        if (this->storageLabelSkills->getGlobalBounds().contains(position.x, position.y) && this->storageActiveIndex != 1)
        {
            this->storageActiveIndex = 1;
            this->updateStorageList();
            return true;
        }

        if (this->storageLabelPassives->getGlobalBounds().contains(position.x, position.y) && this->storageActiveIndex != 2)
        {
            this->storageActiveIndex = 2;
            this->updateStorageList();
            return true;
        }
    }

    for (auto& item : this->storageItems)
        if (item->model->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            switch (this->storageActiveIndex)
            {
                case (0):
                {
                    for (auto& itemIndex : this->owner->player->storage->listItems)
                        if (itemIndex->getName() == item->model->name)
                        {
                            if (this->checkActiveMerchant())
                            {
                                if (item->model->sprite->getGlobalBounds().intersects(this->sellConfirmationIcon->sprite->getGlobalBounds()))
                                {
                                    if (this->merchant->sell((Item*)itemIndex))
                                    {
                                        this->setSellConfirmationPosition(nullptr);
                                        if (!this->merchant->stackSell)
                                            this->owner->player->storage->removeItem(itemIndex, nullptr, nullptr, nullptr);
                                    }    
                                }
                                else
                                    this->setSellConfirmationPosition(item->model);
                                                                  
                            }
                            else
                            {   
                                itemIndex->picked = false;
                                itemIndex->dropped = false;
                                itemIndex->pickable = true;
                                Item* itemDropped = itemIndex;
                                
                                bool itemDropGround = !itemIndex->pick(this->owner->inventory);
                                if (itemDropGround)
                                {
                                    itemIndex->inventory = this->owner->inventory;

                                    itemDropped = itemIndex->drop(true);

                                    if (itemDropped == itemIndex)
                                    {
                                        itemIndex->oldOwner = this->owner;
                                        itemIndex->dropped = true;
                                    }
                                    else
                                    {
                                        itemIndex->picked = true;
                                    }
                                }

                                itemDropped->move(sf::Vector2f(this->owner->model->getPosition(PositionRegion::prCenter)));

                                if (itemDropped == itemIndex)
                                    this->owner->player->storage->removeItem(itemIndex, nullptr, nullptr, nullptr);

                                itemDropped->setBounce();
                            }
                            break;
                        }
                    break;
                }
                case (1):
                {
                    for (auto& itemIndex : this->owner->player->storage->listAbilities)
                        if (itemIndex->getName() == item->model->name)
                        {
                            this->owner->player->storage->removeItem(nullptr, itemIndex, nullptr, this->owner);
                            break;
                        }

                    break;
                }
                case (2):
                {
                    for (auto& itemIndex : this->owner->player->storage->listPassives)
                        if (itemIndex->getName() == item->model->name)
                        {
                            this->owner->player->storage->removeItem(nullptr, nullptr, itemIndex, this->owner);
                            break;
                        }

                    break;
                }
            }

            this->checkWeaponSwapHint();
            this->checkCurrentFood();
  
            return true;
        }


    if (this->storageActiveIndex == 1)
        for (auto& skillIcon : this->skillIcons)
            if (skillIcon->icon->sprite->getGlobalBounds().contains(sf::Vector2f(position.x, position.y)))
            {  
                bool abilitySuccess = this->owner->player->storage->addItem(nullptr, skillIcon->ability, nullptr, nullptr);
                
                if (abilitySuccess)
                {
                    std::vector<Ability*> abilities = this->owner->abilities;
                    this->owner->abilities.clear();
                    
                    for (auto& ability : abilities)
                        if (ability != skillIcon->ability)
                            this->owner->abilities.emplace_back(ability);
 
                    this->loadSkills(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
                    this->owner->updateBuffs();
                }     

                return true;
            }

    if (this->storageActiveIndex == 2)
        for (auto& passiveIcon : this->passiveIcons)
            if (passiveIcon->icon->sprite->getGlobalBounds().contains(sf::Vector2f(position.x, position.y)))
            {
                bool passiveSuccess = this->owner->player->storage->addItem(nullptr, nullptr, passiveIcon->passive, nullptr);

                if (passiveSuccess)
                {
                    this->owner->passives.remove(passiveIcon->passive);
                    this->loadPassives(sf::Vector2f(this->manager->viewPosition.x, this->manager->view->getSize().y + this->manager->viewPosition.y));
                }

                return true;
            }

    this->checkWeaponSwapHint();
    this->checkCurrentFood();

    return (this->storageFrame->getGlobalBounds().contains(sf::Vector2f(position.x, position.y)));
}

bool Hud::updateMerchantsClick(sf::Vector2f position, sf::Event::MouseButtonEvent button)
{
    if (this->owner->movement->getMoving() || button.button != sf::Mouse::Left || (this->showSkillTree && this->showSkillTreeInfo))
        return false;

    bool active = false;

    if (!(this->checkActiveMerchant() && this->merchantFrame->getGlobalBounds().contains(position)) && button.button == sf::Mouse::Left)
        for (auto& merchant : this->manager->merchants)
            if (!active && merchant->model->sprite->getGlobalBounds().contains(position.x, position.y) && (merchant->checkDistance(this->owner)) )
            {
                merchant->open(this->owner);
                active = true;
                return true;
                break;
            }
    
    if (this->checkActiveMerchant() && !active)
    {
        active = (this->merchantFrame->getGlobalBounds().contains(position.x, position.y));

        if (this->merchantButtonArrowRight->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->merchant->updatePage(1);
            return true;
        }   

        if (this->merchantButtonArrowLeft->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->merchant->updatePage(-1);
            return true;
        } 

        if (this->merchantButtonClose->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->setSellConfirmationPosition(nullptr);
            this->merchant->close();
            return true;
        }

        bool itemFound = false;
        for (auto& item : this->merchantItems)
            if (item->icon->sprite->getGlobalBounds().contains(position.x, position.y) || item->label->getGlobalBounds().contains(position.x, position.y))
            {
                itemFound = true;
                this->setSellConfirmationPosition(nullptr);
                this->merchant->buy(item->name);
                break;
            }

        if (!itemFound)
            for (auto& item : this->itemIcons)
                if (item->icon->sprite->getGlobalBounds().contains(position.x, position.y))
                {
                    itemFound = true;
                    if (item->icon->sprite->getGlobalBounds().intersects(this->sellConfirmationIcon->sprite->getGlobalBounds()))
                    {
                        this->merchant->sell(item->item);
                        this->setSellConfirmationPosition(nullptr);
                        this->checkWeaponSwapHint();
                        this->checkCurrentFood();
                    }
                    else
                        this->setSellConfirmationPosition(item->icon);

                    break;
                }
    }
        
    return active;
}

bool Hud::updateTooltipSkill(sf::Vector2f position)
{
    this->updateHudAbilityIcon(this->skillIconMovementAbility);

    for (auto &skillIcon : this->skillIcons)
    {
        this->updateHudAbilityIcon(skillIcon);
        if (skillIcon->icon->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->labelTooltip->clear();
            if (!skillIcon->ability->available || skillIcon->ability->blocked)
                *this->labelTooltip << sf::Color::Red << "[" << this->textAbilityDisabled << "]\n";
            else if (this->owner->disabled)
                *this->labelTooltip << sf::Color::Red << "[" << this->textAbilityDisabled << "]\n";

            *this->labelTooltip << sf::Color::Cyan << TextLib::stringToWideString(skillIcon->caption) << "\n" <<
                                   sf::Color::Yellow << this->textCooldownTime << ": " <<
                                   sf::Color::White << skillIcon->ability->getField("cooldown") << " " <<
                                   this->textCooldownSeconds << ". \n";

            if (skillIcon->ability->energyCost > 0.f)
                *this->labelTooltip << sf::Color(100,100,255,255) << this->textEnergyCost << ": " <<
                                       sf::Color::White << skillIcon->ability->getField("energy-cost") << "\n";

            if (skillIcon->ability->hudPassiveAfter)
            {
                this->updateTooltipColor(this->descriptionLoader(skillIcon->ability, nullptr));
                *this->labelTooltip << "\n";
            }      

            bool passiveTooltip = false, passiveExtraFields = true;
            for (auto& passive : skillIcon->ability->passives)
            {
                if (passive->description == "")
                    continue;

                passiveExtraFields = passive->subPassiveExtraFields;

                if (skillIcon->ability->hudPassiveAfter)
                    *this->labelTooltip << "\n";
                if (passive->subPassiveExtraFields)
                    *this->labelTooltip << sf::Color(120, 180, 255, 255) << constant::getFieldW(this->manager->constantList, "PASSIVE", "HUD") << ": ";

                *this->labelTooltip << sf::Color::White;

                if (passive->subPassiveExtraFields && passive->cooldownMax > 0.f)
                    *this->labelTooltip << " " << sf::Color(120, 185, 255, 255) << this->textCooldownTime << ": " <<
                    sf::Color::White << passive->getField("cooldown") << " " <<
                    this->textCooldownSeconds << ". ";

                this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, passive));
                passiveTooltip = true;

                if (!skillIcon->ability->hudPassiveAfter)
                    *this->labelTooltip << "\n\n";
            }

            if (!skillIcon->ability->hudPassiveAfter)
            {
                if (skillIcon->ability->passives.size() > 0  && passiveTooltip && passiveExtraFields)
                    *this->labelTooltip << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "ACTIVATE", "HUD") << ": ";

                this->updateTooltipColor(this->descriptionLoader(skillIcon->ability, nullptr));
            }  

            this->labelTooltip->setPosition(skillIcon->icon->sprite->getGlobalBounds().left,

                                            skillIcon->icon->sprite->getGlobalBounds().top -
                                            this->labelTooltip->getGlobalBounds().height);
            return true;
        }
    }

    return false;
}

bool Hud::updateTooltipPassive(sf::Vector2f position)
{
    for (auto& skillIcon : this->passiveIcons)
    {
        this->updateHudAbilityIcon(skillIcon);
        if (skillIcon->icon->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->labelTooltip->clear();
                
            *this->labelTooltip << sf::Color::Green << TextLib::stringToWideString(skillIcon->caption) << "\n";
                
            if (skillIcon->passive->getField("cooldown") != "0.00")
                *this->labelTooltip << sf::Color::Yellow << this->textCooldownTime << ": " <<
                                        sf::Color::White << skillIcon->passive->getField("cooldown") << " " <<
                                        this->textCooldownSeconds << ". \n";

            this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, skillIcon->passive));

            for (auto& subPassive : skillIcon->passive->passives)
            {
                *this->labelTooltip << "\n\n";

                *this->labelTooltip << sf::Color::White;

                this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, subPassive));

                if (subPassive->cooldownMax > 0.f)
                    *this->labelTooltip << " " << sf::Color(120, 185, 255, 255) << this->textCooldownTime << ": " <<
                    sf::Color::White << subPassive->getField("cooldown") << " " <<
                    this->textCooldownSeconds << ". ";
            }

            this->labelTooltip->setPosition(skillIcon->icon->sprite->getGlobalBounds().left,
                                            skillIcon->icon->sprite->getGlobalBounds().top -
                                            this->labelTooltip->getGlobalBounds().height);

            return true;
        }
    }

    return false;
}

bool Hud::updateTooltipItem(sf::Vector2f position)
{
    for (auto& itemIcon : this->itemIcons)
        if (itemIcon->icon->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            this->updateItemTooltip(itemIcon->item, itemIcon->icon, position);
            return true;
            break;
        }

    return false;
}

bool Hud::updateTooltipMerchant(sf::Vector2f position)
{
    if (!this->checkActiveMerchant())
        return false;

    for (auto& itemIcon : this->merchantItems)
        if ((itemIcon->icon->sprite->getGlobalBounds().contains(position.x, position.y) || itemIcon->label->getGlobalBounds().contains(position.x, position.y)))
        {
            for (auto& item : this->merchant->stockList)
                if (item->getName() == itemIcon->name)
                {
                    this->updateItemTooltip((Item*)item, itemIcon->icon, position);
                    return true;
                    break;
                }
            break;
        }

    return false;
}

bool Hud::updateTooltipStorage(sf::Vector2f position)
{
    if (!this->storageEnabled)
        return false;

    switch (this->storageActiveIndex)
    {
        case (0):
        {
            for (auto& itemIcon : this->storageItems)
                if (itemIcon->model->sprite->getGlobalBounds().contains(position.x, position.y))
                {
                    for (auto& item : this->owner->player->storage->listItems)
                        if (item->getName() == itemIcon->model->name)
                        {
                            this->updateItemTooltip((Item*)item, itemIcon->model, position);
                            return true;
                            break;
                        }

                    break;
                }

            break;
        }

        case (1):
        {
            for (auto& skillIcon : this->storageItems)
            {
                if (skillIcon->model->sprite->getGlobalBounds().contains(position.x, position.y))
                {
 
                    for (auto& skill : this->owner->player->storage->listAbilities)
                        if (skill->getName() == skillIcon->model->name)
                        {
                            skill->loadLanguage();
                            this->labelTooltip->clear();
                            *this->labelTooltip << sf::Color::Cyan << TextLib::stringToWideString(skill->caption) << "\n" <<
                                                    sf::Color::Yellow << this->textCooldownTime << ": " <<
                                                    sf::Color::White << skill->getField("cooldown") << " " <<
                                                    this->textCooldownSeconds << ". \n";

                            if (skill->energyCost > 0.f)
                                *this->labelTooltip << sf::Color(100, 100, 255, 255) << this->textEnergyCost << ": " <<
                                                        sf::Color::White << skill->getField("energy-cost") << "\n";

                            if (skill->hudPassiveAfter)
                            {
                                this->updateTooltipColor(this->descriptionLoader(skill, nullptr));
                                *this->labelTooltip << "\n";
                            } 

                            bool passiveTooltip = false;
                            for (auto& passive : skill->passives)
                            {
                                if (passive->description == "")
                                    continue;

                                if (skill->hudPassiveAfter)
                                    *this->labelTooltip << "\n";
                                *this->labelTooltip << sf::Color(120, 180, 255, 255) << constant::getFieldW(this->manager->constantList, "PASSIVE", "HUD") << ": ";

                                *this->labelTooltip << sf::Color::White;

                                if (passive->cooldownMax > 0.f)
                                    *this->labelTooltip << sf::Color(120, 185, 255, 255) << this->textCooldownTime << " - " <<
                                    sf::Color::White << passive->getField("cooldown") << " " <<
                                    this->textCooldownSeconds << ". ";

                                this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, passive));
                                passiveTooltip = true;

                                if (!skill->hudPassiveAfter)
                                    *this->labelTooltip << "\n\n";
                            }

                            if (!skill->hudPassiveAfter)
                            {
                                if (skill->passives.size() > 0 && passiveTooltip)
                                    *this->labelTooltip << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "ACTIVATE", "HUD") << ": ";

                                this->updateTooltipColor(this->descriptionLoader(skill, nullptr));
                            }

                            this->labelTooltip->setPosition(skillIcon->model->sprite->getGlobalBounds().left,
                                                            skillIcon->model->sprite->getGlobalBounds().top -
                                                            this->labelTooltip->getGlobalBounds().height);

                            break;
                        }

                    return true;
                }
            }

            break;
        }

        case (2):
        {
            for (auto& skillIcon : this->storageItems)
            {
                if (skillIcon->model->sprite->getGlobalBounds().contains(position.x, position.y))
                {
                    for (auto& skill : this->owner->player->storage->listPassives)
                        if (skill->getName() == skillIcon->model->name)
                        {
                            skill->loadLanguage();

                            this->labelTooltip->clear();
                            *this->labelTooltip << sf::Color::Green << TextLib::stringToWideString(skill->caption) << "\n";

                            if (skill->getField("cooldown") != "0.00")
                                *this->labelTooltip << sf::Color::Yellow << this->textCooldownTime << ": " <<
                                sf::Color::White << skill->getField("cooldown") << " " <<
                                this->textCooldownSeconds << ". \n";

                            this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, skill));

                            for (auto& passive : skill->passives)
                            {
                                *this->labelTooltip << "\n\n";

                                *this->labelTooltip << sf::Color::White;   

                                this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, passive));   

                                if (passive->cooldownMax > 0.f)
                                    *this->labelTooltip << " " << sf::Color(120, 185, 255, 255) << this->textCooldownTime << ": " <<
                                    sf::Color::White << passive->getField("cooldown") << " " <<
                                    this->textCooldownSeconds << ". ";
                            }

                            this->labelTooltip->setPosition(skillIcon->model->sprite->getGlobalBounds().left,
                                                            skillIcon->model->sprite->getGlobalBounds().top -
                                                            this->labelTooltip->getGlobalBounds().height);
                            break;
                        }
                    return true;
                }
            }

            break;
        }
    } 

    return false;
}

bool Hud::updateTooltipStatus(sf::Vector2f position)
{
    if (!this->manager->globalSettings.hudStatus)
        return false;
    
    StatusIcon statusIcon;
    for (auto &statusIcon : this->statusIcons)
    {
        if (statusIcon->icon->sprite->getGlobalBounds().contains(position.x, position.y))
        {
            std::string caption = "";
            std::string description = "";
            sf::Color color = sf::Color::Yellow;

            if (statusIcon->session == nullptr)
            {
                caption = statusIcon->caption;
                description = statusIcon->description;
            }
            else
            {
                caption = statusIcon->session->parent->captionStatus;
                description = statusIcon->session->parent->descriptionStatus;
            }

            switch (statusIcon->buffType)
            {
                case 0:
                {
                    color = sf::Color::Green;
                    break;
                }
                case 1:
                {
                    color = sf::Color::Red;
                    break;
                }
            }

            this->labelTooltip->clear();
            *this->labelTooltip << color << TextLib::stringToWideString(caption) << "\n\n" << sf::Color::White;

            this->updateTooltipColor(description);

            this->labelTooltip->setPosition(statusIcon->icon->sprite->getGlobalBounds().left,

                                            statusIcon->icon->sprite->getGlobalBounds().top -
                                            this->labelTooltip->getGlobalBounds().height);

            return true;
        }
    }

    return false;
}

bool Hud::updateTooltipShow(sf::Vector2f position)
{
    float extraSize = 25.f;
    if (this->labelTooltip->getGlobalBounds().width + this->labelTooltip->getGlobalBounds().left + extraSize > this->manager->getWindowDimension().width + this->manager->getWindowDimension().left)
        this->labelTooltip->setPosition(this->manager->getWindowDimension().width + this->manager->getWindowDimension().left - this->labelTooltip->getGlobalBounds().width - extraSize,
                                        this->labelTooltip->getPosition().y);

    if (this->labelTooltip->getGlobalBounds().top - extraSize < this->manager->getWindowDimension().top)
        this->labelTooltip->setPosition(this->labelTooltip->getPosition().x, this->manager->getWindowDimension().top + extraSize);

    this->tooltip->setPosition(this->labelTooltip->getPosition().x - 10.f,
                               this->labelTooltip->getPosition().y - 10.f);

    this->tooltip->setSize(sf::Vector2f(this->labelTooltip->getGlobalBounds().width + 20.f,
                                        this->labelTooltip->getGlobalBounds().height + 20.f));

    return true;
}

bool Hud::updateTooltip(sf::Vector2f position)
{
    bool found = (this->showSkillTreeTooltip);

    if (!found)
    {
        std::vector<std::function<bool(Hud&, sf::Vector2f)>> functions =
        {
            &Hud::updateTooltipSkill,
            &Hud::updateTooltipPassive,
            &Hud::updateTooltipItem,
            &Hud::updateTooltipMerchant,
            &Hud::updateTooltipStorage,
            &Hud::updateTooltipStatus,
            &Hud::updateHeroAttributes,
            &Hud::updateHeroAttributesSingle,
            &Hud::updateTooltipSelectSubclass
        };

        for (auto& function : functions)
            if (function(*this, position))
            {
                found = true;
                break;
            }
    }

    if (found)
        this->updateTooltipShow(position);

    this->updateTooltipStorageFrame(position);
    
    return found;
}

bool Hud::updateTooltipStorageFrame(sf::Vector2f position)
{
    std::vector<sfe::RichText*> labels = { };
    if (this->manager->globalSettings.storageAbilityPassive)
        labels = { this->storageLabelItems, this->storageLabelSkills, this->storageLabelPassives, this->storageLabelClose };
    else
        labels = { this->storageLabelClose };

    for (auto& label : labels)
        if (label->getGlobalBounds().contains(position.x, position.y))
        {
            this->storageHoverFrame->setPosition(sf::Vector2f(label->getGlobalBounds().left, label->getGlobalBounds().top));
            this->storageHoverFrame->setSize(sf::Vector2f(label->getGlobalBounds().width, label->getGlobalBounds().height));

            return true;
        }

    this->storageHoverFrame->setPosition(sf::Vector2f(0.f, 0.f));
    this->storageHoverFrame->setSize(sf::Vector2f(0.f, 0.f));

    Model* models[] = {this->merchantButtonClose, this->merchantButtonArrowRight, this->merchantButtonArrowLeft};
    for (auto& model : models)
        if (model->sprite->getGlobalBounds().contains(position.x, position.y))
            model->colorChangeTrigger(sf::Color(50, 255, 50, 255));
        else
            model->colorChangeReset();

    return false;
}

bool Hud::updateCinematicCanvas()
{
    if (this->manager->currentGameEvent != CurrentGameEvent::cgeCinematic || !this->cinematicFooter || !this->cinematicHeader)
        return false;

    sf::FloatRect windowCanvas = this->manager->getWindowDimension();
    
    this->cinematicHeader->setPosition(sf::Vector2f(windowCanvas.left, windowCanvas.top));
    this->cinematicHeader->setSize(sf::Vector2f(windowCanvas.width, windowCanvas.height * 0.15f));

    this->cinematicFooter->setSize(sf::Vector2f(windowCanvas.width, windowCanvas.height * 0.15f));
    this->cinematicFooter->setPosition(sf::Vector2f(windowCanvas.left, windowCanvas.top + windowCanvas.height - this->cinematicFooter->getGlobalBounds().height));

    return true;
}

bool Hud::updateItemTooltip(Item* item, Model* icon, sf::Vector2f position)
{
    this->labelTooltip->clear();

    switch (item->type)
    {
        case (ItemType::itAbility):
        {
            *this->labelTooltip << sf::Color(160, 180, 255, 255) << "[ " << constant::getFieldW(this->manager->constantList, "SKILL", "HUD") << " ]\n";
            break;
        }
        case (ItemType::itPassive):
        {
            *this->labelTooltip << sf::Color(255, 150, 0, 255) << "[ " << constant::getFieldW(this->manager->constantList, "PASSIVE", "HUD") << " ]\n";
            break;
        }
    }

    *this->labelTooltip << sf::Color::Green << TextLib::stringToWideString(item->caption) << "\n";

    *this->labelTooltip << sf::Color(150, 150, 255, 255) << this->textLevel << ": " <<
                           sf::Color::White <<
                           boost::lexical_cast<std::string>(item->stats->level) << "\n";

    switch (item->type)
    {
        case (ItemType::itItem):
        {
            *this->labelTooltip << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "SELL-VALUE", "HUD") << ": " <<
                                   sf::Color::White << boost::lexical_cast<std::string>(item->sellValue) << " " << constant::getFieldW(this->manager->constantList, "GOLD", "HUD") << "\n";
            break;
        }
    }

    *this->labelTooltip << sf::Color::White;

    for (auto& attribute : item->stats->attributes)
        this->setItemStats(Stats::getAttributeDirect(attribute, item->stats, false),
            "ATTRIBUTES",
            attribute.name,
            sf::Color::Cyan,
            true);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atHealthMax, item->stats),
        "HUD",
        "HEALTH-MAX",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atEnergyMax, item->stats),
        "HUD",
        "ENERGY-MAX",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atHealthRegeneration, item->stats),
        "HUD",
        "HEALTH-REGENERATION",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atShieldRegeneration, item->stats),
        "HUD",
        "SHIELD-REGENERATION",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atEnergyRegeneration, item->stats),
        "HUD",
        "ENERGY-REGENERATION",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atPhysicalArmor, item->stats),
        "HUD",
        "ARMOR-PHYSICAL",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atMagicalArmor, item->stats),
        "HUD",
        "ARMOR-MAGICAL",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atMovementSpeedBonus, item->stats),
        "HUD",
        "MOVEMENT-SPEED",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atTenacity, item->stats),
        "HUD",
        "TENACITY",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atCriticalChance, item->stats),
        "HUD",
        "CRITICAL-CHANCE",
        sf::Color::Green);

    this->setItemStats(Stats::getAttribute(Stats::AttributeType::atSightRadius, item->stats),
        "HUD",
        "SIGHT-RADIUS",
        sf::Color::Green);

    if (item->ability != nullptr)
    {
        if (this->owner->disabled)
            *this->labelTooltip << sf::Color::Red << "[" << this->textAbilityDisabled << "]\n";

        if (item->ability->description != "" && item->activeTooltip)
        {
            if (item->ability->cooldownMax > 0.f)
                *this->labelTooltip << sf::Color::Yellow << this->textCooldownTime << ": " <<
                sf::Color::White << item->ability->getField("cooldown") << " " <<
                this->textCooldownSeconds << ". \n";

            if (item->ability->energyCost > 0.f)
                *this->labelTooltip << sf::Color(100, 100, 255, 255) << this->textEnergyCost << ": " <<
                sf::Color::White << item->ability->getField("energy-cost") << "\n";

            if (item->type != ItemType::itAbility)
                *this->labelTooltip << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "ACTIVATE", "HUD") << ": ";

            *this->labelTooltip << sf::Color::White;

            if (item->ability->passivesName.size() > 0)
                item->ability->updatePassives();

            if (item->ability->hudPassiveAfter)
            {
                this->updateTooltipColor(this->descriptionLoader(item->ability, nullptr));
                *this->labelTooltip << "\n";
            }
        }
         
        bool passiveTooltip = false;
        for (auto& passive : item->ability->passives)
        {
            if (passive->description == "")
                continue;

            if (item->ability->hudPassiveAfter)
                *this->labelTooltip << "\n";
            *this->labelTooltip << sf::Color(120, 180, 255, 255) << constant::getFieldW(this->manager->constantList, "PASSIVE", "HUD") << ": ";

            *this->labelTooltip << sf::Color::White;

            if (passive->cooldownMax > 0.f)
                *this->labelTooltip << sf::Color(120, 185, 255, 255) << this->textCooldownTime << " - " <<
                sf::Color::White << passive->getField("cooldown") << " " <<
                this->textCooldownSeconds << ". ";

            this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, passive));
            passiveTooltip = true;

            if (!item->ability->hudPassiveAfter)
                *this->labelTooltip << "\n\n";
        }

        if (!item->ability->hudPassiveAfter && item->ability->description != "" && item->activeTooltip) 
        {
            if (item->ability->passives.size() > 0 && passiveTooltip)
                *this->labelTooltip << sf::Color::Yellow << constant::getFieldW(this->manager->constantList, "ACTIVATE", "HUD") << ": ";

            this->updateTooltipColor(this->descriptionLoader(item->ability, nullptr));
        }
        
    }

    for (auto& passive : item->passives)
    {
        if (passive->description == "")
            continue;

        if (item->ability != nullptr)
            *this->labelTooltip << "\n";

        if (item->type != ItemType::itPassive)
            *this->labelTooltip << sf::Color(120, 180, 255, 255) << "[ " << constant::getFieldW(this->manager->constantList, "PASSIVE", "HUD") << " ] \n";

        *this->labelTooltip << sf::Color::White;

        if (passive->cooldownMax > 0.f)
            *this->labelTooltip << sf::Color(255, 255, 0, 255) << this->textCooldownTime << ": " <<
            sf::Color::White << passive->getField("cooldown") << " " <<
            this->textCooldownSeconds << ". \n";

        this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, passive));

        for (auto& subPassive : passive->passives)
        {
            *this->labelTooltip << "\n\n";

            *this->labelTooltip << sf::Color::White;

            this->updateTooltipColor(this->descriptionLoader(nullptr, nullptr, subPassive));

            if (subPassive->cooldownMax > 0.f)
                *this->labelTooltip << " " << sf::Color(120, 185, 255, 255) << this->textCooldownTime << ": " <<
                sf::Color::White << subPassive->getField("cooldown") << " " <<
                this->textCooldownSeconds << ". ";
        }
    }

    if (item->description != "")
        this->updateTooltipColor(item->description);
    
    this->labelTooltip->setPosition(icon->sprite->getGlobalBounds().left,

        icon->sprite->getGlobalBounds().top -
        this->labelTooltip->getGlobalBounds().height);

    return true;
}

bool Hud::updateHeroAttributes(sf::Vector2f position)
{
    bool tipFound = this->labelInfo->getGlobalBounds().contains(position.x, position.y);

    if (!tipFound || !this->layoutVisibility.info)
        return false;

    this->labelTooltip->clear();

    for (auto &attribute : this->owner->stats->attributes)
    {
        *this->labelTooltip << sf::Color::White << this->manager->language->getFieldW("ATTRIBUTES", attribute.name) <<
        ": " << sf::Color::Yellow << TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atAttribute,
                                                                                   this->owner->stats,
                                                                                   attribute.name), 0) << "\n";

    }

    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "HEALTH-REGENERATION", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atHealthRegeneration,
                                               this->owner->stats), 2) << "\n";
    
    if (Stats::getAttribute(Stats::AttributeType::atShieldMax, this->owner->stats) > 0.f)
        *this->labelTooltip << sf::Color::White <<
        constant::getFieldW(this->manager->constantList, "SHIELD-REGENERATION", "HUD") <<
        ": " << sf::Color::Yellow <<
        TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atShieldRegeneration,
                                                   this->owner->stats), 2) << "\n";
    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "ENERGY-REGENERATION", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atEnergyRegeneration,
                                               this->owner->stats), 2) << "\n";
    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "ARMOR-PHYSICAL", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atPhysicalArmor,
                                               this->owner->stats), 2) << "\n";
    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "ARMOR-MAGICAL", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atMagicalArmor,
                                               this->owner->stats), 2) << "\n";
    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "MOVEMENT-SPEED", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(this->owner->movement->getMovementSpeedTotal() * 100.f, 0) << "\n";

    *this->labelTooltip << sf::Color::White <<
    constant::getFieldW(this->manager->constantList, "TENACITY", "HUD") <<
    ": " << sf::Color::Yellow <<
    TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atTenacity,
                                               this->owner->stats), 0) << "\n";

    *this->labelTooltip << sf::Color::White;

    this->labelTooltip->setPosition(unitIcon->sprite->getGlobalBounds().left,

                                    unitIcon->sprite->getGlobalBounds().top -
                                    this->labelTooltip->getGlobalBounds().height);

    return true;
}

bool Hud::updateHeroAttributesSingle(sf::Vector2f position)
{
    if (!this->layoutVisibility.info)
        return false;

    if (this->labelArmor->getGlobalBounds().contains(position.x, position.y) || this->armorPhysicalIcon->sprite->getGlobalBounds().contains(position.x, position.y))
    {
        this->labelTooltip->clear();
        
        *this->labelTooltip << sf::Color::White << constant::getFieldW(this->manager->constantList, "ARMOR-PHYSICAL-RESISTANCE", "HUD") << ": " << sf::Color::Yellow <<
            TextLib::floatToString((1.f - MathLib::getDamageReduction(Stats::getAttribute(Stats::AttributeType::atPhysicalArmor, this->owner->stats))) * 100.f, 2) << "%";
        
        this->labelTooltip->setPosition(this->armorPhysicalIcon->sprite->getGlobalBounds().left, 
                                        this->armorPhysicalIcon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height);
        return true;
    }

    if (this->labelArmorMagical->getGlobalBounds().contains(position.x, position.y) || this->armorMagicalIcon->sprite->getGlobalBounds().contains(position.x, position.y))
    {
        this->labelTooltip->clear();

        *this->labelTooltip << sf::Color::White << constant::getFieldW(this->manager->constantList, "ARMOR-MAGICAL-RESISTANCE", "HUD") << ": " << sf::Color::Yellow <<
            TextLib::floatToString((1.f - MathLib::getDamageReduction(Stats::getAttribute(Stats::AttributeType::atMagicalArmor, this->owner->stats))) * 100.f, 2) << "%";
        
        this->labelTooltip->setPosition(this->armorMagicalIcon->sprite->getGlobalBounds().left,
                                        this->armorMagicalIcon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height);

        return true;
    }

    if (this->labelHealthRegeneration->getGlobalBounds().contains(position.x, position.y) || this->healthRegenerationIcon->sprite->getGlobalBounds().contains(position.x, position.y))
    {
        this->labelTooltip->clear();

        *this->labelTooltip << sf::Color::White << constant::getFieldW(this->manager->constantList, "HEALTH-REGENERATION", "HUD") << ": " << sf::Color::Yellow <<
            TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atHealthRegeneration, this->owner->stats), 2);
        
        this->labelTooltip->setPosition(this->healthRegenerationIcon->sprite->getGlobalBounds().left,
                                        this->healthRegenerationIcon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height);
        return true;
    }

    if (this->labelEnergyRegeneration->getGlobalBounds().contains(position.x, position.y) || this->energyRegenerationIcon->sprite->getGlobalBounds().contains(position.x, position.y))
    {
        this->labelTooltip->clear();

        *this->labelTooltip << sf::Color::White << constant::getFieldW(this->manager->constantList, "ENERGY-REGENERATION", "HUD") << ": " << sf::Color::Yellow <<
            TextLib::floatToString(Stats::getAttribute(Stats::AttributeType::atEnergyRegeneration, this->owner->stats), 2);
        
        this->labelTooltip->setPosition(this->energyRegenerationIcon->sprite->getGlobalBounds().left,
                                        this->energyRegenerationIcon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height);
        return true;
    }

    if (this->labelMovementSpeed->getGlobalBounds().contains(position.x, position.y) || this->movementSpeedIcon->sprite->getGlobalBounds().contains(position.x, position.y))
    {
        this->labelTooltip->clear();

        *this->labelTooltip << sf::Color::White << constant::getFieldW(this->manager->constantList, "MOVEMENT-SPEED", "HUD") << ": " << sf::Color::Yellow <<
            TextLib::floatToString(this->owner->movement->getMovementSpeedTotal() * 100.f, 0);
        
        this->labelTooltip->setPosition(this->movementSpeedIcon->sprite->getGlobalBounds().left,
                                        this->movementSpeedIcon->sprite->getGlobalBounds().top - this->labelTooltip->getGlobalBounds().height);
        return true;
    }

    return false;
}

bool Hud::updateItemStatus(sf::Vector2f position)
{
    for (auto &item : this->manager->items)
    {
        if (item->model->sprite->getGlobalBounds().contains(position.x, position.y) && !item->picked && this->owner->sight->entitySighted(item->model->sprite->getGlobalBounds(), this->owner->model->getPosition(PositionRegion::prSight)))
        {

            this->labelItemTip->setPosition(item->model->getPosition(PositionRegion::prDefault).x,
                                            item->model->getPosition(PositionRegion::prDefault).y -
                                            item->model->sprite->getGlobalBounds().height);
                
            this->labelItemTip->setString(TextLib::stringToWideString(item->caption));

            this->itemTip->setPosition(item->model->getPosition(PositionRegion::prDefault).x,
                                        item->model->getPosition(PositionRegion::prDefault).y -
                                        item->model->sprite->getGlobalBounds().height);

            this->itemTip->setSize(sf::Vector2f(this->labelItemTip->getGlobalBounds().width + 10.f,
                                                this->labelItemTip->getGlobalBounds().height + 10.f));

            return true;
        }
    }

    return false;
}

bool Hud::updateUnitStatus(sf::Vector2f position)
{
    Unit* unitTooltipOld = this->unitTooltip;
    for (auto &unit : this->manager->units)
        if (unit->title == "" && unit->alive && !unit->isSegment && !unit->hero &&
            unit->model->sprite->getGlobalBounds().contains(position.x, position.y) &&
            !unit->invisible && unit->hiddenTimer <= 0.f && !unit->invincible && unit->etherealTimer <= 0.f)
        {
            bool success = true;
            if (this->unitTooltip)
                if (this->unitTooltip->elite && (!unit->elite || unit->summoned || !unit->giveRewards) )
                    success = false;

            if (success)
            {
                this->unitTooltip = unit;
                break;
            }     
        }
    
    if (this->unitTooltip)
    {
        
        if (this->unitTooltip->elite)
        {
            this->labelBoss->clear();

            if (unitTooltipOld != this->unitTooltip)
            {
                this->bossBar->update(0.f, sf::Vector2f(position.x + this->manager->getWindowDimension().width * 0.35f, 
                                                        position.y - this->manager->getWindowDimension().height * 0.95f),
                                      Stats::getAttribute(Stats::AttributeType::atHealth, this->unitTooltip->stats),
                                      Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unitTooltip->stats),
                                      Stats::getAttribute(Stats::AttributeType::atShield, this->unitTooltip->stats));
                this->bossBar->reset();
                this->bossBar->copy(this->unitTooltip->healthBar);
            }

            *this->labelBoss << sf::Color(255, 255, 0, 255) << TextLib::stringToWideString(this->unitTooltip->caption) << sf::Color::White;

            this->labelBoss->setPosition(sf::Vector2f(this->bossBar->barBackground->getPosition().x + this->bossBar->barBackground->getGlobalBounds().width / 2.f -
                                                      this->labelBoss->getGlobalBounds().width / 2.f, this->bossBar->barBackground->getPosition().y - 2.5f));
        }
        else if (this->layoutVisibility.tooltipUnit)
        {
            this->labelUnitTip->clear();

            this->labelUnitTip->setPosition(sf::Vector2f(this->manager->getWindowDimension().left + 35.f, this->manager->getWindowDimension().top + 5.f));

            *this->labelUnitTip << sf::Color(255, 150, 0, 255) << TextLib::stringToWideString(this->unitTooltip->caption) << sf::Color::White << " | ";

            if (this->unitTooltip->stats->level > 0)
                *this->labelUnitTip << sf::Color(100, 125, 255, 255) << this->textLevel << " " << 
                                       sf::Color::White << boost::lexical_cast<std::string>(this->unitTooltip->stats->level) << sf::Color::White << " | ";

            *this->labelUnitTip << sf::Color(100, 255, 125, 255) << this->textHealthPoint << ": " << 
                                   sf::Color::White << boost::lexical_cast<std::string>(trunc(Stats::getAttribute(Stats::AttributeType::atHealth, this->unitTooltip->stats))) <<
                                "/" << boost::lexical_cast<std::string>(trunc(Stats::getAttribute(Stats::AttributeType::atHealthMax, this->unitTooltip->stats)));

            this->unitTip->setPosition(sf::Vector2f(this->manager->getWindowDimension().left + 30.f, this->manager->getWindowDimension().top + 5.f));

            this->unitTip->setSize(sf::Vector2f(this->labelUnitTip->getGlobalBounds().width + 15.f,
                                                this->labelUnitTip->getGlobalBounds().height + 10.f));
        }

        return !this->unitTooltip->elite;
    }

    return false;
}

bool Hud::updateInventoryHotkeys()
{
    this->showAdrenalineAbilityReady = false;
    std::list<Item*> listItem = this->owner->inventory->items;
    this->owner->inventory->items.clear();

    for (auto& item : listItem)
    {
        if (item->ability)
            item->ability->hotkey = this->owner->inventory->items.size() + 10;    
            
        this->owner->inventory->items.emplace_back(item);
    }

    return true;
}

bool Hud::dropItemInventorySelected()
{
    if (!this->itemIconSelected)
        return false;

    if (this->itemIconSelected == this->itemIcons.front() && this->itemIconSelected->item->weapons.size() > 0 && this->owner->abilities.front()->cooldownTime < this->owner->abilities.front()->cooldownMax)
        return false;

    bool checkStorageSent = false;
    int storageStack = this->itemIconSelected->item->stack;

    if (this->storageEnabled)
        checkStorageSent = (this->owner->player->storage->addItem(this->itemIconSelected->item, nullptr, nullptr, nullptr));

    Item* item = this->itemIconSelected->item->drop(!checkStorageSent);

    this->checkWeaponSwapHint();
    this->checkCurrentFood();

    if (item != this->itemIconSelected->item)
    {
        this->itemIconSelected = nullptr;
        return true;
    }

    this->itemIconSelected->item->picked = checkStorageSent;

    if (checkStorageSent)
        this->itemIconSelected->item->stack = storageStack;

    this->itemIconSelected->active = false;

    this->itemIconSelected = nullptr;

    this->manager->clientFreezeClick = true; 

    return true;
}

bool Hud::dropItemInventory(sf::Vector2f position)
{ 
    if (this->checkActiveMerchant())
        return true;

    if (!this->storageEnabled)
        return false;

    this->itemIconSelected = nullptr;

    for (auto &itemIcon : this->itemIcons)
        if (itemIcon->icon->sprite->getGlobalBounds().contains(position) && itemIcon->active)
        {
            this->itemIconSelected = itemIcon;
            break;
        }

    if (this->itemIconSelected)
        return this->dropItemInventorySelected();

    return false;
}

bool Hud::openSelectSubclass()
{
    this->listSubclasses.clear();

    this->createSelectionLabel();

    int heroCount = 0;

    json file = Json::loadFromFile("data/classes/" + this->manager->hud->owner->filename);

    int limitX = std::stoi(constant::getField(this->manager->constantList, "SUBCLASS-LINE-LIMIT")), 
        limitXIndex = 0, 
        spaceBetweenIconX = std::stoi(constant::getField(this->manager->constantList, "SUBCLASS-LINE-DISTANCE")), 
        iconSize = 100.f;

    float initialX = this->manager->getWindowDimension().width / 2.f - (((limitX * spaceBetweenIconX) + (iconSize * limitX)) / 1.33f);
    sf::Vector2f position(initialX, 200.f), spaceBetweenIcons(spaceBetweenIconX, 64.f);

    std::string group = "classes";
    for (int fieldIndex = 0; fieldIndex < file[group].size(); fieldIndex++)
    {
        SubclassInfo* subclassInfo = new SubclassInfo();

        subclassInfo->name = this->manager->language->getField("CLASSES", Json::getString(file[group][fieldIndex].value("classname", "UNKNOWN")));
        subclassInfo->description = Json::getString(file[group][fieldIndex].value("classname", "UNKNOWN")) + "-DESCRIPTION";
         
        std::string subGroup = "abilities";

        for (int subFieldIndex = 0; subFieldIndex < file[group][fieldIndex][subGroup].size(); subFieldIndex++)
            subclassInfo->abilities.emplace_back(Json::getString(file[group][fieldIndex][subGroup][subFieldIndex].value("value", "")));

        subGroup = "passives";
        for (int subFieldIndex = 0; subFieldIndex < file[group][fieldIndex][subGroup].size(); subFieldIndex++)
            subclassInfo->passives.emplace_back(Json::getString(file[group][fieldIndex][subGroup][subFieldIndex].value("value", "")));

        subclassInfo->button = new GameLabel;
        subclassInfo->button->label = new sfe::RichText;
        subclassInfo->button->label->setFont(*font);
        subclassInfo->button->label->setPosition(position);
        subclassInfo->button->label->setCharacterSize(this->manager->fontSizeNormal);
        subclassInfo->button->label->clear();
        subclassInfo->button->icon = new Model(this->manager);
        subclassInfo->button->icon->load(Json::getString(file[group][fieldIndex].value("icon", "icon/skill/attack")), position);
        subclassInfo->button->icon->sprite->scale(1.f, 1.f);
        subclassInfo->button->active = true;

        limitXIndex++;
        if (limitXIndex > limitX)
        {
            limitXIndex = 1;
            position.x = initialX /*+ subclassInfo->button->icon->sprite->getGlobalBounds().width*/;
            position.y += spaceBetweenIcons.y + subclassInfo->button->icon->sprite->getGlobalBounds().height;
        }
        else
            position.x += spaceBetweenIcons.x + subclassInfo->button->icon->sprite->getGlobalBounds().width;

        subclassInfo->position = position;

        this->listSubclasses.emplace_back(subclassInfo);
    }

    file.clear();

    this->selectSubclass = this->listSubclasses.size() > 0;
    return true;
}
bool Hud::chooseSelectSubclass(sf::Vector2f position)
{
    if (!this->selectSubclass)
        return false;

    SubclassInfo* selectedSubclass = nullptr;
    for (auto& subclassInfo : this->listSubclasses)
        if (subclassInfo->button->icon->sprite->getGlobalBounds().contains(position))
        {
            selectedSubclass = subclassInfo;
            break;
        }

    if (!selectedSubclass)
        return false;

    for (auto& ability : selectedSubclass->abilities)
        this->owner->loadAbility(ability);

    for (auto& passive : selectedSubclass->passives)
        this->owner->loadPassive(passive);

    this->loaded = false;
    this->firstTime = false;

    this->closeSelectSubclass();
    return true;
}
bool Hud::closeSelectSubclass()
{
    this->selectSubclass = false;

    for (auto& subclassInfo : this->listSubclasses)
        delete subclassInfo;

    this->destroySelectionLabel();

    this->owner->pause = 0.f;

    return true;
}
bool Hud::updateSelectSubclass(float timer, sf::Vector2f position)
{
    if (!this->selectSubclass)
        return false;

    this->updateSelectionLabel(this->manager->language->getFieldW("HUD", "CLASSES-CHOOSE"), position);

    for (auto& subclassInfo : this->listSubclasses)
    {
        subclassInfo->button->icon->sprite->setPosition(sf::Vector2f(position.x + subclassInfo->position.x, position.y + subclassInfo->position.y));
        subclassInfo->button->label->setPosition(sf::Vector2f(position.x + subclassInfo->position.x,
                                                              position.y + subclassInfo->position.y + subclassInfo->button->icon->sprite->getGlobalBounds().height + 20.f));
        subclassInfo->button->label->clear();
        *subclassInfo->button->label << TextLib::wordWrapW(subclassInfo->name, 10);
    }

    this->owner->movement->setMoving(false);
    this->owner->pause = 1.f;

    return true;
}
bool Hud::updateTooltipSelectSubclass(sf::Vector2f position)
{
    if (!this->selectSubclass)
        return false;

    for (auto& subclassInfo : this->listSubclasses)
        if (subclassInfo->button->icon->sprite->getGlobalBounds().contains(position))
        {
            this->labelTooltip->clear();

            *this->labelTooltip << sf::Color::Green << TextLib::stringToWideString(subclassInfo->name) << sf::Color::White << "\n\n" << 
                                   this->manager->language->getFieldW("CLASSES", subclassInfo->description) << "\n";

            this->labelTooltip->setPosition(subclassInfo->button->icon->sprite->getGlobalBounds().left,
                                            subclassInfo->button->icon->sprite->getGlobalBounds().top -
                                            this->labelTooltip->getGlobalBounds().height);

            return true;
        }

    return false;
}

bool Hud::weaponSwap()
{
    if (this->owner->inventory->items.size() <= 1)
        return false;

    if (this->owner->inventory->items.front()->weapons.size() <= 0 || this->owner->inventory->items.front()->ability == nullptr)
        return false;

    if (this->owner->abilities.empty())
        return false;

    ItemIcon* itemIconWeapon = nullptr;

    for (auto& itemIconIndex : this->itemIcons)
        if (itemIconIndex != this->itemIcons.front() && itemIconIndex->item->weapons.size() > 0 && itemIconIndex->item->ability != nullptr)
        {
            itemIconWeapon = itemIconIndex;
            break;
        }

    if (!itemIconWeapon)
        return false;

    if (this->owner->abilities.front()->cooldownTime < this->owner->abilities.front()->cooldownMax || (itemIconWeapon->item->ability->cooldownTime < itemIconWeapon->item->ability->cooldownMax && this->itemIcons.front()->item->ability->cooldownTime < this->itemIcons.front()->item->ability->cooldownMax))
        return false;

    Item* itemSwap = itemIconWeapon->item;

    itemSwap->ability->cooldownTime -= 0.5f;
    itemSwap->adrenalineValue = 0.f;

    this->clearInventory(); 

    Item* itemFront = this->owner->inventory->items.front();

    itemFront->adrenalineValue = 0.f;

    this->owner->inventory->items.remove(itemFront);
    this->owner->inventory->items.emplace_back(itemFront);

    this->owner->inventory->items.remove(itemSwap);
    this->owner->inventory->items.emplace_front(itemSwap);

    this->owner->inventory->autoSortActivateItems();
    this->owner->inventory->items.front()->ability->cooldownTime -= 0.5f;

    itemFront = nullptr;

    this->owner->inventory->unit->removeWeapon();
    this->owner->inventory->updateCheckWeapon();

    this->updateInventoryHotkeys();
    this->checkWeaponSwapHint();

    return true;
}

bool Hud::weaponSpecialCast()
{
    if (this->owner->inventory->items.size() <= 0)
        return false;

    if (this->owner->inventory->items.front()->weapons.size() <= 0)
        return false;

    this->owner->onKeyPress(this->manager->getMousePosition(), this->itemIcons.front()->item->ability->hotkey);

    return true;
}

bool Hud::toggleShowSkillTreeChoose()
{
    this->showSkillTreeInfo = !this->showSkillTreeInfo;
    this->showSkillTreeTooltip = !this->showSkillTreeInfo ? false : this->showSkillTreeTooltip;
    return true;
}

bool Hud::adrenalineBarUpdate(const float value, const float valueMax)
{
    if (value >= valueMax && this->showAdrenalineAbilityReady)
        return true;

    this->adrenalineBar->drawReset();
    this->adrenalineBar->update(0.f, this->adrenalineBar->barSource->getPosition(), value, valueMax);
    return true;
}

bool Hud::eat()
{
    if (this->cooldownEat <= 0.f)
        this->cooldownEat = 1.f;
    else
        return false;

    Item* itemSelected = nullptr;

    for (auto& item : this->owner->inventory->items)
        if (item->potionType == "food" && item->ability)
        {
            if (!itemSelected)
                itemSelected = item;
            else if (itemSelected->priority > item->priority)
                itemSelected = item;
        }

    if (itemSelected)
    {
        this->owner->inKeyPress(this->owner->model->getPosition(PositionRegion::prCenter), itemSelected->ability->hotkey);
        this->checkCurrentFood();
        return true;
    }

    for (auto& item : this->owner->player->storage->listItems)
        if ((item->potionType == "food") && item->useAbility)
        {
            item->ability->unit = this->owner;
            item->ability->available = true;
            item->ability->subAbility = true;

            if (item->ability->cast(this->owner->stats->energy, this->owner->model->getPosition(PositionRegion::prCenter), this->owner->model->getPosition(PositionRegion::prCenter)))
                item->stack--;

            item->ability->available = false;
            item->ability->subAbility = false;

            if (item->stack <= 0)
            {
                if (this->manager->hud->storageEnabled)
                    this->manager->hud->closeStorage();

                item->drop();
                item->oldOwner = this->owner;
                item->picked = true;
                item->deathrattle = true;
                this->manager->hud->owner->player->storage->listItems.remove(item);
            }

            this->checkCurrentFood();
            return true;

        }
   
    return false;
}

bool Hud::setSellConfirmationPosition(Model* model)
{
    this->sellConfirmationPoint = model;
    return true;
}

bool Hud::showAvailableKey()
{
    int currentPriority = -1;
    std::string currentTexture = "";

    for (auto& itemIndex : this->owner->player->storage->listItems)
        if (itemIndex->itemType == "key" && itemIndex->priority > currentPriority)
        {
            currentPriority = itemIndex->priority;
            currentTexture = itemIndex->model->filename;
        }

    if (this->keyIcon)
        delete this->keyIcon;
    this->keyIcon = nullptr;

    if (currentPriority > -1 && currentTexture != "")
    {
        this->keyIcon = new Model(this->manager);
        this->keyIcon->load(currentTexture, sf::Vector2f(0.f, 0.f));
        this->keyIcon->sprite->setScale(this->layoutScale.item, this->layoutScale.item);
    }

    return true;
}