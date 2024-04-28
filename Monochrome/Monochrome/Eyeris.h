/// <summary>
/// Eyeris class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// </summary>
#pragma once
#include "Enemy.h"
#include "Bullet.h"

class Eyeris : public Enemy
{
public:
	Eyeris();
	void update();
	void move();
	sf::Sprite getBullet() { return o_bullet.getOrb(); }
	sf::FloatRect getHurtBox() { return o_bullet.getOrbBox(); }
	
private:
	// private member variables
	sf::Vector2f facing;
	int count = 0;

	// Cialan variables

	Bullet o_bullet;

	// Kacie variables
	void setUpTexture();

	int coolDown = 0;//used to change the sprite
	bool m_firing = false;//bool to see if eyeris is firing

	sf::Texture m_eyerisShoot;//texture for eyeris

	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	void beam();
	void fire();
	void turnTo(sf::Vector2f t_coords);

};

