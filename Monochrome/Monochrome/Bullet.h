/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
/// 
#pragma once
#include "SFML/Graphics.hpp"
#include "Globals.h"

class Bullet
{
	float m_speed;
	float m_length;
	sf::Sprite m_sprite;
	sf::Texture m_texture;
	sf::Vector2f m_location;
	sf::Vector2f m_velocity;
	float length;
	float speed = 20;

	sf::Vector2f mousePos;
	int m_frames{ 60 };

	bool m_canInteract{ false };//bool for if the bullet can interact with an enemy or Player
	bool m_active{ false }; //bool for if the bullet has been fired

public:
	Bullet();
	void update(sf::Window& t_window, sf::Vector2f t_playerPos, int t_playerHealth);
	void setupSprite();
	sf::Sprite getSprite();
	void setPosition(sf::Vector2f t_newPos);
	void prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos);
	void fire(sf::Vector2f t_target, sf::Vector2f t_playerPos);
	void boundaryCheck();
	void reset(sf::Vector2f t_playerPos);
	bool activeCheck();
	int getFrames();
};

