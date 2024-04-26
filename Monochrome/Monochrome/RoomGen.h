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
	void setupRoom();
	void generateNew(bool t_empty);
	void generateNew(RoomType t_type);
	void deleteRoom();
	void update();
	void enter();
	RoomType getRoom();
	sf::Sprite& getSprite();
	sf::Vector2f getSize();
	sf::FloatRect getRoomObj(int t_index);
	int getNumObj();
	int getNumEnemy(int t_enemyType);
	bool isEmpty();
	bool checkWide() { return isWide; }
	bool checkTall() { return isTall; }
	void setDoorTrue(int t_doorPrime);
	int getDoorPositions();
	void setConjoined(int t_sourceRoom);
	int getSourceRoom();
	// public member variables

private:
	
	//private member functions
	void setupTextures();
	void setRoomTexture();
	void randomiseEnemies();
	void spawnEnemies();
	void updateEnemies();

	//private member variables and SFML objects
	sf::Sprite roomSprite;
	sf::Texture roomTexture;
	sf::Texture textures[9]; // room textures, stored in the order of RoomType enum class
	sf::Vector2i roomSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
	sf::FloatRect roomObjects[5];
	bool doors[8] = {false, false, false, false, false, false, false, false}; // true if door
	bool isWide = false;
	bool isTall = false;
	int doorsPrimeExpression = 1;
	int numDoors = 4;
	int numObjects = 0;
	bool roomCleared = false;
	RoomType roomType = RoomType::Null;

	int numBlinker = 0;
	int numCrawler = 0;
	int numEyeris = 0;
	bool bossFight = false;

	int sourceRoom = -1;
};

#endif
