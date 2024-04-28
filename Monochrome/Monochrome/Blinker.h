/// <summary>
/// Blinker class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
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
	
	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	
	void movePassive();
	void moveBy(sf::Vector2f t_moveV);
};