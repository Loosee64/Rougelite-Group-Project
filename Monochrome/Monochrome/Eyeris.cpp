/// <summary>
/// Eyeris class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// </summary>
#include "Eyeris.h"

/// <summary>
/// Inherits from enemy. Very slow turret enemy constructor.
/// Load texture and call respawn from parent function.
/// </summary>
Eyeris::Eyeris()
{
	setUpTexture();
	// m_texture.loadFromFile("ASSETS/IMAGES/Eye.png");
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
	if (coolDown > 210)
	{
		m_firing = false;
		m_textureRectSize = {96,32};
	}
	if (coolDown > 300)
	{
		m_firing = true;
		m_textureRectSize = {144,32};
	}
	if (coolDown > 360)
	{
		m_firing = false;
		m_textureRectSize = {48,32};
		
	}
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

void Eyeris::setUpTexture()
{
	if (!m_eyerisShoot.loadFromFile("ASSETS\\IMAGES\\Animations Eyeris\\Eyeris.png"))
	{
		std::cout << "problem loading eyeris textre";
	}
	m_eyerisShoot.setRepeated(true);
}
