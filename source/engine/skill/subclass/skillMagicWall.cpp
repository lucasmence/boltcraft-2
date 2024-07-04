#include "skillMagicWall.hpp"
#include "../../manager.hpp"
#include "../../unit/unit.hpp"
#include "../../movement/movement.hpp"
#include "../../library/json.hpp"
#include "../../combat/damage.hpp"

SkillMagicWall::SkillMagicWall()
{
    this->cooldownMax = 0.10f;
    this->castingTimeMax = 0.f;
    this->stopMovement = false;
    this->childrenActivation = false;
    this->walls = 1;
}

SkillMagicWall::~SkillMagicWall()
{
    this->manager->log->append("Destroying skillMagicWall...");
}

std::string SkillMagicWall::getField(std::string fieldName)
{
    if (fieldName == "walls")
        return boost::lexical_cast<std::string>(this->walls);

    std::string missileDataField = missiles::getField(this->missileData, this->unit, fieldName, this->manager);
    if (missileDataField != "")
        return missileDataField;

    return AbilityActive::getField(fieldName);

}

bool SkillMagicWall::load(json& jsonFile)
{
    AbilityActive::load(jsonFile);

    this->missileData = missiles::load(jsonFile);

    this->soundName = Json::getString(jsonFile.value("sound-name", ""));
    this->walls = jsonFile.value("walls", 1);

    return true;
}

bool SkillMagicWall::update(float timer)
{
    AbilityActive::update(timer);
    if ((!this->triggered) && this->active)
    {
        manager->playSound(this->soundName);
        this->triggered = true;

        if (this->manager->props.size() > 0)
            for (int index = 0; index < this->walls; index++)
            {
                int randomIndex = rand() % this->manager->props.size();

                Prop *selectedProp = nullptr;
                int propIndex = 0;

                for (auto &prop : this->manager->props)
                    if (selectedProp == nullptr && propIndex == randomIndex)
                        selectedProp = prop;
                    else
                        propIndex++;

                if (selectedProp != nullptr)
                {
                    Missile *missile =  new Missile(this->missileData,
                                                    selectedProp->model->getPosition(PositionRegion::prCenter),
                                                    this->unit);
                    missile->target(this->positionEnd, true);
                    missile->data.efficiency = this->efficiency;
                    missile->data.weaponDamage = this->weaponDamage;
                    missile->energyCost = this->energyCost;
                    missile->buffs = this->buffs;
                    missile->origin = this->getName();
                    missile->abilityOwner = this;

                    this->manager->addMissile(*missile);

                    if (missile->deathAnimation)
                    {
                        SpecialEffect *specialEffect = nullptr;
                        specialEffect = new SpecialEffect(this->unit->manager);
                        specialEffect->propertyType = SpecialEffectProperty::sepCombat;
                        specialEffect->load(this->missileData.texture, selectedProp->model->getPosition(PositionRegion::prCenter));
                        this->unit->manager->addSpecialEffect(*specialEffect);
                        specialEffect->model->sprite->setScale(missile->model->sprite->getScale());
                        specialEffect->limitedTime = true;
                        specialEffect->animation = "death";
                    }
                }

            selectedProp = nullptr;
            }

        this->active = false;

    }

    return true;
}
