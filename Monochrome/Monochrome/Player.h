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

	//Kacie's Variables
	sf::Vector2i m_textureRectSize;//used for the width and height of the animation frames

	void setUpTextures();
	void animationSprite(Direction t_direction);
	//void checkDirection();

	Direction m_direction = Direction::South;
	bool m_idle = true;//bool to see if player is idle

	sf::Texture m_healthBulletChamberTexture;//texture for player health bullet chamber
	sf::Sprite m_bulletChamberSprite;//sprite for health bullet chamber
	sf::Sprite m_healthBulletSprite;//sprite for health bullet
	sf::Texture m_healthBulletTexture;//texture for health bullet

	sf::Texture m_playerDeathBack;//texture for the death of player back
	sf::Texture m_playerDeathFront;//texture for the death of player front
	sf::Texture m_playerDeathSide;//texture for the death of player side

	sf::Texture m_playerWalkBack;//texture for the walk of player back
	sf::Texture m_playerWalkFront;//texture for the walk of player front
	sf::Texture m_playerWalkSide;//texture for the walk of player side

	sf::Texture m_playerIdleBack;//texture for idle of player back
	sf::Texture m_playerIdleFront;//texture for idle of player front
	sf::Texture m_playerIdleSide;//texture for idle of player side

	int playerIdleFrames = 0;//current frame
	float playerIdleFramesCounter = 0.0f;
	float playerIdleFramesIncrement = 0.3f;//increments frame

	int playerWalkFrames = 0;//current frame
	float playerWalkFramesCounter = 0.0f;
	float playerWalkFramesIncrement = 0.3f;//increments frame

	int playerDeathFrames = 0;//current frame
	float playerDeathFramesCounter = 0.0f;
<<<<<<< HEAD
	float playerDeathFramesIncrement = 0.3;//increments frame
=======
	float playerDeathFramesIncrement = 0.3f;
>>>>>>> fcafe2704839a89b3ba6a628a0eaffb3237330ef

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

	void regenHealth();

	void shootingDamage(Weapon t_weapon);
	int getHealth();
	sf::FloatRect getHitBox();
	void upgradeHealth();
	void setPlayerHealth(int valueAddedToHealth);
	void death();
};