/// <summary>
/// Eyeris class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#pragma once
#include "Enemy.h"

class Eyeris : public Enemy
{
public:
	Eyeris();
	void update();
	void move();
	void fire();
	void turnTo(sf::Vector2f t_coords);
	
private:
	// private member variables
	sf::Vector2f facing;
	int count = 0;

	// Cialan variables

	// Kacie variables

	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	void beam();

};

