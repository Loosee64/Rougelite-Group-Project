/// <summary>
/// Crawler class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Crawler.h"

/// <summary>
/// Inherits from Enemy, crawls on ground towards player, melees when in range.
/// Load & set texture, origin and scale, call respawn.
/// </summary>
Crawler::Crawler()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Crawler.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setOrigin(0.f, m_sprite.getGlobalBounds().height);
	m_sprite.scale(2.f, 2.f);
	respawn();
}

/// <summary>
/// Standard Crawler behavior
/// </summary>
void Crawler::update()
{
	move();
	animate();
}

/// <summary>
/// Crawler moves towards player
/// </summary>
void Crawler::move()
{
}

/// <summary>
/// Play relevant Crawler animations
/// </summary>
void Crawler::animate()
{
	animateSprite();
	animateTransform();
}

void Crawler::animateSprite()
{
}

void Crawler::animateTransform()
{
}
