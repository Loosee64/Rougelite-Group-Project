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

public:
	UpgradeStation();
	void setupBody();
	sf::RectangleShape getBody() { return m_body; }
	sf::Vector2f getPosition() { return m_body.getPosition(); }
	sf::Vector2f collidePlayer(sf::Sprite t_playerBody);
};

