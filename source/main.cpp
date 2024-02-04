#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <windows.h>

#include "game-core-system/manager.hpp"
#include "game-core-system/external/steam/steam_api.h"

#pragma comment(lib, "steam_api")

extern "C" void __cdecl SteamAPIDebugTextHook(int nSeverity, const char* pchDebugText)
{
	if (nSeverity >= 1)
	{
		int x = 3;
		(void)x;
	}
}

int main()
{
    GlobalSettings settings;
    settings.caption = "boltcraft-2.37b-alpha";
    settings.version = "2.37b-alpha";
    settings.author = "Mence, 2024";
    settings.steam = false;
    settings.multiplayer = false;
    settings.fog = true;
    settings.useRest = false;
    settings.food = true;
    settings.deathParticle = true;

    if (settings.steam)
    {
		if (SteamAPI_RestartAppIfNecessary(k_uAppIdInvalid))
		{
			return EXIT_FAILURE;
		}

		if (!SteamAPI_Init())
		{
			MessageBox(NULL, L"Steam must be running to play this game. \nSteamAPI_Init() required.", L"Error code: 901", MB_ICONINFORMATION);
			return EXIT_FAILURE;
		}
    }

    sf::ContextSettings contextSettings;
    contextSettings.antialiasingLevel = 10;

    sf::RenderWindow *window = new sf::RenderWindow(sf::VideoMode(1280, 720), settings.caption, sf::Style::Default, contextSettings);

    Manager *manager = new Manager(settings);
    manager->window = window;
    manager->setView();
    manager->mapsListAllowed = {
        "forest-01",
        "forest-02",
        "forest-03",
        "forest-04",
        "forest-05",
        "forest-06",
        "forest-07",
        "forest-boss",
        "forest-gate",
        "forest-cursed-woods",
        "forest-merchant",
        "forest-oasis",
        "forest-shrine",
        "forest-village",
        "sandbox",
        "menu-1",
        "menu-2",
        "tutorial-chamber" };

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
