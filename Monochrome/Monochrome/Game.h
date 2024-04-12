/// <summary>
/// @author Cialan Patterson
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407)
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>
#ifndef GAME_HPP
#define GAME_HPP
/// <summary>
/// include guards used so we don't process this file twice
/// same as #pragma once
/// Don't forget the endif at the bottom
/// </summary>
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Bullet.h"
#include "Globals.h"

class Game
{
public:
	Game();
	~Game();
	/// <summary>
	/// main method for game
	/// </summary>
	void run();

private:

	Player detective;
	Bullet bullet;

	void processEvents();
	void processKeys(sf::Event t_event);
	void update(sf::Time t_deltaTime);
	void render();
	
	void setupFontAndText();
	void setupSprite();

	sf::RenderWindow m_window; // main SFML window
	sf::Font m_ArialBlackfont; // font used by message
	sf::Text m_welcomeMessage; // text used for message on screen
	sf::Texture m_logoTexture; // texture used for sfml logo
	sf::Sprite m_logoSprite; // sprite used for sfml logo

	sf::View m_camera;

	bool m_exitGame; // control exiting game

	sf::Vector2f mousePos;

	int m_frames{ 60 };
};

#endif // !GAME_HPP

