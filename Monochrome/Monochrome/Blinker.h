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
	bool m_teleport = false;

	sf::Texture m_blinkerAttackModeBack;
	sf::Texture m_blinkerAttackModeFront;
	sf::Texture m_blinkerAttackModeSide;

	sf::Texture m_blinkerDeathBack;
	sf::Texture m_blinkerDeathFront;
	sf::Texture m_blinkerDeathSide;

	sf::Texture m_blinkerTeleportBack;
	sf::Texture m_blinkerTeleportFront;
	sf::Texture m_blinkerTeleportSide;

	sf::Texture m_blinkerIdleBack;
	sf::Texture m_blinkerIdleFront;
	sf::Texture m_blinkerIdleSide;
	//const int IDLE_FRAMES_SIDE;
	//const int IDLE_FRAMES_BACK;
	//const int IDLE_FRAMES_FRONT;
	int blinkerIdleFrames = 0;
	float blinkerIdleFramesCounter = 0.0f;
	float blinkerIdleFramesIncrement = 0.3f;

	int blinkerAttackFrames = 0;
	float blinkerAttackFramesCounter = 0.0f;
	float blinkerAttackFramesIncrement = 0.3f;

	int blinkerTeleportFrames = 0;
	float blinkerTeleportFramesCounter = 0.0f;
	float blinkerTeleportFramesIncrement = 0.3f;

	int blinkerDeathFrames = 0;
	float blinkerDeathFramesCounter = 0.0f;
	float blinkerDeathFramesIncrement = 0.3;
	
	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	
	void movePassive();
	void moveBy(sf::Vector2f t_moveV);
};