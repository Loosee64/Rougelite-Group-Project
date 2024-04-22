#include "StLoseScreen.h"

// FORWARD DEPENDENCY
#include "Game.h"

StLoseScreen::StLoseScreen(Game& t_game) : m_game{ t_game }
{
	sf::Vector2f screenSize = sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT);
	m_rectShapeBG.setSize(screenSize);
	sf::Vector2f midScreen = screenSize * 0.5f;
	m_rectShapeBG.setOrigin(midScreen);
	m_rectShapeBG.setPosition(midScreen);
	if (!m_texLoseScreen.loadFromFile("ASSETS\\IMAGES\\TEMP_STATE_IMAGES\\StateLoseScreen768x576.png"))
	{
		std::cout << "StateLoseScreen768x576 load failed" << std::endl;
	}
	m_rectShapeBG.setTexture(&m_texLoseScreen);
}

StLoseScreen::~StLoseScreen() {}

/// <summary>
/// If this state is current, Game::Update() routed through here.
/// </summary>
/// <param name="t_deltaTime">DeltaTime copied in</param>
void StLoseScreen::OnUpdate(sf::Time t_deltaTime)
{
	// std::cout << "I be running LOSE_SCREEN.";
}

/// <summary>
/// If this state is current, Game::ProcessEvents() routed through here
/// </summary>
/// <param name="t_event">Current event referenced in</param>
void StLoseScreen::OnProcessEvents(sf::Event& t_event)
{
	m_game.processEventsTempKeys(t_event);
}

/// <summary>
/// If this state is current, Game::Render() routed through here
/// </summary>
/// <param name="t_window">Target window referenced in</param>
void StLoseScreen::OnRender(sf::RenderWindow& t_window)
{
	t_window.setView(t_window.getDefaultView()); // Reset view to default for screen furniture
	t_window.draw(m_rectShapeBG);
}