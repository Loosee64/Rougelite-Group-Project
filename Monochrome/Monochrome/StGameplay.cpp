#include "StGameplay.h"

// FORWARD DEPENDENCY
#include "Game.h"

StGameplay::StGameplay(Game& t_game) : m_game{ t_game }
{
	// Setup HUD here
}

StGameplay::~StGameplay() {}

/// <summary>
/// If this state is current, Game::Update() routed through here.
/// </summary>
/// <param name="t_deltaTime">DeltaTime copied in</param>
void StGameplay::OnUpdate(sf::Time t_deltaTime)
{
	// std::cout << "I be running GAMEPLAY.";
}

/// <summary>
/// If this state is current, Game::ProcessEvents() routed through here
/// </summary>
/// <param name="t_event">Current event referenced in</param>
void StGameplay::OnProcessEvents(sf::Event t_event)
{
	m_game.processEventsTempKeys(t_event);
}

/// <summary>
/// If this state is current, Game::Render() routed through here
/// </summary>
/// <param name="t_window">Target window referenced in</param>
void StGameplay::OnRender(sf::RenderWindow& t_window)
{
	t_window.setView(t_window.getDefaultView()); // Reset view to default for screen furniture
	// t_window.draw(m_rectShapeBG); Draw hud elements here.
}
