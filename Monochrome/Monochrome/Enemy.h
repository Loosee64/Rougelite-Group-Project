/// <summary>
/// Enemy class declaration
/// children: Blinker, Crawler, Eyeris, Giant
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// </summary>

#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <SFML/Graphics.hpp>
#include "Globals.h"
#include <iostream>

/// <summary>
/// Parent class for game Enemies
/// </summary>
class Enemy
{
public:
	// public member functions
	sf::Sprite getBody();
	sf::FloatRect getHitBox();
	sf::Vector2f getPosition();
	bool checkBounds(sf::FloatRect t_bullet);
	void setPlayerPos(sf::Vector2f t_pos);
	void respawn();

protected:
	// Cialan variables
	sf::Vector2f playerPos;

	// Kacie variables
	sf::Vector2i m_textureRectSize;

	// access for enemy types
	sf::Sprite m_sprite;
	sf::Texture m_texture;
	sf::Vector2f m_location;

	int health;
	int max_health;



private:

	// private member functions
	void damage();
	void death();

	// private member variables

	// Cialan variables

	// Kacie variables
	
};

#endif // ENEMY_HPP