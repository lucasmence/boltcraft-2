#include "skillMerchantTravel.hpp"
#include <time.h>
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"

SkillMerchantTravel::SkillMerchantTravel()
{
    this->dialogText.clear();
    this->mapList.clear();
    this->dialogActive = false;
}

SkillMerchantTravel::~SkillMerchantTravel()
{
    this->manager->log->append("Destroying skillMerchantTravel...");
}

bool SkillMerchantTravel::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    std::string group = "dialog-text";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
        this->dialogText.emplace_back(jsonFile[group][fieldIndex].value("value", ""));

    return true;
}

bool SkillMerchantTravel::update(float timer)
{
    AbilityActive::update(timer);

    if (this->dialogActive)
    {
        this->dialogActive = false;

        if (this->mapList.at(this->manager->dialogBox->optionSelected).name != "")
        {
            this->manager->moveStage = true;
            this->manager->stageName = this->mapList.at(this->manager->dialogBox->optionSelected).name;
            boost::replace_all(this->manager->stageName, "maps/", "");
            this->manager->spawnerIndex = 0;
            this->manager->teleportMerchant = true;
        }
        
    }

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;
        this->active = false;

        bool success = true;
        if (this->manager->travelBlock)
        {
            success = false;
            Damage::addFloatingText(this->manager,
                                    constant::getField(this->manager->constantList, "MERCHANT-TRAVEL-BLOCK", "HUD"),
                                    this->unit->model->getPosition(PositionRegion::prCenter),
                                    FloatingTextType::fttDialog,
                                    this->unit->owner);
        }

        for (auto& unit : this->manager->units)
            if (unit->player->type == playerType::ptCpu && unit->stats->level > 0)
            {
                success = false;
                Damage::addFloatingText(this->manager,
                                        constant::getField(this->manager->constantList, "MERCHANT-TRAVEL-ENEMIES", "HUD"),
                                        this->unit->model->getPosition(PositionRegion::prCenter),
                                        FloatingTextType::fttDialog,
                                        this->unit->owner);
                break;
            }

        if (success)
        {
            this->dialogActive = true;
            this->manager->addDialogBox(this->manager->language->getField(this->dialogText.at(1), this->dialogText.at(2)),
                this->manager->language->getDialogBoxText(this->dialogText.at(3), this->dialogText.at(4)), this->dialogText.at(0), "stand");

            this->mapList.clear();

            if (this->manager->mapsSave.size() > 0)
                for (auto& mapIndex : this->manager->mapsSave)
                    if (mapIndex->merchants.size() > 0)
                        this->mapList.push_back(MapObject{ mapIndex->name, TextLib::getStageName(mapIndex->name, this->manager->language) });            

            this->mapList.push_back(MapObject{ "", this->manager->language->getField("MAIN-MENU", "QUIT") });

            std::vector<std::string> mapListName;
            for (auto& mapObjectIndex : this->mapList)
                mapListName.emplace_back(mapObjectIndex.caption);

            this->manager->dialogBox->addOptions(mapListName);
            mapListName.clear();
        }
        
    } 

    return true;
}

