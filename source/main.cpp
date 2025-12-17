#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <windows.h>

#include "engine/manager.hpp"
#include "engine/external/steam/steam_api.h"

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
    settings.caption = "Heroes of Mushroom Village";
    settings.version = "build 1";
    settings.author = "Mence, 2025";
    settings.steam = false;
    settings.multiplayer = false;
    settings.fog = true;
    settings.useRest = false;
    settings.food = false;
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
