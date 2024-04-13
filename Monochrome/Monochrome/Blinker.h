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

private:
	// private member variables
	bool passive = true;
	int idling = 0;
	
	// private member functions
	void animate();
};

