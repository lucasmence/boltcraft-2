#include "skillMetamorphosis.hpp"
#include <time.h>
#include "../../manager.hpp"
#include "../../library/json.hpp"
#include "../../library/mathLib.hpp"
#include "../../library/sfxLib.hpp"

SkillMetamorphosis::SkillMetamorphosis()
{
    this->durationMax = 20.f;
    this->duration = 0.f;
    this->target = nullptr;
    this->targetName = "";
    this->texture = "";
    this->soundName = "";
    this->abilityDefault = "";
    this->passiveDefault = "";
    this->statsPercentage = false;
    this->statsReturn = true;
    this->copyHealth = true;
    this->copyEnergy = true;
}

SkillMetamorphosis::~SkillMetamorphosis()
{
    this->manager->log->append("Destroying skillMetamorphosis...");
    if (this->target)
        this->target->stats->health = -999.f;
    this->target = nullptr;
}

bool SkillMetamorphosis::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->durationMax = jsonFile.value("duration", 20.f);
    this->targetName = Json::getString(jsonFile.value("target", ""));
    this->texture = Json::getString(jsonFile.value("texture", ""));
    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->abilityDefault = Json::getString(jsonFile.value("ability-default", ""));
    this->passiveDefault = Json::getString(jsonFile.value("passive-default", ""));
    this->statsPercentage = jsonFile.value("stats-percentage", false);
    this->statsReturn = jsonFile.value("stats-return", true);
    this->copyHealth = jsonFile.value("copy-health", true);
    this->copyEnergy = jsonFile.value("copy-energy", true);

    return true;
}

std::string SkillMetamorphosis::getField(std::string fieldName)
{
    if (fieldName == "duration")
        return TextLib::floatToString(this->durationMax + this->getAttributesValue("duration"), 0);

    return AbilityActive::getField(fieldName);
}

bool SkillMetamorphosis::update(float timer)
{ 
    AbilityActive::update(timer);

    if ((!this->triggered) && this->active)
    {
        this->triggered = true;

        this->duration = 0.f;

        this->unit->hiddenTimer = 5.f;

        sfxlib::add(this->manager,
                    this->texture,
                    "",
                    this->unit->model->getPosition(PositionRegion::prCenter),
                    "",
                    0.f,
                    1.f,
                    0.f,
                    false,
                    false,
                    nullptr,
                    true,
                    true,
                    true,
                    "",
                    true);

        this->manager->playSound(this->soundName);

        this->target = new Unit(this->targetName,
								 this->unit->model->getPosition(PositionRegion::prDefault),
								 this->unit->owner,
								 this->manager,
								 this->unit->hero);

        if (this->abilityDefault != "")
            for (int index = this->target->abilities.size(); index < std::stoi(constant::getField(this->manager->constantList, "ABILITIES-LIMIT"))+1; index++)
            {
                this->target->loadAbility(Json::getString(this->abilityDefault), index-1, true);
                this->target->abilities.back()->setName(this->getName() + boost::lexical_cast<std::string>(index));
            }

        if (this->passiveDefault != "")
            for (int index = this->target->passives.size(); index < std::stoi(constant::getField(this->manager->constantList, "PASSIVES-LIMIT")); index++)
            {
                this->target->loadPassive(Json::getString(this->passiveDefault), true);
                this->target->passives.back()->setName(this->getName() + boost::lexical_cast<std::string>(index));
            }
                
        this->target->setName(this->unit->getName());
        this->target->summoned = this->unit->summoned;
        this->target->summonedGroupId = this->unit->summonedGroupId;
        this->target->setId(this->unit->getId());
        this->target->group = this->unit->group;
        this->target->movement->usePath = this->unit->movement->usePath;
        this->target->summoner = this->unit;
        this->target->applyPassives = false;
        this->target->inventory->canPick = false;
        this->unit->setName(this->getName());
 
		if (this->unit->intelligence != nullptr)
		{
            this->target->intelligence->targetFollow = this->unit->intelligence->targetFollow;
            this->target->intelligence->follower = this->unit->intelligence->follower;

            if (this->unit->intelligence->namedata == "shadow" && this->unit->summoner)
            {
                this->target->intelligence->active = true;
                this->target->intelligence->namedata = "shadow";
                this->target->ethereal = true;
                this->target->model->colorOriginal = sf::Color(0, 0, 0, 50);
                this->target->model->colorChangeReset();
                this->target->intelligence->configureSkillList(0);
                this->target->summoner = this->unit->summoner;
            }
            
		}
		if (this->unit->labelled && this->unit->label != nullptr)
            this->target->updateLabel(Json::getString(this->unit->label->getString()));

        Stats::copyCurrentStats(this->target->stats, this->unit->stats);

        if (this->statsPercentage && (this->copyHealth || this->copyEnergy))
        {
            if (this->copyHealth)
                this->target->stats->health = this->target->stats->healthMax * (this->unit->stats->health / this->unit->stats->healthMax);
            if (this->copyEnergy)
                this->target->stats->energy = this->target->stats->energyMax * (this->unit->stats->energy / this->unit->stats->energyMax);
        }

        if (!this->copyHealth)
            this->target->stats->health = Stats::getAttribute(Stats::AttributeType::atHealthMax, this->target->stats);

        if (!this->copyEnergy)
            this->target->stats->energy = Stats::getAttribute(Stats::AttributeType::atEnergyMax, this->target->stats);

		if (this->unit == manager->hud->owner)
		{
			this->manager->hud->loaded = false;
            this->manager->hud->firstTime = false;

            for (auto& ability : this->target->player->storage->listAbilities)
                if (ability->unit == this->unit)
                    ability->unit = this->target;

            for (auto& passive : this->target->player->storage->listPassives)
                if (passive->unit == this->unit)
                    passive->unit = this->target;

            this->manager->hud->owner = this->target;
		}

        if (this->unit->hero)
        {
            this->target->hero = true;
            this->unit->hero = false;
        }

        this->manager->addUnit(*this->target);
    }

    if (this->active)
    {
        this->duration += timer;
        this->unit->hiddenTimer = 5.f;
        this->cooldownTime = 0.f;

        if (this->duration >= this->durationMax + this->getAttributesValue("duration"))
        {
            this->active = false;
            
            if (this->target->hero)
            {
                this->unit->hero = true;
                this->target->hero = false;
            }

            if (this->target == manager->hud->owner)
            {
                this->manager->hud->loaded = false;
                this->manager->hud->firstTime = false;

                for (auto& ability : this->unit->player->storage->listAbilities)
                    if (ability->unit == this->target)
                        ability->unit = this->unit;

                for (auto& passive : this->target->player->storage->listPassives)
                    if (passive->unit == this->target)
                        passive->unit = this->unit;

                for (auto& item : this->target->player->storage->listItems)
                    if (item->ability)
                        if (item->ability->unit == this->target)
                            item->ability->unit = this->unit;

                this->manager->hud->owner = this->unit;
            }

            if (this->statsReturn)
                Stats::copyCurrentStats(this->unit->stats, this->target->stats);

            this->unit->stats->experience = this->target->stats->experience;
            Stats::gainExperience(this->unit->stats, 0, this->unit->manager->globalSettings.levelCap);          

            if (this->statsPercentage && this->statsReturn)
            {
                this->unit->stats->health = this->unit->stats->healthMax * (this->target->stats->health / this->target->stats->healthMax);
                this->unit->stats->energy = this->unit->stats->energyMax * (this->target->stats->energy / this->target->stats->energyMax);
            }

            this->unit->setName(this->target->getName());
            this->target->setName("none");
            this->unit->model->sprite->setPosition(this->target->model->getPosition(PositionRegion::prDefault));
            this->unit->hiddenTimer = 0.f;
            this->target->sfxDeath = this->texture;
            this->target->stats->health = -999.f;
            this->target = nullptr;
            this->manager->playSound(this->soundName);
            this->manager->removeFog();
        }
    }

    return true;
}

