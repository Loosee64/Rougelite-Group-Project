#ifdef UPSTATE_HPP
/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Globals.h"

class UpgradeStation
{
	sf::RectangleShape m_body; //Body of upgrade station
	int m_type;//what type of upgrade station is this
	bool m_active{ false }; //Bool for if Upgrade Station is active

public:
	UpgradeStation();
	void setupBody();
	sf::RectangleShape getBody() { return m_body; }
	sf::Vector2f getPosition() { return m_body.getPosition(); }
	int getType();
	void reset();
	void setInactive() { m_active = false; }
	void spawn();
	void despawn();
};

#endif