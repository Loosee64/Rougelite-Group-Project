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

	//private member functions
	void animate();
	void animateSprite();
	void animateTransform();
};

