/// <summary>
/// Blinker class declaration
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#pragma once
#include "Enemy.h"

class Blinker : public Enemy
{
public:
	Blinker();
	void update();
	void move();

private:
	// private member variables
	bool m_passive = true;
	int m_idling = 0;
	bool m_idleUp = true;
	sf::Vector2f jump;
	// Cialan variables

	// Kacie variables
	
	// private member functions
	void animate();
	void animateSprite();
	void animateTransform();
	
	void movePassive();
	void moveBy(sf::Vector2f t_moveV);
};