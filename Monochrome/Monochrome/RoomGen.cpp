///<summary>
/// @author Cialan Patterson (C00297034)
///</summary>
#include "RoomGen.h"

/// <summary>
/// default constructor
/// </summary>
RoomGen::RoomGen() {
    generateNew(true);
}

/// <summary>
/// generate a new room
/// </summary>
/// <param name="t_empty"> true if the room can be empty, rooms that can't be empty include the player starting room </param>
void RoomGen::generateNew(bool t_canBeEmpty) {
    int num = 0;
    if (t_canBeEmpty) {
        num = rand() % 8; // 3 / 8 chance of being empty
    }
    else {
        num = rand() % 5; // can never be empty
    }

    switch (num) {
    case 0:
        roomType = sf::Color::Blue; // item room
        break;
    case 1:
        roomType = sf::Color::Red; // challenge room
        break;
    case 2:
        roomType = sf::Color::Green; // shop room
        break;
    case 3:
        roomType = sf::Color::Cyan; // safe room
        break;
    case 4:
        roomType = sf::Color::Magenta; // enemy room
        break;
    default:
        roomType = sf::Color::Black; // empty (null) room
        break;
    }
}

/// <summary>
/// return the room data to draw in Game.cpp
/// </summary>
/// <returns>sf::Color to clear the window with, will be sf::Sprite in final</returns>
sf::Color RoomGen::getRoom()
{
    return roomType;
}

sf::Vector2f RoomGen::getSize()
{
    return sf::Vector2f(roomSize);
}

sf::FloatRect RoomGen::getRoomObj(int t_index)
{
    if (t_index < 0 || t_index > numObjects) {
        return sf::FloatRect(0.f, 0.f, 0.f, 0.f);
    }
    return roomObjects[t_index];
}

int RoomGen::getNumObj()
{
    return numObjects;
}
