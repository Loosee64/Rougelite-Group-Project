/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// @date April 2024
/// </summary>

#include "Bullet.h"
#include <iostream>

/// <summary>
/// loads textures for weapons and upgrades
/// </summary>
void Bullet::setUpWeaponTextures()
{
	if (!m_revolverTexture.loadFromFile("ASSETS\\IMAGES\\Weapons\\Revolver.png"))
	{
		std::cout << "problem loading revolver";
	}

	if (!m_revolverUpgradeTexture.loadFromFile("ASSETS\\IMAGES\\Upgrades\\RevolverUpgrade.png"))
	{
		std::cout << "problem loading revolver update";
	}

	if (!m_shotgunTexture.loadFromFile("ASSETS\\IMAGES\\Weapons\\Shotgun.png"))
	{
		std::cout << "problem loading shotgun";
	}

	if (!m_shotgunUpgradeTexture.loadFromFile("ASSETS\\IMAGES\\Upgrades\\ShotgunUpgrade.png"))
	{
		std::cout << "problem loading shotgun upgrade";
	}

	if (!m_pipeTexture.loadFromFile("ASSETS\\IMAGES\\Weapons\\Pipe.png"))
	{
		std::cout << "problem loading pipe";
	}

	if (!m_pipeUpgradeTexture.loadFromFile("ASSETS\\IMAGES\\Upgrades\\PipeUpgrade.png"))
	{
		std::cout << "problem loading pipe upgrade";
	}
}

/// <summary>
/// Bullet Constructor
/// </summary>
Bullet::Bullet()
{
	// m_location = sf::Vector2f(200, 300); // sf::Vector2f{10000, 10000 };
	setupSprite();
}

/// <summary>
/// Update function for the Bullet class.
/// Called in Game::update()
/// </summary>
void Bullet::update()
{
	m_frames++;
	//std::cout << m_frames << "\n";
}

/// <summary>
/// Sets up assets
/// Called in Bullet constructor
/// </summary>
void Bullet::setupSprite()
{
	if (!m_bulletTexture.loadFromFile("ASSETS\\IMAGES\\Bullets\\Bullet.png"))
	{
		std::cout << "problem loading bullet.png";
	}
	m_bulletSprite.setTexture(m_bulletTexture);
	m_sprite.setPosition(m_location);
	m_sprite.setFillColor(sf::Color::Red);
	m_sprite.setRadius(10);

	m_boom.setFillColor(sf::Color::Yellow);
	m_boom.setRadius(20);

	m_flames.setFillColor(sf::Color::Yellow);
	m_flames.setRadius(5);
	m_flames.setOrigin(100, 1);

	m_texture.loadFromFile("ASSETS\\IMAGES\\Bullets\\BlinkerOrb.png");
	m_orb.setTexture(m_texture);
	m_orb.setOrigin(m_orb.getLocalBounds().width / 2.f, m_orb.getLocalBounds().height / 2.f);
	m_sprite.setPosition(m_location);


}


/// <summary>
/// Calculates the velocity and trajectory of bullets fired.
/// Called in Game::update()
/// </summary>
/// <param name="t_target">Location of where the mouse clicked</param>
/// <param name="t_entityPos">Location of the firing entity</param>
void Bullet::prepareFire(sf::Vector2f t_target, sf::Vector2f t_entityPos)
{
	m_location = t_entityPos;
	m_sprite.setPosition(m_location);
	m_orb.setPosition(m_location);
	m_bulletSprite.setPosition(m_location);

	if (currentWeapon == Weapon::Pipe || currentWeapon == Weapon::Pipe2)
	{
		m_degreesTarget = t_target - m_location;
		m_degreesTarget -= m_degrees0;
		angle = atan2(m_degreesTarget.x, m_degreesTarget.y);
		angle *= (180 / 3.14159f);
		angle -= 270;
		angle *= -1;
		m_curveStart = angle - 50;
		m_curveEnd = angle + 50;
		lerpy = 0;
		lerpy2 = 0;
	}
	else //Assisted by Rob
	{
		m_velocity = t_target - m_location;
		length = sqrtf((m_velocity.x * m_velocity.x) + (m_velocity.y * m_velocity.y));
		m_velocity /= length;
		m_velocity *= speed;
	}
	m_active = true;
}

void Bullet::setFramesZero() {
	m_frames = 0;
}

/// <summary>
/// Calculates the movement of the fired bullet.
/// Called in Game::update()
/// </summary>
/// <param name="t_target">Location of where the mouse clicked</param>
/// <param name="t_startPos">Location of the entity to which the bullet belongs</param>
void Bullet::fire(sf::Vector2f t_target, sf::Vector2f t_startPos)
{
	if (currentWeapon == Weapon::Pipe || currentWeapon == Weapon::Pipe2)
	{
		if (lerpy <= m_curveEnd)
		{
			lerpy = m_curveStart + ((m_frames / 60.0f) * 5) * (m_curveEnd - m_curveStart);
		}
		if (lerpy2 <= m_curveEnd + 40 && currentWeapon == Weapon::Pipe2)
		{
			lerpy2 = (m_curveStart - 40) + ((m_frames / 60.0f) * 1) * (180);
		}

		m_sprite.setRotation(lerpy);
		m_sprite.setPosition(t_startPos);

		if (currentWeapon == Weapon::Pipe2)
		{
			m_flames.setRotation(lerpy2);
			m_flames.setPosition(t_startPos);
		}

		if (currentWeapon != Weapon::Pipe2)
		{
			if (lerpy >= m_curveEnd)
			{
				reset();
			}
		}
		if (currentWeapon == Weapon::Pipe2)
		{
			if (lerpy2 >= m_curveEnd + 40) // && lerpy2 > m_curveStart + 180
			{
				reset();
			}
		}
	}
	else //Assisted by Rob
	{
		m_location = m_sprite.getPosition();
		m_location += m_velocity;
		m_sprite.setPosition(m_location);
		m_orb.setPosition(m_location);
		m_bulletSprite.setPosition(m_location);
	}

	// boundaryCheck();
}

/// <summary>
/// returns true if bullet can fire
/// </summary>
/// <returns>true if frame counter is greater than or equals 60</returns>
bool Bullet::readyToFire()
{
	if (m_frames >= 60) {
		return true;
	}
	return false;
}

void Bullet::swapWeapon(int t_index)
{
	currentWeapon = weapons[t_index];
	newWeapon(currentWeapon);
	
}

/// <summary>
/// Resets the bullet if it exits the screen.
/// Called in Bullet::fire()
/// OLD
/// </summary>
//void Bullet::boundaryCheck()
//{
//	if (m_location.x > SCREEN_WIDTH + 267 || m_location.x < 0)
//	{
//		reset();
//	}
//	if (m_location.y > SCREEN_HEIGHT + 232 || m_location.y < 0)
//	{
//		reset();
//	}
//}

/// <summary>
/// Resets the bullet to a default position.
/// Called in Bullet::fire() and Bullet::fire()
/// </summary>
void Bullet::reset()
{
	m_booming = false;
	m_active = false;
	m_sprite.setPosition(10000, 10000); // (10000, 10000);
	m_orb.setPosition(10000.f, 10000.f);
	m_bulletSprite.setPosition(10000.f, 10000);
	m_flames.setPosition(10000, 10000);
}

/// <summary>
/// Alters bullet behaviour with a switch statement if the weapon is switched.
/// Called in Bullet::Update()
/// </summary>
/// <param name="t_newWeapon">What weapon is being switched to</param>
void Bullet::newWeapon(Weapon t_newWeapon)
{
	m_sprite.setOrigin(m_sprite.getRadius(), m_sprite.getRadius());
	switch (t_newWeapon)
	{
	case Weapon::Revolver:
	case Weapon::Revolver2:
		m_sprite.setScale(1, 1);
		m_bulletSprite.setScale(1, 1);
		m_damagePoints = 2;
		frameLimit = 60;
		m_healthLimit = 1;
		break;
	case Weapon::Shotgun:
	case Weapon::Shotgun2:
		m_sprite.setScale(2, 2);
		m_damagePoints = 6;
		frameLimit = 180;
		m_healthLimit = 2;
		break;
	case Weapon::Pipe:
	case Weapon::Pipe2:
		m_sprite.setScale(1, 1);
		m_damagePoints = 1;
		frameLimit = 30;
		m_sprite.setOrigin(100, 1);
		m_healthLimit = 0;
		break;
	case Weapon::Orb:
		m_damagePoints = 1;
		frameLimit = 20;
		m_healthLimit = -1;
		break;
	case Weapon::Beam:
		m_damagePoints = 2;
		frameLimit = 300;
		m_healthLimit = -1;
		break;
	default:
		break;
	}
	m_frames = frameLimit;
}

/// <summary>
/// Alters contents of weapons array to add or upgrade weapons. 
/// Called in 
/// </summary>
/// <param name="t_cell">Which cell of the array is being altered</param>
void Bullet::setWeaponsArray(int t_cell)
{
	if (t_cell > -1)
	{
		if (weapons[t_cell] == Weapon::Revolver)
		{
			weapons[t_cell] = Weapon::Revolver2;
			std::cout << "Revolver2\n";
		}
		if (weapons[t_cell] == Weapon::Shotgun)
		{
			weapons[t_cell] = Weapon::Shotgun2;
			std::cout << "Shotgun2\n";
		}
		if (weapons[t_cell] == Weapon::Pipe)
		{
			weapons[t_cell] = Weapon::Pipe2;
			std::cout << "Pipe2\n";
		}

		if (weapons[t_cell] == Weapon::None)
		{
			if (t_cell == 1)
			{
				weapons[t_cell] = Weapon::Shotgun;
				std::cout << "Shotgun\n";
			}
			if (t_cell == 2)
			{
				weapons[t_cell] = Weapon::Pipe;
				std::cout << "Pipe\n";
			}
		}
	}
}

/// <summary>
/// Applies a modified CircleShape to the boom sprite. 
/// Called in Game::boomEffect()
/// </summary>
/// <param name="t_body">CircleShape that is modified over time</param>
void Bullet::setBoom(sf::CircleShape &t_body)
{
	m_boom = t_body;
}

/// <summary>
/// Manages if the boom effect should be rendered. 
/// Called in Game::checkCollisions()
/// </summary>
/// <param name="t_render">Bool to activate the effect</param>
void Bullet::renderBoom(bool t_render)
{
	if (currentWeapon == Weapon::Shotgun2) {
		m_booming = t_render;
		return;
	}
	m_booming = false;
}



