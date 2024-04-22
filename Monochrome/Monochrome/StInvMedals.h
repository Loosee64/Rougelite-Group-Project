/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StInvMedals
{
	sf::Texture m_texInvMedals;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

public:
	StInvMedals(Game& t_game);
	~StInvMedals();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);
};