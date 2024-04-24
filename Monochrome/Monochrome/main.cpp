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
#include "StateGlobals.h"
#include <random>
#include <time.h>


Game game;

void run();
void update(sf::Time t_deltaTime);
void render();
void setupStates();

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
	setupStates();
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	const float fps{ 60.0f };
	sf::Time timePerFrame = sf::seconds(1.0f / fps); // 60 fps
	
	while (game.m_window.isOpen()) {
		game.processEvents(); // as many as possible
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > timePerFrame)
		{
			timeSinceLastUpdate -= timePerFrame;
			game.processEvents(); // at least 60 fps
			game.update(timePerFrame); //60 fps
			update(timePerFrame);
		}
		render();
	}
}

void update(sf::Time t_deltaTime)
{
	switch (currentState)
	{
	case GameState::SplashScreen:
		updateSplashScreen();
		break;
	case GameState::MainMenu:
		updateMainMenu();
		break;
	case GameState::Gameplay:
		updateGameplay();
		break;
	case GameState::GameplayPause:
		updateGameplayPause();
		break;
	case GameState::InvWeapons:
		updateInvWeapons();
		break;
	case GameState::InvMedals:
		updateInvMedal();
		break;
	case GameState::InvMap:
		updateInvMap();
		break;
	case GameState::MedalDisplay:
		updateMedalDisplay();
		break;
	case GameState::WinScreen:
		updateWinScreen();
		break;
	case GameState::LoseScreen:
		updateLoseScreen();
		break;
	default:
		break;
	}
}

void render()
{
	if (currentState == GameState::Gameplay)
	{
		game.render();
		game.m_window.display();
		return;
	}
	if (currentState == GameState::GameplayPause) {
		sf::RectangleShape fade;
		fade.setFillColor(sf::Color(0U, 0U, 0U, 150U));
		fade.setSize(sf::Vector2f{SCREEN_WIDTH, SCREEN_HEIGHT});
		game.m_window.draw(fade);
		return;
	}
	game.m_window.clear();
	if (currentState == GameState::SplashScreen) {
		rectShapeBG.setTexture(&texSplashScreen);
	}
	else if (currentState == GameState::MainMenu) {
		rectShapeBG.setTexture(&texMainMenu);
	}
	else if (currentState == GameState::InvWeapons) {
		rectShapeBG.setTexture(&texInvWeapons);
	}
	else if (currentState == GameState::InvMedals) {
		rectShapeBG.setTexture(&texInvMedals);
	}
	else if (currentState == GameState::InvMap) {
		rectShapeBG.setTexture(&texInvMap);
	}
	else if (currentState == GameState::MedalDisplay) {
		rectShapeBG.setTexture(&texMedalDisplay);
	}
	else if (currentState == GameState::WinScreen) {
		rectShapeBG.setTexture(&texWinScreen);
	}
	else if (currentState == GameState::LoseScreen) {
		rectShapeBG.setTexture(&texLoseScreen);
	}
	game.m_window.draw(rectShapeBG);
	game.m_window.display();
	// game.m_window.setView(game.m_window.getDefaultView()); // Reset view to default for screen furniture
	// renderStates(m_window); // Drawing State visuals  - usually hud and non-gameplay stuff
}

void setupStates()
{
	sf::Vector2f screenSize = sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT);
	rectShapeBG.setSize(screenSize);
	sf::Vector2f midScreen = screenSize * 0.5f;
	rectShapeBG.setOrigin(midScreen);
	rectShapeBG.setPosition(midScreen);
	if (!texGameplayPause.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateGamePlayPause768x576.png"))
	{
		std::cout << "StateGamePlayPause768x576 load failed" << std::endl;
	}
	if (!texInvMap.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateInvMap768x576.png"))
	{
		std::cout << "StateInvMap768x576 load failed" << std::endl;
	}
	if (!texInvMedals.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateInvMedals768x576.png"))
	{
		std::cout << "StateInvMedals768x576 load failed" << std::endl;
	}
	if (!texInvWeapons.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateInvWeapons768x576.png"))
	{
		std::cout << "StateInvWeapons768x576 load failed" << std::endl;
	}
	if (!texLoseScreen.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateLoseScreen768x576.png"))
	{
		std::cout << "StateLoseScreen768x576 load failed" << std::endl;
	}
	if (!texMainMenu.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateMainMenu768x576.png"))
	{
		std::cout << "StateMainMenu768x576 load failed" << std::endl;
	}
	if (!texMedalDisplay.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateMedalDisplay768x576.png"))
	{
		std::cout << "StateMedalDisplay768x576 load failed" << std::endl;
	}
	if (!texSplashScreen.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateSplashScreen768x576.png"))
	{
		std::cout << "SplashScreen768x576 load failed" << std::endl;
	}
	if (!texWinScreen.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateWinScreen768x576.png"))
	{
		std::cout << "StateWinScreen768x576 load failed" << std::endl;
	}
	currentState = GameState::SplashScreen;
	rectShapeBG.setTexture(&texSplashScreen);
}