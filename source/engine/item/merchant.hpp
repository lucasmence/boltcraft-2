#include <list>
#include "../object/object.hpp"

#pragma once

#ifndef MERCHANT_HPP
#define MERCHANT_HPP

enum class StockItemType {sitItem, sitAbility, sitPassive};

struct StockItem
{
    std::string item;
    int stock;
};

struct StockRarity
{
    int value;
    std::vector<StockItem> list;
};

class Manager;

class Model;

class Unit;

class Merchant: public Object
{
    public:
        sf::CircleShape* shadow;
        sf::Text* label;
        Model* model;
        Unit* customer;
        StockItemType type;
        float distance;
        float angle;
        float shadowPosition;
        int gold;
        bool active;
        int pageCurrent;
        int pageTotal;
        int limitBuy;
        int itemsBrought;
        int minimum;
        int maximum;
        bool sellback;
        bool stackSell;
        bool buyOnly;
        std::string typeString;
        std::string filename;
        std::string list;
        std::list<std::string> listStockPreloaded;

        Manager *manager;
        std::list<Object*> stockList;

        void initialization(sf::Vector2f position);
        Merchant(std::string filename, sf::Vector2f position, Manager *manager);
        Merchant(std::string filename, sf::Vector2f position, Manager *manager, std::list<std::string> stock);
        ~Merchant();

        bool update(float timer);
        bool load(std::string filename, sf::Vector2f position);
        bool open(Unit* customerUnit);
        bool close(bool playSound = true);
        bool loadHud();
        bool unloadHud();
        bool checkDistance(Unit* customerUnit);
        bool checkConditions();
        bool checkNonItemConditionsHud(Object* object);
        bool loadItemList(int total, std::string listname);
        bool generateItemList(std::list<std::string> list);
        bool updatePage(int value);
        bool buy(std::string name);
        bool sell(Object *object);
        bool goldSfx(bool isBuying = true);
        bool updateItemsCost(float discount = 0.f, float sellIncrease = 0.f);
        bool clearItemsList();
        int calculatePageSize();
};

#endif

