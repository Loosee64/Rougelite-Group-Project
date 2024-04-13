#include "Blinker.h"


Blinker::Blinker()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Blinker.png");
	m_sprite.setTexture(m_texture);
	m_sprite.scale(2.f, 2.f);
	m_location = {600.f, 600.f};
}

void Blinker::animate()
{

}
