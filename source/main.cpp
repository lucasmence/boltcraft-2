#include <SFML/Graphics.hpp>
#include <vector>

#include "engine/manager.hpp"

int main()
{
    GlobalSettings settings;
    settings.caption = "Boltcraft II Redux Edition";
    settings.version = "2.44b";
    settings.author = "Mence, 2025";
    settings.multiplayer = false;
    settings.fog = true;
    settings.useRest = false;
    settings.food = true;
    settings.deathParticle = true;

    sf::ContextSettings contextSettings;
    contextSettings.antialiasingLevel = 10;

    sf::RenderWindow *window = new sf::RenderWindow(sf::VideoMode(1280, 720), settings.caption, sf::Style::Default, contextSettings);

    Manager *manager = new Manager(settings);
    manager->window = window;
    manager->setView();
    manager->mapsListAllowed = { };

    while (window->isOpen())
    {
        sf::Event event;

        while (window->pollEvent(event))
            manager->event(event);

        manager->update();
    }

    delete manager;

    return 0;
}
