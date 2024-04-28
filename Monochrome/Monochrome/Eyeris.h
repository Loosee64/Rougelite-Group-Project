/// <summary>
/// Eyeris class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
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

	void setUpTexture();

	int coolDown = 0;
	bool m_firing = false;

	sf::Texture m_eyerisShoot;

	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	void beam();

};

