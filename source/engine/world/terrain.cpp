#include "terrain.hpp"
#include "../manager.hpp"
#include "../library/mathLib.hpp"

Terrain::Terrain(std::string texturename, sf::Vector2f position, Manager *manager, bool defaultTerrain)
{
    Model *model = new Model(manager);
    this->model = model;
    this->model->load(texturename, position);
    this->allowTeleport = true;
    this->defaultTerrain = defaultTerrain;
    this->id = 0;
    this->autoPriority = 0;
    this->destroyable = this->model->checkAnimationName("death");
    this->destroyed = false;
    this->currentAnimation = "stand";
    this->model->animationSpeed += MathLib::getRandomNumberFloat(0.f, this->model->data.randomTick);
}

Terrain::~Terrain()
{
    this->model->manager->log->append("Destroying terrain...", this->id);
    delete this->model;
    this->allowTeleport = true;
}

bool Terrain::update(float timer)
{
    if (timer < 0.f)
        return false;

    std::string animation = currentAnimation;

    this->checkDestroy();

    if (this->destroyed && this->destroyable)
        animation = "death";

    this->model->playAnimation(animation, 0.f, timer);

    return true;
}

bool Terrain::checkDestroy()
{
    if (!this->destroyable)
        return false;

    if (!this->destroyed)
        for (auto& missile : this->model->manager->missiles)
            if (missile->data.earthbreaker == 1)
                if (missile->model->sprite->getGlobalBounds().intersects(this->model->sprite->getGlobalBounds()))
                {
                    this->destroyed = true;
                    break;
                }

    if (this->destroyed)
        for (auto& unit : this->model->manager->units)
            if (unit->alive && !unit->ethereal && !unit->terrainImmune)
                if (unit->model->sprite->getGlobalBounds().intersects(this->model->sprite->getGlobalBounds()))
                {
                    unit->alive = false;
                    return true;
                    break;
                }

    return true;
}

