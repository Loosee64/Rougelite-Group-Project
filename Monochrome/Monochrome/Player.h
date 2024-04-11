// Player class declaration
#pragma once

#include "SFML/Graphics.hpp"

class Player
{
	// private data members
	sf::Sprite m_sprite;
	sf::Texture m_playerTexture;

	sf::Vector2f m_location;
	sf::Vector2f m_movement;
	int speed;
	int health = 2;
	const int SPRITE_WIDTH = 64;
	bool m_alive{ true };

public:
	Player();
	void setupSprite();
	void spriteDirection(int t_direction);
	void move(int t_direction);
	void checkBorder();
	sf::Sprite getSprite();
	sf::Vector2f getPosition();
	void damage();
	bool checkAlive();
	void reset();
	void setAlive();

};