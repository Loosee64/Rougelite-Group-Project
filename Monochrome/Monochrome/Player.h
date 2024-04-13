/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @date April 2024
/// </summary>

// Player class declaration
#pragma once

#include "SFML/Graphics.hpp"
#include "Globals.h"
<<<<<<< HEAD
enum class Direction
{
	North,
	South,
	East,
	West,
};
=======
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d



class Player
{
	// private data members
	sf::Sprite m_sprite;
	sf::Texture m_playerTexture;
	sf::Vector2f m_location;
	sf::Vector2f m_movement;
	int speed;
	int health = 6;
	int m_frames = 0;
	const int SPRITE_WIDTH = 64;
	bool m_alive{ true };
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;



public:
	Player();
	void update();
	void setupSprite();
//	void spriteDirection(Direction t_direction);
	void move(Direction t_direction);
	void checkBorder();
	sf::Sprite getSprite();
	sf::Vector2f getPosition();
	void damage();
	bool checkAlive();
	void reset();
	void setAlive();
	void regenHealth();
	void shootingDamage();
	int getHealth();
};