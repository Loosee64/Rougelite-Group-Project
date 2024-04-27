/// <summary>
/// Eyeris class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#pragma once
#include "Enemy.h"

class Eyeris : public Enemy
{
	Eyeris();
	void update();
	void move();
	
	void beam();
	sf::Vector2f facing;
	int count = 0;

public:
	void fire();
	void turnTo(sf::Vector2f t_coords);
	void animate();
	void animateSprite();
	void animateTransform();

};

