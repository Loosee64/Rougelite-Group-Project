/// <summary>
/// @author Cialan Patterson
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407)
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>
#ifndef GAME_HPP
#define GAME_HPP
/// <summary>
/// include guards used so we don't process this file twice
/// same as #pragma once
/// Don't forget the endif at the bottom
/// </summary>

#include <SFML/Graphics.hpp>
#include <random>
#include <time.h>
#include "RoomGen.h"
#include "Globals.h"
#include "Player.h"
#include "Bullet.h"
#include "Blinker.h"
#include "Crawler.h"
#include "UpgradeStation.h"

// Includes for state classes, with preface 'St
#include "StSplashScreen.h"
#include "StMainMenu.h"
#include "StGameplay.h"
#include "StGameplayPause.h"
#include "StInvMap.h"
#include "StInvMedals.h"
#include "StInvWeapons.h"
#include "StLoseScreen.h"
#include "StWinScreen.h"
#include "StMedalDisplay.h"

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

class Game
{
public:
	Game();
	~Game();
	/// <summary>
	/// main method for game
	/// </summary>
	void run();
	static void setGameState(GameState t_gameStateNew);
	static GameState getGameState();
	void processEventsTempKeys(sf::Event t_event);
	sf::View getCamera();

private:
	Player detective;
	Bullet bullet;
	Blinker blinker;
	Crawler crawler;
	UpgradeStation upStation; 

	static GameState s_gameStateCur; // Used to branch overall game behavior.

	void processEvents();
	void processKeys(sf::Event t_event);
	void update(sf::Time t_deltaTime);
	void updateStates(sf::Time t_deltaTime);
	void render();
	void renderStates(sf::RenderWindow& t_window);
	
	void setupFontAndText();
	void setupSprite();
	void setupRoomArray();
	// void move(); // RoB: Do we need to get rid of this now we have moveRoom? CP: No. This was removed, probably added back in a merge by mistake.
	void processEventsStates(sf::Event t_event);
	void updateCamera(sf::Vector2f t_playerPos);
	void moveRoom();
	void checkCollisions();
	void playerMovement();
	sf::Vector2f normaliseMove(sf::Vector2f t_vector);
	void borderCheck();
	int boomEffect(sf::Vector2f t_target, sf::CircleShape t_body, int t_min, int t_max);

	sf::Sprite m_doors[4];
	sf::RenderWindow m_window; // main SFML window
	sf::Font m_ArialBlackfont; // font used by message
	sf::Text m_welcomeMessage; // text used for message on screen
	sf::Texture m_logoTexture; // texture used for sfml logo
	sf::Sprite m_logoSprite; // sprite used for sfml logo
	sf::View m_camera;
	sf::Vector2f m_defaultCentre;
	sf::Vector2f m_offset;
	sf::Vector2f m_boomPos;
	sf::Vector2f m_playerSafePos; //Used for the upgrade station, position before Player collided

	StSplashScreen m_stSplashScreen{ *this }; // Screen for opening of game
	StMainMenu m_stMainMenu{ *this }; // Screen for main menu
	StGameplay m_stGameplay{ *this }; // Gameplay state, displays hud
	StGameplayPause m_stGameplayPause{ *this }; // Pause during gameplay, shows Pause indicator
	StInvMap m_stInvMap{ *this }; // Pause gameplay, show current map.
	StInvMedals m_stInvMedals{ *this }; // Pause gameplay, show current medals.
	StInvWeapons m_stInvWeapons{ *this }; // Pause gameplay, show acquired weaps and state
	StLoseScreen m_stLoseScreen{ *this }; // Gameplay ends, end data shown, link to MainMenu
	StMedalDisplay m_stMedalDisplay{ *this }; // Open in Detective Office, continue gameplay
	StWinScreen m_stWinScreen{ *this }; // Gameplay ends, end data shown - restart cycle?

	sf::Texture m_texMainMenu;
	sf::Texture m_texGameplayPause;
	sf::Texture m_texInvWeapons;
	sf::Texture m_texInvMedals;
	sf::Texture m_texInvMap;
	sf::Texture m_texMedalDisplay;
	sf::Texture m_texWinScreen;
	sf::Texture m_texLoseScreen;

	int m_boomFinish;
	bool m_boomTrigger{ false }; //bool for when the shotgun 2 boom activates
	bool m_maxBoomReached{ false }; //bool for if the boom effect has reached maximum radius yet
	bool m_exitGame; // control exiting game

	// rooms array and controllers
	
	///<summary>
	/// object array to store room data 
	/// <para> index = vector.y * MAX_COL + vector.x </para>
	/// vector.x = index % MAX_COL,
	/// vector.y = index / MAX_COL
	///</summary>
	RoomGen m_roomsArray[MAX_ROW * MAX_COL];
	sf::Vector2i roomPos{ 0, 0 }; // vector position of current room in array 
	int canMoveRoom = 0; // temp timer to move through rooms array more smoothly
	sf::Vector2f mousePos;
	int m_frames{ 60 };
};

#endif // !GAME_HPP

/* RoB: Some probably unnessary typing, delete this if state switching works
sf::RectangleShape m_rectShapeSplashScreen;
sf::RectangleShape m_rectShapeMainMenu;
sf::RectangleShape m_rectShapeGameplayPause;
sf::RectangleShape m_rectShapeInvWeapons;
sf::RectangleShape m_rectShapeInvMedals;
sf::RectangleShape m_rectShapeInvMap;
sf::RectangleShape m_rectShapeMedalDisplay;
sf::RectangleShape m_rectShapeWinScreen;
sf::RectangleShape m_rectShapeLoseScreen;
*/