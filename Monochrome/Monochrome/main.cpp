/// <summary>
/// Monochrome prototype
/// IDAD/Games Games Design Big Project 2024
/// 
/// @author Cialan Patterson (C00297034)
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407) 
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>

#ifdef _DEBUG 
#pragma comment(lib,"sfml-graphics-d.lib") 
#pragma comment(lib,"sfml-audio-d.lib") 
#pragma comment(lib,"sfml-system-d.lib") 
#pragma comment(lib,"sfml-window-d.lib") 
#pragma comment(lib,"sfml-network-d.lib") 
#else 
#pragma comment(lib,"sfml-graphics.lib") 
#pragma comment(lib,"sfml-audio.lib") 
#pragma comment(lib,"sfml-system.lib") 
#pragma comment(lib,"sfml-window.lib") 
#pragma comment(lib,"sfml-network.lib") 
#endif 

#include "Game.h"
#include <random>
#include <time.h>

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

void run();
void update();
void render();

/// <summary>
/// main enrtry point
/// </summary>
/// <returns>success or failure</returns>
int main()
{
	srand(time(nullptr));
	run();
	
	return 1; // success
}

/// <summary>
/// main game loop
/// update 60 times per second,
/// process update as often as possible and at least 60 times per second
/// draw as often as possible but only updates are on time
/// if updates run slow then don't render frames
/// </summary>
void run()
{
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	const float fps{ 60.0f };
	sf::Time timePerFrame = sf::seconds(1.0f / fps); // 60 fps

	GameState state = GameState::SplashScreen;
	Game game;
	while (game.m_window.isOpen()) {
		game.processEvents(); // as many as possible
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > timePerFrame)
		{
			timeSinceLastUpdate -= timePerFrame;
			game.processEvents(); // at least 60 fps
			game.update(timePerFrame); //60 fps
		}
		game.run();
	}
}

void update()
{

}

void render()
{
	m_window.clear(m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getRoom()); // temp clear the screen to the color of the room generated
	updateCamera(detective.getPosition());
	m_window.draw(bullet.getBoom());
	m_window.draw(upStation.getBody());
	m_window.draw(detective.getSprite());
	m_window.draw(bullet.getSprite());
	m_window.draw(blinker.getBody());
	m_window.draw(bullet.getFlames());
	m_window.draw(m_doors[0]);
	m_window.draw(m_doors[1]);
	m_window.draw(m_doors[2]);
	m_window.draw(m_doors[3]);

	renderStates(m_window); // Drawing State visuals  - usually hud and non-gameplay stuff
	
	m_window.display();
}