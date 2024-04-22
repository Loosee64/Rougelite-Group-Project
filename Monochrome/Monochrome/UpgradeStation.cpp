/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
#include "UpgradeStation.h"

UpgradeStation::UpgradeStation()
{
	setupBody();
	//m_type = (rand() % 4);
	m_type = 3;
}

void UpgradeStation::setupBody()
{
	m_body.setFillColor(sf::Color::Color(255, 192, 203, 255));
	m_body.setSize({ 100, 100 });
	m_body.setOrigin(50, 50);
	m_body.setPosition({ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 });
}


int UpgradeStation::getType()
{
	if (m_active)
	{
		return m_type;
	}
	else
	{
		return -1;
	}
}

void UpgradeStation::reset()
{
	//m_type = (rand() % 3);
	m_type = 3;
	m_active = true;
}






