///<summary>
/// Definition for room generator class
/// @author Cialan Patterson (C00297034)
///</summary>
#include "RoomGen.h"

/// <summary>
/// default constructor
/// </summary>
RoomGen::RoomGen() {
    
}

/// <summary>
/// Initialise room, load textures from file into array. Wipe current room and 
/// generate new room with 1/3 chance of being empty. Assign room sprite and
/// scale.
/// </summary>
void RoomGen::setupRoom()
{
    setupTextures();
    generateNew(true);
    roomSprite.setTextureRect(sf::IntRect{ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT });
    roomSprite.setScale(2.f, 2.f);
}

/// <summary>
/// generates a random room
/// </summary>
/// <param name="t_empty"> true if room can be empty, false other</param>
void RoomGen::generateNew(bool t_empty)
{
    deleteRoom(); // Reset room variables
    int num = rand() % 2;
    if (t_empty && num == 2) return; // 1/3 chance of being empty 

    roomType = RoomType::Hall;
    num = rand() % 6 + num; // high chance of standard room, low chance of rare
    std::cout << 6.f / 13.f << " " << 2.f / 13.f << " " << 3.f / 13.f << ": " << 3.f / 52.f << 3.f / 26.f;
    switch (num) {
        // common room ~46%
    case 0:
        // [[fallthrough]];
    case 1:
        // [[fallthrough]];
    case 2: // 6/13
        roomType = RoomType::Hall; // standard room
        break;
        // uncommon rooms ~31%
    case 3: // 2/13
        roomType = RoomType::Item; // item room
        break;
    case 4: // 2/13
        roomType = RoomType::Upgrade; // weapons upgrade room
        break;
        // rare rooms 3/13 chance ~ 23%
    case 5:
        // [[fallthrough]];
    case 6:
        num = rand() % 4;
        switch (num)
        {
        case 0: // 3/52 ~6%
            roomType = RoomType::Enemy; // challenge room, extra enemies
            roomSize *= 2; // big room
            isWide = true;
            isTall = true;
            break;
        case 1: // 3/52 ~6%
            roomType = RoomType::Safe; // heal room, no enemies
            break;
        case 2: // 3/26 ~11%
            // [[fallthrough]];
        case 3:
            roomType = RoomType::Long; // hallway, standard room but double length
            roomSize.x *= 2; // long room
            isWide = true;
            break;
        }
        break;
    default:
        roomType = RoomType::Hall; // standard room
        break;
    }
    randomiseEnemies(); // Procedurally assign enemies to rooms.
    setRoomTexture(); // Assign suitable texture to room.
}

/// <summary>
/// generate a specified room
/// </summary>
/// <param name="t_required"> a room that needs to spawn (eg detective room, second hallway room) </param>
void RoomGen::generateNew(RoomType t_type) {
    // reset room variables
    deleteRoom();

    roomType = t_type;
    if (roomType == RoomType::Long) { 
        roomSize = { SCREEN_WIDTH * 2, SCREEN_HEIGHT }; 
        isWide = true;
    }
    else if (roomType == RoomType::Boss) {
        roomSize = { SCREEN_WIDTH * 2, SCREEN_HEIGHT * 2};
        isWide = true;
        isTall = true;
        bossFight = true;
    }
    else if (roomType == RoomType::Enemy) {
        isWide = true;
        isTall = true;
        roomSize = { SCREEN_WIDTH * 2, SCREEN_HEIGHT * 2 };
    }
    randomiseEnemies(); // Procedurally assign enemies to rooms.
    setRoomTexture(); // Assign suitable texture to room.
}

/// <summary>
/// Wipe all variables for current room
/// </summary>
void RoomGen::deleteRoom()
{
    roomSize = {SCREEN_WIDTH, SCREEN_HEIGHT};
    numBlinker = 0;
    numCrawler = 0;
    numEyeris = 0;
    isWide = false;
    isTall = false;
    bossFight = false;
    roomCleared = false;
    roomType = RoomType::Null;
}

/// <summary>
/// 
/// </summary>
void RoomGen::update()
{
    if (roomType == RoomType::Safe)
    {
        return;
    }
    if (roomType == RoomType::Enemy)
    {
        return;
    }
}

/// <summary>
/// 
/// </summary>
void RoomGen::enter()
{
    if (!roomCleared) {
        // spawnEnemies();
    }
}

/// <summary>
/// return the room data to draw in Game.cpp
/// </summary>
/// <returns>sf::Color to clear the window with, will be sf::Sprite in final</returns>
RoomType RoomGen::getRoom()
{
    return roomType;
}

/// <summary>
/// Returns sprite for room for drawing
/// Called from Game.cpp in render()
/// </summary>
/// <returns>sf::Sprite</returns>
sf::Sprite& RoomGen::getSprite()
{
    return roomSprite;
}

/// <summary>
/// Gets size of room as Vector 2 float.
/// Called from Game.cpp in moveRoom(), moveDoors(), borderCheck(), updateCamera()
/// </summary>
/// <returns>sf::Vector2f</returns>
sf::Vector2f RoomGen::getSize()
{
    const sf::Vector2f size{ float(roomSize.x), float(roomSize.y) };
    return size;
}

/// <summary>
/// Get indexed object from room.
/// Called from Game.cpp towards the end of checkCollisions
/// </summary>
/// <param name="t_index">Room index of sought item</param>
/// <returns>Returns a null FloatRect if not found, returns relevant FloatRect if found</returns>
sf::FloatRect RoomGen::getRoomObj(int t_index)
{
    if (t_index < 0 || t_index > numObjects) {
        return sf::FloatRect(0.f, 0.f, 0.f, 0.f);
    }
    return roomObjects[t_index];
}

/// <summary>
/// Gets the amount of objects per room. Usually used by detective room and collision.
/// </summary>
/// <returns>Number of objects</returns>
int RoomGen::getNumObj()
{
    return numObjects;
}

/// <summary>
/// Handles loop controller for rendering
/// <para>type 1, blinker</para>
/// <para>type 2, crawler</para>
/// <para>type 3, eyeris</para>
/// </summary>
/// <param name="t_enemyType">Type of enemies in room</param>
/// <returns>Number of enemies</returns>
int RoomGen::getNumEnemy(int t_enemyType)
{
    if (t_enemyType == 0) return numBlinker;
    if (t_enemyType == 1) return numCrawler;
    if (t_enemyType == 2) return numEyeris;
    return 0;
}

/// <summary>
/// Determines if current room is empty type.
/// If this is not an indexed room, don't worry about it.
/// Called multiple times in Game.cpp: setupRoomArray(), 
/// </summary>
/// <returns>Whether room is empty or is detached</returns>
bool RoomGen::isEmpty()
{
    if (roomType == RoomType::Null)
    {
        return true;
    }
    if (sourceRoom == -1) { // This means the room is not attached to another room.
        return false;
    }
    return true;
}

/// <summary>
/// Uses consecutive primes to store 8 bools in one, determines if doors are true.
/// Called in Game.cpp, setupRoomArray
/// </summary>
/// <param name="doorIndex"></param>
void RoomGen::setDoorTrue(int doorIndex)
{
    if (doorIndex == 0) {
        doorsPrimeExpression *= 2; // top wall, left door
    }
    if (doorIndex == 1) {
        doorsPrimeExpression *= 3; // top wall, right door
    }
    if (doorIndex == 2) {
        doorsPrimeExpression *= 5; // bottom wall, left door
    }
    if (doorIndex == 3)
    {
        doorsPrimeExpression *= 7; // bottom wall, right door
    }
    if (doorIndex == 4)
    {
        doorsPrimeExpression *= 11; // left wall, top door
    }
    if (doorIndex == 5)
    {
        doorsPrimeExpression *= 13; // left wall, bottom door
    }
    if (doorIndex == 6)
    {
        doorsPrimeExpression *= 17; // right wall, top door
    }
    if (doorIndex == 7)
    {
        doorsPrimeExpression += 19; // right wall, bottom door
    }
}

/// <summary>
/// Returns door prime information
/// Called in Game.cpp, setupRoomArray(), checkDoors(), renderDoors()
/// </summary>
/// <returns>prime</returns>
int RoomGen::getDoorPositions()
{
    return doorsPrimeExpression;
}

/// <summary>
/// set this room to be attached to another room
/// </summary>
/// <param name="t_sourceRoom">top-leftmost room segment</param>
void RoomGen::setConjoined(int t_sourceRoom)
{
    deleteRoom(); // Wipes current room variables
    sourceRoom = t_sourceRoom;
}

/// <summary>
/// if room is attached to another room, returns index of that room
/// <para>-1. the room is not conjoined</para>
/// </summary>
/// <returns> indexed position of top-leftmost room segment </returns>
int RoomGen::getSourceRoom()
{
    return sourceRoom;
}

/// <summary>
/// Loads textures for room into room array
/// Called in RoomGen::setupTextures()
/// </summary>
void RoomGen::setupTextures()
{
    // textures[0] null room, no texture
    textures[1].loadFromFile("ASSETS\\IMAGES\\rooms\\detective_room.png");
    textures[2].loadFromFile("ASSETS\\IMAGES\\rooms\\boss_room.png");
    textures[3].loadFromFile("ASSETS\\IMAGES\\rooms\\item_room.png");
    textures[4].loadFromFile("ASSETS\\IMAGES\\rooms\\light_room.png");
    textures[5].loadFromFile("ASSETS\\IMAGES\\rooms\\rooms.png");
    textures[6].loadFromFile("ASSETS\\IMAGES\\rooms\\long_room.png");
    textures[7].loadFromFile("ASSETS\\IMAGES\\rooms\\dark_room.png");
    textures[8].loadFromFile("ASSETS\\IMAGES\\rooms\\upgrade_room.png");
}

/// <summary>
/// Assigns loaded texture to room dependant on room type
/// Called in RoomGen - generateNew (both versions)
/// </summary>
void RoomGen::setRoomTexture()
{
    switch (roomType)
    {
    case RoomType::Null:
        roomTexture = textures[0];
        break;
    case RoomType::Detective:
        roomTexture = textures[1];
        break;
    case RoomType::Boss:
        roomTexture = textures[2];
        break;
    case RoomType::Item:
        roomTexture = textures[3];
        break;
    case RoomType::Safe:
        roomTexture = textures[4];
        break;
    case RoomType::Hall:
        roomTexture = textures[5];
        break;
    case RoomType::Long:
        roomTexture = textures[6];
        break;
    case RoomType::Enemy:
        roomTexture = textures[7];
        break;
    case RoomType::Upgrade:
        roomTexture = textures[8];
        break;
    default:
        roomTexture = textures[0];
        break;
    }
    roomSprite.setTexture(roomTexture);
}

/// <summary>
/// Depending on room type and random roll, assign different enemies to specific rooms.
/// </summary>
void RoomGen::randomiseEnemies()
{
    int num = 0;
    if (roomType == RoomType::Hall || roomType == RoomType::Long)
    {
        num = rand() % 5;
        switch (num)
        {
        case 0:
            numBlinker = 2;
            numCrawler = 3;
            break;
        case 1:
            numBlinker = 1;
            numCrawler = 2;
            break;
        case 2:
            numBlinker = 2;
            numEyeris = 1;
            numCrawler = 1;
            break;
        case 3:
            numCrawler = 3;
            numEyeris = 1;
            break;
        case 4:
            numBlinker = 2;
            numEyeris = 2;
            break;
        default:
            numBlinker = 4;
            break;
        }
        return;
    }
    if (roomType == RoomType::Upgrade)
    {
        num = rand() % 3;
        if (num == 0)
        {
            numBlinker = 3;
            numCrawler = 1;
        }
        else if (num == 1)
        {
            numBlinker = 1;
            numEyeris = 1;
        }
        // 1/3 chance of no enemies spawning
        return;
    }
    if (roomType == RoomType::Enemy)
    {
        num = rand() % 3;
        switch (num)
        {
        case 0:
            numBlinker = 4;
            numCrawler = 3;
            numEyeris = 1;
            break;
        case 1:
            numBlinker = 2;
            numCrawler = 5;
            break;
        case 2:
            numBlinker = 7;
            numEyeris = 3;
            break;
        default:
            numBlinker = 7;
            numCrawler = 5;
            numEyeris = 3;
            break;
        }
    }
}

/// <summary>
/// 
/// </summary>
void RoomGen::spawnEnemies()
{
    for (int i = 0; i < numBlinker; i++) {

    }
}

/// <summary>
/// 
/// </summary>
void RoomGen::updateEnemies()
{

}
