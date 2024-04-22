/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StGameplay
{
	sf::Texture m_texDefaultRoom;
	sf::RectangleShape m_rectShapeBG;
	// Hud stuff goes here - RoB
	Game& m_game;

public:
	StGameplay(Game& t_game);
	~StGameplay();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event t_event);
	void OnRender(sf::RenderWindow& t_window);
};