///<summary>
/// @author Cialan Patterson (C00297034)
///</summary>
#ifndef ROOM_GEN_HPP
#define ROOM_GEN_HPP

#include <SFML/Graphics.hpp>
#include <iostream>

class RoomGen {
public:
	// public member functions
	RoomGen();
	void generateNew(bool t_empty);
	sf::Color getRoom();

	// public member variables

private:
	//private member functions

	//private member variables and SFML objects
	sf::Color roomType; // temp, will be sf::Sprite
};

#endif
