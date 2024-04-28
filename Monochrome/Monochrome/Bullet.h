/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// @date April 2024
/// </summary>
#pragma once

#include "SFML/Graphics.hpp"
#include "Globals.h"

class Bullet
{
	sf::CircleShape m_sprite; //Sprite for bullet
	sf::CircleShape m_boom; //circle for Shotgun2 explosive
	sf::CircleShape m_flames;//circle for Pipe2 flames
	sf::Sprite m_orb; // temp sprite used for blinker orb while waiting for bullet sprites implement
	sf::Texture m_texture; //Texture for bullet sprite
	sf::Vector2f m_location; //current location of the bullet
	sf::Vector2f m_velocity; //velocity of the bullet
	float length; //Length of the line the bullet travels
	float speed = 20.f; //Speed the bullet travels at
	int m_damagePoints = 2; //How much damage an bullet deals
	float angle; //angle the Pipe bullet travels

	sf::Vector2f m_degrees0{0, 1}; //Location of angle 0
	sf::Vector2f m_degreesTarget; //Angle of the target for Pipe trajectory
	float m_curveStart; //start of the curved trajectory of Pipe
	float m_curveEnd; //end of the curved trajectory of Pipe
	int m_frames{ 60 }; //counter of frames that have passed
	int m_healthLimit{ 1 }; //Minimum health detective can have for weapon to fire
	int frameLimit{ 60 };//frame count for the weapon cooldown
	float lerpy; //lerp to move bullet in Pipe mode in curved direction
	float lerpy2; //Lerp to move flame following bullet in Pipe2 mode in curved direction

	bool m_revolver2Bump{ true };//bool for if the revolver2 has bumped through an enemy yet
	bool m_booming{ false }; //bool for if the weapon has a boom and has been fired
	bool m_active{ false }; //bool for if the bullet has been fired

	Weapon currentWeapon = weapons[0];  //Current weapon equiped
	Weapon weapons[3] = {Weapon::Shotgun2}; //Array of weapons unlocked

	//Kacie's variables
	void setUpWeaponTextures();
	sf::Sprite getBulletSprite() { return m_bulletSprite; };
	sf::Sprite m_bulletSprite;
	sf::Texture m_bulletTexture;//texture for player bullet
	sf::Texture m_revolverTexture;//texture for revolver
	sf::Texture m_shotgunTexture;//texture for shotgun
	sf::Texture m_pipeTexture;//texture for pipe
	sf::Texture m_revolverUpgradeTexture;//texture for revolver upgrade
	sf::Texture m_shotgunUpgradeTexture;//texture for shotgun upgrade
	sf::Texture m_pipeUpgradeTexture;//texture for pipe upgrade 

public:
	Bullet();
	void update();
	void setupSprite();
	
	sf::FloatRect getOrbBox() { return m_orb.getGlobalBounds(); } // temp
	sf::Sprite getOrb() { return m_orb; } // temp

	sf::CircleShape getSprite() { return m_sprite; }
	sf::CircleShape getBoom() { if (m_booming) return m_boom; else return sf::CircleShape(0, 0U); }
	sf::CircleShape getFlames() { return m_flames; }
	sf::FloatRect getHitBox() { return m_sprite.getGlobalBounds(); }
	sf::FloatRect getBoomBox() { return m_boom.getGlobalBounds(); }
	void setPosition(sf::Vector2f t_newPos) { m_location = t_newPos; m_sprite.setPosition(m_location); m_orb.setPosition(m_location); }
	sf::Vector2f getPosition() { return m_location; }
	int getMinHealth() { return m_healthLimit; }
	void prepareFire(sf::Vector2f t_target, sf::Vector2f t_entityPos);
	void setFramesZero();
	void fire(sf::Vector2f t_target, sf::Vector2f t_startPos);
	bool readyToFire();
	void swapWeapon(int t_index);
	
	// void boundaryCheck(); // OLD
	void reset();
	bool activeCheck() { return m_active; }
	int getFrames() { return m_frames; }
	void newWeapon(Weapon t_newWeapon);
	Weapon getWeapon() {return currentWeapon;}
	void setInactive() { m_active = false; }
	void setWeaponsArray(int t_cell);
	void setBoom(sf::CircleShape& t_body);
	void renderBoom(bool t_render = true);
};

