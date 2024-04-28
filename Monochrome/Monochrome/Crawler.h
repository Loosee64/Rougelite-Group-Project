/// <summary>
/// Crawler class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// </summary>
#pragma once
#include "Enemy.h"

class Crawler : public Enemy
{
public:
	Crawler();
	void update();
	void move();

private:
	// private member variables
	bool attacking = false;
	float speed = 1.f;
	// Cialan variables

	// Kacie variables
	void setUpTextures();

	Direction m_direction = Direction::South;
	bool m_idle = true;

	sf::Texture m_crawlerAttackBack;//texture for crawler attack back
	sf::Texture m_crawlerAttackFront;//texture for crawler attack front
	sf::Texture m_crawlerAttackSide;//texture for crawler attack side

	sf::Texture m_crawlerDeathBack;//texture for crawler death back 
	sf::Texture m_crawlerDeathFront;//texture for crawler death front
	sf::Texture m_crawlerDeathSide;//texture for crawler death side

	sf::Texture m_crawlerWalkBack;//texture for crawler walk back
	sf::Texture m_crawlerWalkFront;//texture for crawler walk front
	sf::Texture m_crawlerWalkSide;//texture for crawler walk side

	sf::Texture m_crawlerIdleBack;//texture for crawler idle back
	sf::Texture m_crawlerIdleFront;//texture for crawler idle front
	sf::Texture m_crawlerIdleSide;//texture for crawler idle side

	int crawlerIdleFrames = 0;//current frame
	float crawlerIdleFramesCounter = 0.0f;
	float crawlerIdleFramesIncrement = 0.3f;//frame increment

	int crawlerAttackFrames = 0;//current frame
	float crawlerAttackFramesCounter = 0.0f;
	float crawlerAttackFramesIncrement = 0.3f;//frame increment

	int crawlerWalkFrames = 0;//current frame
	float crawlerWalkFramesCounter = 0.0f;
	float crawlerWalkFramesIncrement = 0.3f;//frame increment

	int crawlerDeathFrames = 0;//current frame
	float crawlerDeathFramesCounter = 0.0f;
<<<<<<< HEAD
	float crawlerDeathFramesIncrement = 0.3;//frame increment
=======
	float crawlerDeathFramesIncrement = 0.3f;
>>>>>>> fcafe2704839a89b3ba6a628a0eaffb3237330ef

	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
};

