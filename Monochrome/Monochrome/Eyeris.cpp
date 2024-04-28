/// <summary>
/// Eyeris class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Eyeris.h"

/// <summary>
/// Inherits from enemy. Very slow turret enemy constructor.
/// Load texture and call respawn from parent function.
/// </summary>
Eyeris::Eyeris()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Eye.png");
	respawn();
}

/// <summary>
/// Standard Eyeris behavior.
/// </summary>
void Eyeris::update()
{
	move();
	animate();
	beam();
}

/// <summary>
/// Characteristic slow Eyeris movement.
/// </summary>
void Eyeris::move()
{
}

/// <summary>
/// Play relevant Eyeris animations
/// </summary>
void Eyeris::animate()
{
	animateSprite();
	animateTransform();
}

void Eyeris::animateSprite()
{
}

void Eyeris::animateTransform()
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
