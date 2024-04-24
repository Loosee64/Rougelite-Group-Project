///<summary>
/// @author Cialan Patterson (C00297034)
///</summary>
#ifndef ROOM_GEN_HPP
#define ROOM_GEN_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include "Globals.h"

class RoomGen {
public:
	// public member functions
	RoomGen();
	void generateNew(bool t_empty);
	sf::Color getRoom();
	sf::Vector2f getSize();

	// public member variables

private:
	//private member functions

	//private member variables and SFML objects
	sf::Color roomType; // temp, will be sf::Sprite
	sf::Vector2i roomSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
};

#endif
