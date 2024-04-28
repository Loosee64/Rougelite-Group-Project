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

	sf::Texture m_crawlerAttackBack;
	sf::Texture m_crawlerAttackFront;
	sf::Texture m_crawlerAttackSide;

	sf::Texture m_crawlerDeathBack;
	sf::Texture m_crawlerDeathFront;
	sf::Texture m_crawlerDeathSide;

	sf::Texture m_crawlerWalkBack;
	sf::Texture m_crawlerWalkFront;
	sf::Texture m_crawlerWalkSide;

	sf::Texture m_crawlerIdleBack;
	sf::Texture m_crawlerIdleFront;
	sf::Texture m_crawlerIdleSide;

	int crawlerIdleFrames = 0;
	float crawlerIdleFramesCounter = 0.0f;
	float crawlerIdleFramesIncrement = 0.3f;

	int crawlerAttackFrames = 0;
	float crawlerAttackFramesCounter = 0.0f;
	float crawlerAttackFramesIncrement = 0.3f;

	int crawlerWalkFrames = 0;
	float crawlerWalkFramesCounter = 0.0f;
	float crawlerWalkFramesIncrement = 0.3f;

	int crawlerDeathFrames = 0;
	float crawlerDeathFramesCounter = 0.0f;
	float crawlerDeathFramesIncrement = 0.3f;

	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
};

