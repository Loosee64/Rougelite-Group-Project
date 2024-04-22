/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StLoseScreen
{
	sf::Texture m_texLoseScreen;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

public:
	StLoseScreen(Game& t_game);
	~StLoseScreen();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);
};