#ifdef UPSTATE_HPP
/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
#include "UpgradeStation.h"

/// <summary>
/// Constructor
/// </summary>
UpgradeStation::UpgradeStation()
{
	setupBody();
	m_type = (rand() % 4);
}

/// <summary>
/// Sets up Upgrade Station assets
/// </summary>
void UpgradeStation::setupBody()
{
	m_body.setFillColor(sf::Color::Color(255, 192, 203, 255));
	m_body.setSize({ 384, 222 });
	m_body.setPosition(10000, 10000);
}

/// <summary>
/// Gets the station's "type" i.e what upgrade it provided
/// </summary>
/// <returns>Station Type</returns>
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

/// <summary>
/// Resets Station
/// </summary>
void UpgradeStation::reset()
{
	m_type = (rand() % 3);
	m_active = true;
}

/// <summary>
/// Spawns station
/// </summary>
void UpgradeStation::spawn()
{
	m_body.setPosition({ 190, 288 });
	m_active = true;
}

/// <summary>
/// Despawns Station
/// </summary>
void UpgradeStation::despawn()
{
	m_body.setPosition(10000, 10000);
	m_active = false;
}

#endif