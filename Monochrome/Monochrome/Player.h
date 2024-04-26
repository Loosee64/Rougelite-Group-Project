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
	sf::Sprite m_sprite; //Sprite for Player
	sf::Texture m_playerTexture; //Texture for Player sprite
	sf::Vector2f m_location; //Location of Player
	sf::Vector2f m_movement; //Movement for Player
	int speed; //Speed of Player movement 
	int max_health = 6; //Maximum health for Player
	int health = 6; //Current health for Player
	int m_frames = 0; //Frame counter
	bool m_alive{ true }; //Bool for if the Player is alive
	



public:
	Player();
	void update();
	void setupSprite();
//	void spriteDirection(Direction t_direction);
	sf::Vector2f move(Direction t_direction);
	void moveBy(sf::Vector2f t_move);
	sf::Sprite getSprite();
	sf::Vector2f getPosition();
	int getSpeed() { return speed; }
	void setPosition(sf::Vector2f t_newPos) { m_location = t_newPos; }
	void damage();
	bool checkAlive();
	void reset();
	void setAlive();

	void regenHealth();
	void playerHealth();

	void shootingDamage(Weapon t_weapon);
	int getHealth();
	sf::FloatRect getHitBox();
	void upgradeHealth();
	void setPlayerHealth(int valueAddedToHealth);
	void death();
};