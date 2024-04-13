/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
/// 
#pragma once
#include "Globals.h"
#include "SFML/Graphics.hpp"



class Bullet
{
	float m_speed;
	float m_length;
	sf::CircleShape m_sprite;
	sf::Texture m_texture;
	sf::Vector2f m_location;
	sf::Vector2f m_velocity;
	float length;
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	float speed = 20;
	int m_damagePoints = 2;
	float angle;

	sf::Vector2f mousePos;
	sf::Vector2f m_degrees0{0, 1};
	sf::Vector2f m_degreesTarget;
	float m_curveStart;
	float m_curveEnd;
	int m_frames{ 60 };
	int frameLimit{ 60 };//frame count for the weapon cooldown
	float lerpy;

	bool m_canInteract{ false };//bool for if the bullet can interact with an enemy or Player
	bool m_active{ false }; //bool for if the bullet has been fired

	Weapon currentWeapon = Weapon::Revolver;

public:
	Bullet();
<<<<<<< HEAD
	void update(sf::Window& t_window, sf::Vector2f t_playerPos, sf::Time &t_deltaTime);
=======
	void update(sf::Window& t_window, sf::Vector2f t_playerPos, int t_playerHealth);
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
	void setupSprite();
	sf::CircleShape getSprite();
	void setPosition(sf::Vector2f t_newPos);
	void prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos);
	void fire(sf::Vector2f t_target, sf::Vector2f t_playerPos, sf::Time &t_deltaTime);
	void boundaryCheck();
	void reset();
	bool activeCheck();
<<<<<<< HEAD
	void newWeapon(Weapon t_newWeapon);
=======
	int getFrames();
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
};

