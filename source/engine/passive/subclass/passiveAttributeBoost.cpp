#include "passiveAttributeBoost.hpp"
#include "../../manager.hpp"

PassiveAttributeBoost::PassiveAttributeBoost()
{
    Stats::Stats* stats = new Stats::Stats;
    this->stats = stats;
    this->attributesLoaded = false;
    this->restore = false;
}
PassiveAttributeBoost::~PassiveAttributeBoost()
{
    delete this->stats;
    this->destroyAbilities();
}

std::string PassiveAttributeBoost::getField(std::string fieldName)
{
    if (fieldName == "level")
        return boost::lexical_cast<std::string>(this->stats->level);
    if (fieldName == "health")
        return boost::lexical_cast<std::string>(this->stats->healthMaxBonus);
    if (fieldName == "health-regeneration")
        return TextLib::floatToString(this->stats->healthRegenerationBonus, 2);
    if (fieldName == "energy")
        return boost::lexical_cast<std::string>(this->stats->energyMaxBonus);
    if (fieldName == "energy-regeneration")
        return TextLib::floatToString(this->stats->energyRegenerationBonus, 2);
    if (fieldName == "armor-physical")
        return TextLib::floatToString(this->stats->armorPhysicalBonus, 2);
    if (fieldName == "armor-magical")
        return TextLib::floatToString(this->stats->armorMagicalBonus, 2);
    if (fieldName == "movement-speed")
        return boost::lexical_cast<std::string>(this->stats->movementSpeedBonus);
    if (fieldName == "tenacity")
        return boost::lexical_cast<std::string>(this->stats->tenacityBonus);
    if (fieldName == "sight-radius")
        return boost::lexical_cast<std::string>(this->stats->sightRadius);
    if (fieldName == "critical-chance")
        return TextLib::floatToString(this->stats->criticalChance, 2);
    if (fieldName == "weapon-damage")
        return TextLib::floatToString(this->stats->weaponDamage * 100.f, 0);
    if (fieldName == "gold-gathering")
        return TextLib::floatToString(this->stats->goldGathering * 100.f, 0);
    if (fieldName == "adrenaline-received")
        return TextLib::floatToString(this->stats->adrenalineReceived * 100.f, 0);
    if (fieldName == "merchant-discount")
        return TextLib::floatToString(this->stats->merchantDiscount * 100.f, 0);

    if (this->stats->attributes.size() > 0)
        for (auto& attribute : this->stats->attributes)
            if (fieldName == attribute.name)
                return boost::lexical_cast<std::string>(Stats::getAttributeDirect(attribute, this->stats, false));
            else if (fieldName == attribute.name + "-CAPTION")
                return this->manager->language->getField("ATTRIBUTES", attribute.name);

    return Passive::getField(fieldName);
}

bool PassiveAttributeBoost::load(json& jsonFile)
{
    Passive::load(jsonFile);
    this->restore = jsonFile.value("restore", false);

    this->loadStats(jsonFile);
    
    return true;
}
bool PassiveAttributeBoost::update(float timer)
{
    this->updateAttributes();

    return Passive::update(timer);
}
bool PassiveAttributeBoost::trigger(UnitListenerEvent event, PassiveData data)
{
    if (!Passive::trigger(event, data))
        return false;

    return true;
}

bool PassiveAttributeBoost::loadStats(json& jsonFile)
{
    if (jsonFile["stats"].size() > 0)
    {
        this->stats->healthMaxBonus = jsonFile["stats"].value("health", 0.f);
        this->stats->healthRegenerationBonus = jsonFile["stats"].value("health-regeneration", 0.f);
        this->stats->energyMaxBonus = jsonFile["stats"].value("energy", 0.f);
        this->stats->energyRegenerationBonus = jsonFile["stats"].value("energy-regeneration", 0.f);
        this->stats->armorPhysicalBonus = jsonFile["stats"].value("armor-physical", 0.f);
        this->stats->armorMagicalBonus = jsonFile["stats"].value("armor-magical", 0.f);
        this->stats->movementSpeedBonus = jsonFile["stats"].value("movement-speed", 0.f);
        this->stats->tenacityBonus = jsonFile["stats"].value("tenacity", 0.f);
        this->stats->sightRadius = jsonFile["stats"].value("sight-radius", 0.f);
        this->stats->criticalChance = jsonFile["stats"].value("critical-chance", 0.f);
        this->stats->weaponDamage = jsonFile["stats"].value("weapon-damage", 0.f);
        this->stats->goldGathering = jsonFile["stats"].value("gold-gathering", 0.f);
        this->stats->adrenalineReceived = jsonFile["stats"].value("adrenaline-received", 0.f);
        this->stats->merchantDiscount = jsonFile["stats"].value("merchant-discount", 0.f);
    }
    
    this->loadAttributes(jsonFile);

    return true;
}

bool PassiveAttributeBoost::loadAttributes(json& jsonFile)
{
    std::string group = "attributes";
    for (int fieldIndex = 0; fieldIndex < jsonFile[group].size(); fieldIndex++)
    {
        Stats::Attribute attribute;
        attribute.reset();
        attribute.name = jsonFile[group][fieldIndex].value("name", "");
        attribute.base = jsonFile[group][fieldIndex].value("value", 0.f);
        this->stats->attributes.emplace_back(attribute);
    }
    return true;
}

bool PassiveAttributeBoost::updateAttributes()
{
    if (this->attributesLoaded || !this->unit)
        return false;

    this->attributesLoaded = true;

    this->activateBoost();

    return true;
}

bool PassiveAttributeBoost::activateBoost()
{

    this->unit->stats->armorMagicalBonus += this->stats->armorMagicalBonus;
    this->unit->stats->armorPhysicalBonus += this->stats->armorPhysicalBonus;
    this->unit->stats->energyMaxBonus += this->stats->energyMaxBonus;
    this->unit->stats->energyRegenerationBonus += this->stats->energyRegenerationBonus;
    this->unit->stats->healthMaxBonus += this->stats->healthMaxBonus;
    this->unit->stats->healthRegenerationBonus += this->stats->healthRegenerationBonus;
    this->unit->stats->movementSpeedBonus += (this->stats->movementSpeedBonus / 100.f);
    this->unit->stats->tenacityBonus += this->stats->tenacityBonus;
    this->unit->stats->sightRadius += this->stats->sightRadius;
    this->unit->stats->criticalChance += this->stats->criticalChance;
    this->unit->stats->weaponDamage += this->stats->weaponDamage;
    this->unit->stats->goldGathering += this->stats->goldGathering;
    this->unit->stats->merchantDiscount += this->stats->merchantDiscount;
    this->unit->stats->adrenalineReceived += this->stats->adrenalineReceived;
    Stats::copyAttributes(this->stats, this->unit->stats, false);

    if (this->restore && this->gotThisTurn)
    {
        Stats::addOrSetAttribute(Stats::AttributeType::atHealth, this->unit->stats, this->stats->healthMaxBonus);
        Stats::addOrSetAttribute(Stats::AttributeType::atEnergy, this->unit->stats, this->stats->energyMaxBonus);
    }

    if (this->stats->attributes.size() > 0)
        for (auto& ability : this->unit->abilities)
            ability->setAttributeUpdate(true);
    return true;
}

bool PassiveAttributeBoost::deactivateBoost()
{
    this->unit->stats->armorMagicalBonus -= this->stats->armorMagicalBonus;
    this->unit->stats->armorPhysicalBonus -= this->stats->armorPhysicalBonus;
    this->unit->stats->energyMaxBonus -= this->stats->energyMaxBonus;
    this->unit->stats->energyRegenerationBonus -= this->stats->energyRegenerationBonus;
    this->unit->stats->healthMaxBonus -= this->stats->healthMaxBonus;
    this->unit->stats->healthRegenerationBonus -= this->stats->healthRegenerationBonus;
    this->unit->stats->movementSpeedBonus -= (this->stats->movementSpeedBonus / 100.f);
    this->unit->stats->tenacityBonus -= this->stats->tenacityBonus;
    this->unit->stats->sightRadius -= this->stats->sightRadius;
    this->unit->stats->criticalChance -= this->stats->criticalChance;
    this->unit->stats->weaponDamage -= this->stats->weaponDamage;
    this->unit->stats->goldGathering -= this->stats->goldGathering;
    this->unit->stats->merchantDiscount -= this->stats->merchantDiscount;
    this->unit->stats->adrenalineReceived -= this->stats->adrenalineReceived;
    Stats::takeAttributes(this->stats, this->unit->stats, false);

    if (this->stats->attributes.size() > 0)
        for (auto& ability : this->unit->abilities)
            ability->setAttributeUpdate(true);

    return true;
}