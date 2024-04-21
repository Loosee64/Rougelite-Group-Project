#include "StSplashScreen.h"

// FORWARD DEPENDENCY
#include "Game.h"

StSplashScreen::StSplashScreen(Game& t_game) : m_game{t_game}
{
	m_rectShapeBG.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
	m_rectShapeBG.setOrigin(m_rectShapeBG.getSize() * 0.5f);
	m_rectShapeBG.setPosition(m_game.getCamera().getCenter()); // Set image pos to cam center
	if (!m_texSplashScreen.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateSplashScreen.png"))
	{
		std::cout << "SplashScreen load failed" << std::endl;
	}
	m_rectShapeBG.setTexture(&m_texSplashScreen);
}

StSplashScreen::~StSplashScreen(){}

void StSplashScreen::OnUpdate(sf::Time t_deltaTime)
{
	// std::cout << "I be running SPLASH_SCREEN.";
}

void StSplashScreen::OnProcessEvents(sf::Event& t_event)
{
	if (sf::Keyboard::F1 == t_event.key.code)
	{
		m_game.setGameState(GameState::SplashScreen);
	}
	if (sf::Keyboard::F2 == t_event.key.code)
	{
		m_game.setGameState(GameState::MainMenu);
	}
	if (sf::Keyboard::F3 == t_event.key.code)
	{
		m_game.setGameState(GameState::Gameplay);
	}
	if (sf::Keyboard::F4 == t_event.key.code)
	{
		m_game.setGameState(GameState::GameplayPause);
	}
	if (sf::Keyboard::F5 == t_event.key.code)
	{
		m_game.setGameState(GameState::InvWeapons);
	}
	if (sf::Keyboard::F6 == t_event.key.code)
	{
		m_game.setGameState(GameState::InvMedals);
	}
	if (sf::Keyboard::F7 == t_event.key.code)
	{
		m_game.setGameState(GameState::InvMap);
	}
	if (sf::Keyboard::F8 == t_event.key.code)
	{
		m_game.setGameState(GameState::MedalDisplay);
	}
	if (sf::Keyboard::F9 == t_event.key.code)
	{
		m_game.setGameState(GameState::WinScreen);
	}
	if (sf::Keyboard::F10 == t_event.key.code)
	{
		m_game.setGameState(GameState::LoseScreen);
	}
}

void StSplashScreen::OnRender(sf::RenderWindow& t_window)
{
	m_rectShapeBG.setPosition(m_game.getCamera().getCenter()); // Set image pos to cam center
	t_window.draw(m_rectShapeBG);
}
