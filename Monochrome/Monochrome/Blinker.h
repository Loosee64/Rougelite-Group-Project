/// <summary>
/// Blinker class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// 'author Kacie Franklin (C00299407)
/// </summary>
#pragma once
#include "Enemy.h"
#include "Bullet.h"

class Blinker : public Enemy
{
public:
	Blinker();
	void update();
	void move();
	sf::Sprite getBullet() { return o_bullet.getOrb(); }
	sf::FloatRect getHurtBox() { return o_bullet.getOrbBox(); }
private:
	// private member variables
	bool m_passive = true;
	int m_idling = 0;
	bool m_idleUp = true;
	sf::Vector2f jump;
	// Cialan variables
	Bullet o_bullet;

	void moveAggro();
	void shoot();

	// Kacie variables
	void setUpTexture();

	Direction m_direction = Direction::South;
	bool m_teleport = false;//bool to check if Blinker is teleporting

	sf::Texture m_blinkerAttackModeBack;//texture for blinker attack back
	sf::Texture m_blinkerAttackModeFront;//texture for blinker attack front
	sf::Texture m_blinkerAttackModeSide;//texture for blinker attack side

	sf::Texture m_blinkerDeathBack;//texture for blinker death back
	sf::Texture m_blinkerDeathFront;//texture for blinker death front
	sf::Texture m_blinkerDeathSide;//texture for blinker death side 

	sf::Texture m_blinkerTeleportBack;//texture for blinker teleport back
	sf::Texture m_blinkerTeleportFront;//texture for blinker teleport front
	sf::Texture m_blinkerTeleportSide;//texture for blinker teleport side

	sf::Texture m_blinkerIdleBack;//texture for blinker idle back
	sf::Texture m_blinkerIdleFront;//texture for blinker idle front
	sf::Texture m_blinkerIdleSide;//texture for blinker idle side
	
	int blinkerIdleFrames = 0;//current frame
	float blinkerIdleFramesCounter = 0.0f;
	float blinkerIdleFramesIncrement = 0.3f;//increments frame

	int blinkerAttackFrames = 0;//current frame
	float blinkerAttackFramesCounter = 0.0f;
	float blinkerAttackFramesIncrement = 0.3f;//increments frame

	int blinkerTeleportFrames = 0;//current frame
	float blinkerTeleportFramesCounter = 0.0f;
	float blinkerTeleportFramesIncrement = 0.3f;//increments frame

	int blinkerDeathFrames = 0;//current frame
	float blinkerDeathFramesCounter = 0.0f;
<<<<<<< HEAD
	float blinkerDeathFramesIncrement = 0.3;//increments frame
=======
	float blinkerDeathFramesIncrement = 0.3f;
>>>>>>> fcafe2704839a89b3ba6a628a0eaffb3237330ef
	
	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	
	void movePassive();
	void moveBy(sf::Vector2f t_moveV);
};