#include "passiveAttributeStack.hpp"
#include "../../manager.hpp"

PassiveAttributeStack::PassiveAttributeStack()
{
    this->attributesLoaded = false;
    this->missileActive = false;
}
PassiveAttributeStack::~PassiveAttributeStack()
{
    this->destroyAbilities();
}

std::string PassiveAttributeStack::getField(std::string fieldName)
{
    if (fieldName == "scale")
        return TextLib::floatToString(this->getAttributesValue("scale"), 0);

    return Passive::getField(fieldName);
}

bool PassiveAttributeStack::load(json& jsonFile)
{
    Passive::load(jsonFile);
    
    this->missileActive = jsonFile.value("missile-active", false);
    
    this->missileData = missiles::load(jsonFile);
    this->missileData.casterPositionSpawn = false;
    this->missileData.range = 1.f;
    this->missileData.returnToCaster = true;
    this->missileData.singleTarget = false;
    this->missileData.wave = true;
    this->missileData.center = true;

    return true;
}

bool PassiveAttributeStack::updateAttributes()
{
    if (this->unit == nullptr)
    {
        this->attributeUpdate = false;
        return false;
    }

    if (this->attributesLoaded)
        return false;

    this->attributesLoaded = true;

    for (auto& saveDataGeneralIndex : this->manager->saveDataGeneralList)
        if (saveDataGeneralIndex.key == this->getName() && saveDataGeneralIndex.id == this->unit->getId())
            for (auto& attributeIndex : this->attributes)
                if (attributeIndex.name == saveDataGeneralIndex.stringValue)
                    attributeIndex.value = saveDataGeneralIndex.floatValue;

    for (auto& attributeIndex : this->attributes)
        for (auto& unitAttributeIndex : this->unit->stats->attributes)
            if (unitAttributeIndex.name == attributeIndex.name)
                unitAttributeIndex.bonus += attributeIndex.value; 

    return true;
}

bool PassiveAttributeStack::update(float timer)
{
    this->updateAttributes();

    return Passive::update(timer);
}
bool PassiveAttributeStack::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    this->generateMissile();

    for (auto& attributeIndex : this->attributes)
    {
        float attributeValue = this->getAttributesValue("scale", attributeIndex.name);
        attributeIndex.value += attributeValue;
        
        for (auto & unitAttributeIndex : this->unit->stats->attributes)
            if (unitAttributeIndex.name == attributeIndex.name)
                unitAttributeIndex.bonus += attributeValue;

        save::saveDataGeneral(this->manager, save::SaveDataGeneral{this->unit->getId(), this->getName(), attributeIndex.name, 0, attributeIndex.value});
    }

    return true;
}

bool PassiveAttributeStack::generateMissile()
{
    if (!this->missileActive)
        return false;

    Missile* missile = new Missile(this->missileData, this->data.unitValue->model->getPosition(PositionRegion::prCenter), this->unit);
    missile->returnToCasterActive = true;
    missile->target(this->unit->model->getPosition(PositionRegion::prCenter), this->missileData.selfAngle);
    this->manager->addMissile(*missile);

    return true;
}
