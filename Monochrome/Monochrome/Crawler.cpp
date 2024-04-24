#include "Crawler.h"

Crawler::Crawler()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Crawler.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setOrigin(0.f, m_sprite.getGlobalBounds().height);
	m_sprite.scale(2.f, 2.f);
	respawn();
}

void Crawler::update()
{
	move();
	animate();
}

void Crawler::move()
{
}

void Crawler::animate()
{
}
