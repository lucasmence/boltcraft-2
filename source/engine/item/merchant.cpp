#include "merchant.hpp"
#include "../manager.hpp"
#include "../library/mathLib.hpp"
#include "../library/playerLib.hpp"
#include <cstdlib>
#include <boost/lexical_cast.hpp>

void Merchant::initialization(sf::Vector2f position)
{
    this->type = StockItemType::sitItem;
    this->typeString = "item";
    this->distance = 200.f;
    this->angle = 0.f;
    this->shadowPosition = 0.f;
    this->active = false;
    this->gold = 0;
    this->model = nullptr;
    this->customer = nullptr;
    this->label = nullptr;
    this->manager = manager;
    this->stockList.clear();
    this->pageCurrent = 0;
    this->pageTotal = 0;
    this->limitBuy = 0;
    this->itemsBrought = 0;
    this->sellback = true;
    this->stackSell = false;
    this->buyOnly = false;
    this->shadow = nullptr;

    this->load(this->filename, position);
}

Merchant::Merchant(std::string filename, sf::Vector2f position, Manager* manager, std::list<std::string> stock)
{

    this->manager = manager;
    this->listStockPreloaded = stock;
    this->filename = filename;

    this->initialization(position);
}

Merchant::Merchant(std::string filename, sf::Vector2f position, Manager* manager)
{
    this->manager = manager;
    this->listStockPreloaded.clear();
    this->filename = filename;

    this->initialization(position);
}

Merchant::~Merchant()
{
    this->manager->log->append("Destroying merchant...");
    this->close();

    this->clearItemsList();

    if (this->model != nullptr)
        delete this->model;
    if (this->label != nullptr)
        delete this->label;
    if (this->shadow)
        delete this->shadow;
}

bool Merchant::checkConditions()
{
    if (this->limitBuy > 0 && this->itemsBrought >= this->limitBuy && this->stockList.size() > 0)
        this->clearItemsList();

    if (!this->active)
        return false;

    if (this->customer == nullptr)
    {
        this->close();
        return false;
    }

    if (!this->checkDistance(this->customer))
    {
        this->close();
        return false;
    }

    return true;
}

bool Merchant::update(float timer)
{
    if (timer <= 0.f || this->model == nullptr)
        return false;

    this->model->playAnimation("stand", this->angle, timer);
    this->label->setPosition(sf::Vector2f(this->model->sprite->getPosition().x +
                                          this->model->getDimensions().width / 2.f -
                                          this->label->getGlobalBounds().width / 2.f,
                                          this->model->sprite->getPosition().y - 20.f));

    if (this->shadow)
        this->shadow->setPosition(sf::Vector2f(this->model->getPosition(PositionRegion::prDefault).x + this->model->sprite->getGlobalBounds().height * (0.22f + this->shadowPosition),
                                               this->model->getPosition(PositionRegion::prDefault).y + this->model->sprite->getGlobalBounds().height * 0.8f));

    this->checkConditions();

    return true;
}

bool Merchant::load(std::string filename, sf::Vector2f position)
{
    json jsonFile = Json::loadFromFile("data/" + filename + ".json");
    
    this->setName(jsonFile.value("name", "unknown-merchant"));
    this->model = new Model(this->manager);
    this->model->load(Json::getValueFromList(jsonFile["models"], "value"), position);
    this->gold = MathLib::getRandomNumber(jsonFile["gold"].value("minimum", 0), jsonFile["gold"].value("maximum", 0));
    this->limitBuy = jsonFile.value("limit-buy", 0);

    this->label = new sf::Text;
    this->label->setFont(*this->manager->font);
    this->label->setCharacterSize(this->manager->fontSizeTiny);
    this->label->setFillColor(sf::Color::White);
    this->label->setString(constant::getField(this->manager->constantList, "MERCHANT", "HUD"));
    this->sellback = jsonFile.value("sellback", true);
    this->buyOnly = jsonFile.value("buy-only", false);
    this->minimum = jsonFile["stock"].value("minimum", 0);
    this->maximum = jsonFile["stock"].value("maximum", 0);
    this->list = jsonFile.value("list", "");
    this->shadowPosition = jsonFile.value("shadow-position", 0.f);

    this->typeString = jsonFile.value("type", "item");
    if (this->typeString == "item")
        this->type = StockItemType::sitItem;
    else if (this->typeString == "ability")
        this->type = StockItemType::sitAbility;
    else if (this->typeString == "passive")
        this->type = StockItemType::sitPassive;

    this->loadItemList(MathLib::getRandomNumber(this->minimum, this->maximum), this->list);
    
    jsonFile.clear();

    this->shadow = new sf::CircleShape(0.f);
    this->shadow->setFillColor(sf::Color(0, 0, 0, 64));
    this->shadow->setRadius(this->model->sprite->getGlobalBounds().width * 0.5f);
    this->shadow->setScale(0.5f, 0.25f);

    return true;
}

bool Merchant::checkDistance(Unit* customerUnit)
{
    return (MathLib::getDistance(customerUnit->model->getPosition(PositionRegion::prCenter), this->model->getPosition(PositionRegion::prCenter)) <= this->distance);
}

bool Merchant::open(Unit *customerUnit)
{ 
    if (this->active)
        return true;

    for (auto& merchant : this->manager->merchants)
        merchant->close(false);

    this->updateItemsCost(Stats::getAttribute(Stats::AttributeType::atMerchantDiscount, this->manager->hud->owner->stats));

    this->customer = customerUnit;
    this->loadHud();
    this->active = true;
    this->manager->hud->merchant = this;
    this->manager->playSound("hud/shop");

    return true;
}

bool Merchant::close(bool playSound)
{
    this->active = false;
    if (this->manager->hud != nullptr)
        this->manager->hud->setSellConfirmationPosition(nullptr);
    this->unloadHud();
    this->customer = nullptr;
    this->manager->hud->checkWeaponSwapHint();
    this->manager->hud->merchant = nullptr;
    this->updateItemsCost();
    if (playSound)
        this->manager->playSound("hud/shop-sound");
    return true;
}

bool Merchant::generateItemList(std::list<std::string> list)
{
    ItemType itemType = ItemType::itItem;
    std::string dataFolder = "items/";

    switch (this->type)
    {
        case (StockItemType::sitAbility):
        {
            itemType = ItemType::itAbility;
            dataFolder = "skills/";
            break;
        }
        case (StockItemType::sitPassive):
        {
            itemType = ItemType::itPassive;
            dataFolder = "passives/";
            break;
        }
    }

    if (this->listStockPreloaded.size() <= 0)
        for (auto& data : list)
            data = dataFolder + data;

    for (auto& data : list)
    {
        Item* item = new Item(data, sf::Vector2f(0.f, 0.f), this->manager, itemType);
        item->picked = true;
        this->stockList.emplace_back(item);
        this->manager->addItem(*item);
    }

    this->pageCurrent = 1;
    this->calculatePageSize();

    return true;
}

bool Merchant::loadItemList(int total, std::string listname)
{
    if (this->listStockPreloaded.size() > 0)
    {
        this->generateItemList(this->listStockPreloaded);
        return true;
    }

    if (total <= 0 || listname == "")
        return false;

    this->clearItemsList();

    std::list<std::string> list;
    list.clear();

    json jsonFile = Json::loadFromFile("data/merchants/lists/" + listname + ".json");

    if (this->typeString != jsonFile.value("type", "item"))
    {
        jsonFile.clear();
        return false;
    }
    
    std::vector<StockRarity> rarityListRaw;
    rarityListRaw.clear();

    int totalItems = 0;

    for (int fieldIndex = 0; fieldIndex < jsonFile["items"].size(); fieldIndex++)
    {
        StockRarity rarity;
        rarity.list.clear();
        rarity.value = jsonFile["items"][fieldIndex].value("rarity", 0);

        if (rarity.value < 1)
            continue;

        for (int subIndex = 0; subIndex < jsonFile["items"][fieldIndex]["items"].size(); subIndex++)
        {
            StockItem item;
            item.item = jsonFile["items"][fieldIndex]["items"][subIndex].value("value", "");
            item.stock = MathLib::getRandomNumber(jsonFile["items"][fieldIndex]["items"][subIndex].value("minimum", 0), 
                                                  jsonFile["items"][fieldIndex]["items"][subIndex].value("maximum", 0));
                
            rarity.list.emplace_back(item);
            totalItems++;
        }

        rarityListRaw.push_back(rarity);
    }

    std::vector<StockRarity> rarityList;
    rarityList.clear();

    std::vector<int> rarityValueList;
    rarityValueList.clear();

    int lowestValue = 0;
    int lastLowestValue = 0;
    int highestValue = 0;

    for (auto& rarity : rarityListRaw)
        if (rarity.value > highestValue)
            highestValue = rarity.value;
    do
    {
        for (auto& rarity : rarityListRaw)
            if ((rarity.value < lowestValue || lowestValue == 0) && rarity.value > lastLowestValue)
                lowestValue = rarity.value;

        lastLowestValue = lowestValue;

        for (auto& rarity : rarityListRaw)
            if (rarity.value == lowestValue)
            {
                rarityValueList.push_back(rarity.value);
                rarityList.push_back(rarity);
                break;
            }

        lowestValue = 0;

    } while (highestValue > lastLowestValue);

    if (total >= totalItems)
    {
        for (auto& rarity : rarityList)
            for (auto& item : rarity.list)
                for (int index = 0; index < item.stock; index++)
                    list.push_back(item.item);         
    }
    else
    {
        int itemsCount = 0;
        do
        {
            int choosenRarity = MathLib::getRandomNumberInterval(1, highestValue, rarityValueList);
            for (auto& rarity : rarityList)
                if (rarity.value == choosenRarity)
                {
                    int choosenItem = MathLib::getRandomNumber(0, rarity.list.size() - 1);
                    bool itemFound = false;
                    for (auto& data : list)
                        if (data == rarity.list.at(choosenItem).item)
                        {
                            itemFound = true;
                            break;
                        }

                    if (itemFound)
                        break;

                    for (int subIndex = 0; subIndex < rarity.list.at(choosenItem).stock; subIndex++)
                        list.push_back(rarity.list.at(choosenItem).item);

                    itemsCount++;
                    break;
                }
        } while (total > itemsCount);
    }

    MathLib::sortStringList(list);

    this->generateItemList(list);
   
    jsonFile.clear();
    return true;
}

bool Merchant::loadHud()
{
    this->unloadHud();

    this->calculatePageSize();
    this->manager->hud->merchantGold = this->gold;
    this->manager->hud->merchantPageTotal = this->pageTotal;
    this->manager->hud->merchantPageCurrent = this->pageCurrent;

    int indexView = 0;
    int indexItem = 0;
    int initCount = (this->pageCurrent-1) * this->manager->hud->merchantPageLimit;

    std::vector<std::string> listException;
    listException.clear();

    MathLib::sortObjectList(this->stockList);
 
    for (auto& object : this->stockList)
    { 
  
        bool foundException = false;
        for (auto& exception : listException)
            if (exception == object->getName())
            {
                foundException = true;
                break;
            }

        listException.push_back(object->getName());

        if (!this->checkNonItemConditionsHud(object) && initCount > indexItem)
            initCount++;

        if (initCount <= indexItem)
        {
            
            bool found = false;
            for (auto &item : this->manager->hud->merchantItems)
                if (!found && item->name == object->getName())
                {
                    item->stock++;
                    found = true;
                    break;
                }

            if (!found && indexView < this->manager->hud->merchantPageLimit && !foundException && this->checkNonItemConditionsHud(object))
            {  
                Item* item = (Item*)object;
                this->manager->hud->merchantItems.at(indexView)->icon->load(item->icon, sf::Vector2f(0.f, 0.f));
                this->manager->hud->merchantItems.at(indexView)->icon->sprite->scale(1.f, 1.f);
                this->manager->hud->merchantItems.at(indexView)->cost = item->buyValue;
                this->manager->hud->merchantItems.at(indexView)->stock = 1;
                this->manager->hud->merchantItems.at(indexView)->name = item->getName();
                this->manager->hud->merchantItems.at(indexView)->caption = item->caption;
                this->manager->hud->merchantItems.at(indexView)->active = true;

                this->manager->hud->merchantItems.at(indexView)->label->clear();
                indexView++;
            }       
        }
        
        if (!foundException)
            indexItem++;
    }

    this->manager->hud->merchant = this;
    this->manager->hud->updateMerchantData();
    return true;
}

bool Merchant::checkNonItemConditionsHud(Object *object)
{
    if ((this->type != StockItemType::sitAbility && this->type != StockItemType::sitPassive) || this->manager->hud->owner == nullptr)
        return true;

    Item* item = (Item*)object;

    switch (this->type)
    {
        case (StockItemType::sitAbility):
        {
            if (item->ability == nullptr)
                return false;

            for (auto& ability : this->manager->hud->owner->abilities)
                if (ability->getName() == item->ability->getName())
                    return false;

            break;
        }
        case (StockItemType::sitPassive):
        {
            if (item->passives.size() <= 0)
                return false;

            for (auto& passive : this->manager->hud->owner->passives)
                if (passive->getName() == item->passives.at(0)->getName())
                    return false;

            break;
        }
    }

    return true;
}

bool Merchant::updatePage(int value)
{
    int originalValue = this->pageCurrent;
    this->pageCurrent += value;

    if (this->pageCurrent > this->pageTotal)
        this->pageCurrent = this->pageTotal;
    if (this->pageCurrent <= 0)
        this->pageCurrent = 1;

    if (originalValue == this->pageCurrent)
        return false;

    this->loadHud();

    return true;
}

bool Merchant::unloadHud()
{
    for (auto& merchantItem : this->manager->hud->merchantItems)
    {
        merchantItem->icon->load("interface/icon-model-circle", sf::Vector2f(0.f, 0.f));
        merchantItem->icon->sprite->setScale(this->manager->hud->layoutScale.item, this->manager->hud->layoutScale.item);
        merchantItem->label->clear();
        merchantItem->active = false;
        merchantItem->name = "";
    }

    this->manager->hud->merchantPageCurrent = 1;
    this->manager->hud->merchantPageTotal = 1;
    return true;
}

int Merchant::calculatePageSize()
{
    float size = this->stockList.size();
    std::vector<std::string> listException;
    listException.clear();
    for (auto& object : this->stockList)
    {
        if (!this->checkNonItemConditionsHud(object))
        {
            size--;
            continue;
        } 

        bool found = false;
        for (auto &exception : listException)
            if (exception == object->getName())
            {
                found = true;
                break;
            }

        if (found)
            continue;

        int count = 0;
        listException.push_back(object->getName());
        for (auto& objectIndex : this->stockList)
            if (objectIndex->getName() == object->getName())
                count++;

        size -= count - 1;
    }

    this->pageTotal = ceil(size / this->manager->hud->merchantPageLimit);

    if (this->pageTotal < 1)
        this->pageTotal = 1;

    return this->pageTotal;
}

bool Merchant::buy(std::string name)
{
    bool buySuccessful = false;
    Object *objectFound = nullptr;

    for (auto &object : this->stockList)
        if (name == object->getName())
        {
            objectFound = object;
            Item* item = (Item*)object;

            if (playerLib::getGold(this->manager, this->customer->owner) >= item->buyValue)
            {
                item->picked = false;
                buySuccessful = item->pick(this->customer->inventory);
                if (!buySuccessful)
                {
                    switch (item->type) 
                    {
                        case (ItemType::itAbility):
                        {
                            if (item->ability != nullptr)
                                buySuccessful = this->customer->player->storage->addItem(nullptr, item->ability, nullptr, this->customer);
                            break;
                        }
                        case (ItemType::itPassive):
                        {
                            if (item->passives.size() > 0)
                                buySuccessful = this->customer->player->storage->addItem(nullptr, nullptr, item->passives.at(0), this->customer);
                            break;
                        }
                        default:
                        {
                            buySuccessful = this->customer->player->storage->addItem(item, nullptr, nullptr);
                            break;
                        }
                    }
                }
                
                item->picked = true;
            }
            else
                Damage::addFloatingText(this->manager,
                                        constant::getField(this->manager->constantList, "NOT-ENOUGH-GOLD", "HUD"),
                                        this->customer->model->getPosition(PositionRegion::prCenter),
                                        FloatingTextType::fttDialog,
                                        this->customer->owner);

            if (buySuccessful)
            {
                this->customer->player->statistics.totalGoldSpent += item->buyValue;
                this->customer->player->statistics.totalItemsPurchased++;

                playerLib::addGold(this->manager, this->customer->owner, -item->buyValue);
                this->gold += item->buyValue;
                this->goldSfx();

                this->itemsBrought++;
            }

            break;
        }

    if (buySuccessful && objectFound != nullptr)
    {
        this->stockList.erase(std::remove_if(this->stockList.begin(),
                                             this->stockList.end(),
                                             [objectFound](Object* object) {return objectFound == object; }),
                                             this->stockList.end());

        if (this->limitBuy > 0 && this->itemsBrought >= this->limitBuy)
            this->clearItemsList();

        this->loadHud();
    }  
    else if (!buySuccessful)
        this->manager->playSound("hud/error");

    return buySuccessful;
}

bool Merchant::clearItemsList()
{
    std::list<Item*> listItem;
    listItem.clear();

    for (auto& item : this->stockList)
        listItem.emplace_back((Item*)item);

    for (auto& item : listItem)
        this->manager->delItem(*item);

    listItem.clear();

    this->stockList.clear();

    return true;
}

bool Merchant::sell(Object* object)
{
    if (this->type != StockItemType::sitItem)
        return false;

    if (typeid(*object) != typeid(Item))
        return false;

    this->stackSell = false;
    Item* item = (Item*)object;

    if (this->gold >= item->sellValue && !this->buyOnly)
    {
        Item *itemMemory = item->drop(true);
        itemMemory->picked = true;
        itemMemory->dropped = false;
        playerLib::addGold(this->manager, this->customer->owner, itemMemory->sellValue);
        this->gold -= itemMemory->sellValue;
        this->goldSfx(false);

        this->stackSell = (itemMemory != item);
        
        if (this->sellback)
            this->stockList.push_back(itemMemory);
        else
            this->manager->delItem(*itemMemory);

        this->customer->player->statistics.totalItemsSold++;

        this->loadHud();
        return true;
    }
    else
    {
        this->manager->playSound("hud/error");

        if (this->gold < item->sellValue)
            Damage::addFloatingText(this->manager,
                                    constant::getField(this->manager->constantList, "MERCHANT-NO-GOLD", "HUD"),
                                    this->customer->model->getPosition(PositionRegion::prCenter),
                                    FloatingTextType::fttDialog,
                                    this->customer->owner);
    }
        
    this->loadHud();

    return false;
}

bool Merchant::goldSfx(bool isBuying)
{
    if (this->customer == nullptr)
        return false;

    SpecialEffect* specialEffect = new SpecialEffect(manager);
    specialEffect->load("special/gold-coin", this->customer->model->getPosition(PositionRegion::prCenter));
    specialEffect->model->sprite->setScale(1.f, 1.f);
    specialEffect->limitedTime = true;
    specialEffect->fade = true;
    specialEffect->timeLimitMax = 1.f;
    this->manager->addSpecialEffect(*specialEffect);

    if (isBuying)
        this->manager->playSound("hud/buy");
    else
        this->manager->playSound("hud/sell");

    return true;
}

bool Merchant::updateItemsCost(float discount, float sellIncrease)
{
    for (auto& object : this->stockList)
    {
        Item* item = (Item*)object;

        float buyValue = item->buyValueDefault * (1.f - discount);
        item->buyValue = MathLib::range(buyValue, 0.f, buyValue);
        
        float sellValue = item->sellValueDefault * (1.f + sellIncrease);
        item->sellValue = MathLib::range(sellValue, 0.f, sellValue);
    }
    return true;
}