<<<<<<< HEAD
//
//class StMainMenu
//{
//	
//	sf::RectangleShape m_rectShapeBG;
//	Game& m_game;
//
//public:
//	StMainMenu(Game& t_game);
//	~StMainMenu();
//
//	void OnUpdate(sf::Time t_deltaTime);
//	void OnProcessEvents(sf::Event& t_event);
//	void OnRender(sf::RenderWindow& t_window);
//};
=======
/// <summary>
/// State class, Game::Update/ProcessEvents/Render routed through this if selected
/// @author RoBert McGregor (C00302210)
/// </summary>
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>

#include "Globals.h"

class Game;

// const int M_NUM_OF_BUTTONS = 2;

const std::array<std::string, 2> M_TEXTS_BUTTONS = { "Play", "Quit" };

class StMainMenu
{
	

	sf::Texture m_texMainMenu;
	sf::RectangleShape m_rectShapeBG;
	Game& m_game;

	sf::Texture m_texButton01;		// Button texture for main menu
	sf::Text m_textButtons[M_TEXTS_BUTTONS.size()]; // Button text content
	sf::Vector2f m_button_locations[M_TEXTS_BUTTONS.size()]; // Location of button drawings

	const float M_BUTTON_WIDTH = 250.0f; // Width per button
	const float M_BUTTON_HEIGHT = 70.0f; // Height per button
	
	const float M_BUTTON_LEFT = (SCREEN_WIDTH - M_BUTTON_WIDTH) * 0.5f; // Diff between screen & button width halved.
	const float M_SCREEN_TOP_TO_BUT_OFFSET = 150.0f; // Top offset to button area
	const float M_GAP_BETWEEN_BUTS = 50.0f;

public:
	StMainMenu(Game& t_game);
	~StMainMenu();

	void OnUpdate(sf::Time t_deltaTime);
	void OnProcessEvents(sf::Event& t_event);
	void OnRender(sf::RenderWindow& t_window);

	void InitMenu();
};
>>>>>>> 417bd8af7de95e610a2b953df1018d2a47807605
