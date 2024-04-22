/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
#include "UpgradeStation.h"

UpgradeStation::UpgradeStation()
{
	setupBody();
	m_type = (rand() % 3) + 1;
}

void UpgradeStation::setupBody()
{
	m_body.setFillColor(sf::Color::Color(255, 192, 203, 255));
	m_body.setSize({ 100, 100 });
	m_body.setOrigin(50, 50);
	m_body.setPosition({ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 });
}

void UpgradeStation::upgradeWeapon(Weapon t_weapon)
{
	if (m_active)
	{
		
	}
}

int UpgradeStation::getType()
{
	if (m_active)
	{
		m_active = false;
		return m_type;
	}
	else
	{
		return 0;
	}
}




