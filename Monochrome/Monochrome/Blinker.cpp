/// <summary>
/// Blinker class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Blinker.h"

/// <summary>
/// Inherits from Enemy. Teleports around room, aggros on damage from player.
/// Load & set texture, origin, scale. Set default position and health.
/// </summary>
Blinker::Blinker()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Blinker.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setOrigin(0.f, m_sprite.getGlobalBounds().height);
	m_sprite.scale(2.f, 2.f);
	m_sprite.setPosition(m_location);
	health = 2;
	max_health = 2;
	respawn();
}

void Blinker::update()
{
	animate();
	move();
}

void Blinker::moveAggro()
{

}

void Blinker::shoot()
{

}

void Blinker::animate()
{
	animateSprite();
	animateTransform();
}

void Blinker::animateSprite()
{
}

void Blinker::animateTransform()
{
	m_idling++;
	if (m_idling > 30)
	{
		m_idleUp = !m_idleUp;
		m_idling = 0;
	}
	if (m_idleUp)
	{
		m_sprite.setScale(2.f, 2.f);
	}
	else
	{
		m_sprite.setScale(2.f, 1.5f);
	}
}

void Blinker::move()
{
	if (m_passive) {
		movePassive();
	}
}

void Blinker::movePassive()
{
	if (m_idleUp) {
		if (m_idling == 0) {
			jump = { 1.f, -5.f };
		}
		else if (jump.y < 0.f) {
			jump.y += 1.f;
		}
		moveBy(jump);
	}
}

void Blinker::moveBy(sf::Vector2f t_moveV)
{
	m_location += t_moveV;
	m_sprite.setPosition(m_location);
}
