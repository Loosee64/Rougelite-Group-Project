/// <summary>
/// @author Cialan Patterson (C00297034)
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include "Globals.h"

enum class GameState		// States for game, currently without 'MedalScreen'
{
	SplashScreen,
	MainMenu,
	Gameplay,
	GameplayPause,
	InvWeapons,		// Might make sense to do separate enums for Inventory,
	InvMedals,		// but this project is so small it's probably more
	InvMap,			// convenient to be able to swap on one var.
	MedalDisplay,
	WinScreen,
	LoseScreen
};

GameState currentState = GameState::SplashScreen;

sf::Texture texDefaultRoom;
sf::RectangleShape rectShapeBG;
sf::Texture texGameplayPause;
sf::Texture texInvMap;
sf::Texture texInvMedals;
sf::Texture texInvWeapons;
sf::Texture texLoseScreen;
sf::Texture texMainMenu;
sf::Texture texMedalDisplay;
sf::Texture texSplashScreen;
sf::Texture texWinScreen;

void updateSplashScreen();
void updateMainMenu();
void updateGameplay();
void updateGameplayPause();
void updateInvWeapons();
void updateInvMedal();
void updateInvMap();
void updateMedalDisplay();
void updateWinScreen();
void updateLoseScreen();
// Hud stuff goes here - RoB

void updateSplashScreen()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
		currentState = GameState::Gameplay;
	}
}

void updateMainMenu()
{
}

void updateGameplay()
{
}

void updateGameplayPause()
{
}

void updateInvWeapons()
{
}

void updateInvMedal()
{
}

void updateInvMap()
{
}

void updateMedalDisplay()
{
}

void updateWinScreen()
{
}

void updateLoseScreen()
{
}