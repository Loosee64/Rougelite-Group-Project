/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StMedalDisplay
{
	sf::Texture m_texMedalDisplay;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

public:
	StMedalDisplay(Game& t_game);
	~StMedalDisplay();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);
};