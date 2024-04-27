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

GameState currentState = GameState::SplashScreen; // current state game is in

// sf::Texture texDefaultRoom; // default room texture 
sf::RectangleShape rectShapeBG; // rectangle shape to render to screen
sf::Texture texGameplayPause; // pause screen 
sf::Texture texInvMap; // map screen
sf::Texture texInvMedals; // medals screen
sf::Texture texInvWeapons; // weapons screen
sf::Texture texLoseScreen; // game over screen
sf::Texture texMainMenu; // main menu screen
sf::Texture texMedalDisplay; // medal display
sf::Texture texSplashScreen; // splash screen
sf::Texture texWinScreen; // game win screen

void updateSplashScreen();
void updateMainMenu(sf::RenderWindow& t_window);
void updateGameplay();
void updateGameplayPause();
void updateInvWeapons();
void updateInvMedal();
void updateInvMap();
void updateMedalDisplay();
void updateWinScreen();
void updateLoseScreen();
// Hud stuff goes here - RoB

/// <summary>
/// checks if space key pressed to move on to gameplay
/// Q key pressed > move to gameplay
/// space key pressed > move to main menu
/// </summary>
void updateSplashScreen()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
		currentState = GameState::Gameplay;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
		currentState = GameState::MainMenu;
	}
}

/// <summary>
/// enter key pressed > move to gameplay
/// escape key pressed > end game
/// </summary>
void updateMainMenu(sf::RenderWindow& t_window)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
		currentState = GameState::Gameplay;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
		t_window.close();
	}
}

void updateGameplay()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
		currentState = GameState::GameplayPause;
	}
}

void updateGameplayPause()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
		currentState = GameState::MainMenu;
	}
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