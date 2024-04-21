#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Globals.h"

class Game;

class StSplashScreen
{
	sf::Texture m_texSplashScreen;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

public:
	StSplashScreen(Game& t_game);
	~StSplashScreen();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);
};