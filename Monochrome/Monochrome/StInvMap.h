/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StInvMap
{
	sf::Texture m_texInvMap;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

public:
	StInvMap(Game& t_game);
	~StInvMap();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);
};