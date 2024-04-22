/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @date April 2024
/// </summary>

// Player class declaration
#pragma once

#include "SFML/Graphics.hpp"
#include "Globals.h"



class Player
{
	// private data members
	sf::Sprite m_sprite;
	sf::Texture m_playerTexture;
	sf::Vector2f m_location;
	sf::Vector2f m_movement;
	int speed;
	int max_health = 6;
	int health = 6;
	int m_frames = 0;
	bool m_alive{ true };
	



public:
	Player();
	void update();
	void setupSprite();
//	void spriteDirection(Direction t_direction);
	sf::Vector2f move(Direction t_direction);
	void checkBorder();
	sf::Sprite getSprite();
	sf::Vector2f getPosition();
	void setPosition(sf::Vector2f t_newPos) { m_location = t_newPos; }
	void damage();
	bool checkAlive();
	void reset();
	void setAlive();
	void regenHealth();
	void shootingDamage(Weapon t_weapon);
	int getHealth();
	sf::FloatRect getHitBox();
	void upgradeHealth();
};