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
	sf::Vector2f getPosition() { return m_sprite.getPosition(); }

private:
	// private member variables
	bool m_passive = true;
	int m_idling = 0;
	bool m_idleUp = true;
	
	// private member functions
	void animate();
};