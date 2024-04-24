/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>
/// 
#pragma once
#include "Globals.h"
#include "SFML/Graphics.hpp"
#include "Globals.h"



class Bullet
{
	float m_speed;
	float m_length;
	sf::CircleShape m_sprite;
	sf::CircleShape m_boom; //circle for Shotgun2 explosive
	sf::CircleShape m_flames;//circle for Pipe2 flames
	sf::Texture m_texture;
	sf::Vector2f m_location;
	sf::Vector2f m_velocity;
	float length;
	float speed = 20;
	int m_damagePoints = 2;
	float angle;

	sf::Vector2f mousePos;
	sf::Vector2f m_degrees0{0, 1};
	sf::Vector2f m_degreesTarget;
	float m_curveStart;
	float m_curveEnd;
	int m_frames{ 60 };
	int m_healthLimit{ 1 };
	int frameLimit{ 60 };//frame count for the weapon cooldown
	float lerpy;
	float lerpy2;

	bool m_revolver2Bump{ true };//bool for if the revolver2 has bumped through an enemy yet
	bool m_maxBoomReached{ false }; //bool for if the boom has reached maximum radius yet
	bool m_active{ false }; //bool for if the bullet has been fired

	Weapon currentWeapon = weapons[0];
	Weapon weapons[3] = {Weapon::Revolver};

public:
	Bullet();
	void update(sf::Window& t_window, sf::Vector2f t_playerPos, int t_playerHealth, sf::Vector2f t_offset);
	void setupSprite();
	sf::CircleShape getSprite() { return m_sprite; }
	sf::CircleShape getBoom() { return m_boom; }
	sf::CircleShape getFlames() { return m_flames; }
	sf::FloatRect getHitBox() { return m_sprite.getGlobalBounds(); }
	sf::FloatRect getBoomBox() { return m_boom.getGlobalBounds(); }
	void setPosition(sf::Vector2f t_newPos){ m_location = t_newPos; }
	sf::Vector2f getPosition() { return m_sprite.getPosition(); }
	void prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos, int t_playerHealth);
	void fire(sf::Vector2f t_target, sf::Vector2f t_playerPos);
	int shotgun2Boom(sf::Vector2f t_target);
	void boundaryCheck();
	void reset();
	bool activeCheck() { return m_active; }
	int getFrames() { return m_frames; }
	void newWeapon(Weapon t_newWeapon);
	Weapon getWeapon() {return currentWeapon;}
	void upgradeWeapon(Weapon t_weapon);
	void setInactive() { m_active = false; }
	void setWeaponsArray(int t_cell);
};

