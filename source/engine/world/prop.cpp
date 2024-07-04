#include "prop.hpp"
#include "../manager.hpp"
#include "../library/sfxLib.hpp"

Prop::Prop(std::string texturename, sf::Vector2f position, Manager *manager, int variationValue)
{
    Model *model = new Model(manager);
    this->model = model;
    this->model->load(texturename, position, ModelDivision::mdDefault, variationValue);
    this->setName("prop");
    this->setType(2);
    this->deathAllowed = false;
    this->destructible = false;
    this->active = true;
    this->edges.clear();              
}

Prop::~Prop()
{
    this->model->manager->log->append("Destroying prop...");

    if (this->edges.size() > 0)
    {
        std::vector<int> edgeList;
        std::vector<Edge> edgeListRecovery = this->model->manager->worldMap->edges;
        edgeList.clear();

        for (auto& edge : this->edges)
        {
            int index = 0;
            for (auto& subEdge : this->model->manager->worldMap->edges)
                if (edge.positionBegin == subEdge.positionBegin && edge.positionEnd == subEdge.positionEnd)
                {
                    edgeList.push_back(index);
                    break;
                }
                else
                    index++; 
        }
            
        this->model->manager->worldMap->edges.clear();

        int index = 0;
        for (auto& edge : edgeListRecovery)
        {
            if (!(std::find(edgeList.begin(), edgeList.end(), index) != edgeList.end()))
                this->model->manager->worldMap->edges.emplace_back(edge);

            index++;
        }

        edgeListRecovery.clear();
        edgeList.clear();
        this->edges.clear();
    }

    if ((this->model->manager->currentGameEvent == CurrentGameEvent::cgeStage || this->model->manager->currentGameEvent == CurrentGameEvent::cgeCinematic) && 
        (this->deathAllowed || this->destructible))
        sfxlib::add(this->model->manager,
                    this->model->filename,
                    "",
                    this->model->getPosition(PositionRegion::prCenter),
                    "death",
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
                    false);

    delete this->model;
}

bool Prop::generateMapEdges()
{
    this->edges.clear();

    Manager* manager = this->model->manager;

    if (this->model->data.edges.width > 0.f)
    {
        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left + this->model->data.edges.width, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left, this->model->sprite->getGlobalBounds().top + +this->model->data.edges.top + +this->model->data.edges.height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left + this->model->data.edges.width, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left + this->model->data.edges.width, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top + this->model->data.edges.height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top + +this->model->data.edges.height),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left + this->model->data.edges.width, this->model->sprite->getGlobalBounds().top + this->model->data.edges.top + this->model->data.edges.height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        this->edgeCollision = sf::FloatRect(this->model->sprite->getGlobalBounds().left + this->model->data.edges.left,
            this->model->sprite->getGlobalBounds().top + this->model->data.edges.top,
            this->model->data.edges.width,
            this->model->data.edges.height);
    }
    else
    {
        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left, this->model->sprite->getGlobalBounds().top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->sprite->getGlobalBounds().width, this->model->sprite->getGlobalBounds().top) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left, this->model->sprite->getGlobalBounds().top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left, this->model->sprite->getGlobalBounds().top + this->model->sprite->getGlobalBounds().height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->sprite->getGlobalBounds().width, this->model->sprite->getGlobalBounds().top),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->sprite->getGlobalBounds().width, this->model->sprite->getGlobalBounds().top + this->model->sprite->getGlobalBounds().height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        manager->worldMap->edges.emplace_back(Edge{
            sf::Vector2f(this->model->sprite->getGlobalBounds().left, this->model->sprite->getGlobalBounds().top + this->model->sprite->getGlobalBounds().height),
            sf::Vector2f(this->model->sprite->getGlobalBounds().left + this->model->sprite->getGlobalBounds().width, this->model->sprite->getGlobalBounds().top + this->model->sprite->getGlobalBounds().height) });

        this->edges.push_back(EdgeProp{ manager->worldMap->edges.back().positionBegin, manager->worldMap->edges.back().positionEnd });

        this->edgeCollision = this->model->sprite->getGlobalBounds();
    }

    if (manager->stageLoading)
        this->edges.clear();

    return true;
}

bool Prop::update(float timer)
{

    if (timer >= 0.f)
    {
        this->model->playAnimation("stand", 0, timer);
    }

    return true;
}