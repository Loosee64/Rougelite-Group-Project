/// <summary>
/// Giant class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// </summary>
#pragma once
#include "Enemy.h"

class Giant : public Enemy
{
public:
	Giant();
	void update();
	void move();

private:
	//private member variables
	
	// Cialan variables

	// Kacie variables
	void setUpTextures();
	Direction m_direction = Direction::South;
	bool m_attacking = true;//bool to see if player is idle

	sf::Texture m_giantDeathBack;//texture for the death of player back
	sf::Texture m_giantDeathFront;//texture for the death of player front
	sf::Texture m_giantDeathSide;//texture for the death of player side

	sf::Texture m_giantWalkBack;//texture for the walk of player back
	sf::Texture m_giantWalkFront;//texture for the walk of player front
	sf::Texture m_giantWalkSide;//texture for the walk of player side

	sf::Texture m_giantAttackBack;//texture for idle of player back
	sf::Texture m_giantAttackFront;//texture for idle of player front
	sf::Texture m_giantAttackSide;//texture for idle of player side

	int giantAttackFrames = 0;//current frame
	float giantAttackFramesCounter = 0.0f;
	float giantAttackFramesIncrement = 0.3f;//increments frame

	int giantWalkFrames = 0;//current frame
	float giantWalkFramesCounter = 0.0f;
	float giantWalkFramesIncrement = 0.3f;//increments frame

	int giantDeathFrames = 0;//current frame
	float giantDeathFramesCounter = 0.0f;
	float giantDeathFramesIncrement = 0.3;//increments frame
	//private member functions
	void animate();
	void animateSprite();
	void animateTransform();
};

