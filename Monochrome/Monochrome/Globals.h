/// <summary> 
/// @author Cialan Patterson (C00297034)
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407)
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>
#pragma once

/// <summary>
/// four cardinal directions
/// </summary>
enum class Direction
{
	North,
	South,
	East,
	West,
};

/// <summary>
/// type of room, used by RoomGen on generation
/// </summary>
enum class RoomType {
	Null,
	Detective,
	Boss,
	Item,
	Safe,
	Hall,
	Long,
	Enemy,
	Upgrade,
};

const int unsigned SCREEN_WIDTH = 768; // 800; <- old settings (RoB)
const int unsigned SCREEN_HEIGHT = 576; // 600; <- old settings (RoB)

const int unsigned WALL_BUFFER = 50; // width of each wall
const int unsigned ENEMY_SPAWN_X = SCREEN_WIDTH - (WALL_BUFFER * 4); // range enemies can spawn in (width)
const int unsigned ENEMY_SPAWN_Y = SCREEN_HEIGHT - (WALL_BUFFER * 4); // range enemies can spawn in (height)


const int MAX_COL = 10; // number of columns in room array (roomPos.x)
const int MAX_ROW = 5; // number of rows in room array (roomPos.y)

/// <summary>
/// list of weapons available to players
/// </summary>
enum class Weapon
{
	None,
	Revolver,
	Shotgun,
	Pipe,
	Revolver2,
	Shotgun2,
	Pipe2,
	Orb,
	Beam
};


