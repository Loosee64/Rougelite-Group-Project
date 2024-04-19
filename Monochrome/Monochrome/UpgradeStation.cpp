#include "UpgradeStation.h"

UpgradeStation::UpgradeStation()
{
	setupBody();
}

void UpgradeStation::setupBody()
{
	m_body.setFillColor(sf::Color::Color(255, 192, 203, 255));
	m_body.setSize({ 100, 100 });
	m_body.setOrigin(50, 50);
	m_body.setPosition({ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 });
}

