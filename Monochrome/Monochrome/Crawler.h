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
	
	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
};

