#include "Crawler.h"

Crawler::Crawler()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Crawler.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setOrigin(0.f, m_sprite.getGlobalBounds().height);
	m_sprite.scale(2.f, 2.f);
	m_location = { 200.f, 200.f };
	m_sprite.setPosition(m_location);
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
