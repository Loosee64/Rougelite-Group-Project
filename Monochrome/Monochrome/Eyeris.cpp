#include "Eyeris.h"

Eyeris::Eyeris()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Eye.png");
	respawn();
}

void Eyeris::update()
{
	move();
	animate();
	beam();
}

void Eyeris::move()
{
}

void Eyeris::animate()
{
}

void Eyeris::beam()
{
}

/// <summary>
/// moves beam if firing
/// </summary>
void Eyeris::fire()
{
}

/// <summary>
/// rotate sprite to face given coords 
/// <para>generally faces player</para>
/// </summary>
/// <param name="t_coords">coordinates to face to</param>
void Eyeris::turnTo(sf::Vector2f t_coords)
{
	sf::Vector2f dir = t_coords - m_location; // difference of current position and given position
	float angleR = atanf(dir.y/dir.x); // in radians (rad)
	float angleD = angleR * 180 / 3.14f; // conversion from rad to deg
	angleD += 90.f;
}
