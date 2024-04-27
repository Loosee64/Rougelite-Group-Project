/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>

#include "Bullet.h"
#include <iostream>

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
/// <param name="t_window">Reference to the game m_window</param>
/// <param name="t_playerPos">Current position of detective</param>
/// <param name="t_playerHealth">Current detective health</param>
/// <param name="t_offset">How offset the current View centre is from the default</param>
void Bullet::update(sf::Window& t_window, sf::Vector2f t_playerPos, int t_playerHealth, sf::Vector2f t_offset)
{
	mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(t_window)) + t_offset;
	//std::cout << mousePos.x << std::endl;
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && m_frames >= 60)
	{
	
		prepareFire(mousePos, t_playerPos, t_playerHealth);
		m_frames = 0;
	}
	if (activeCheck())
	{
		fire(mousePos, t_playerPos);
	}
	if (t_playerHealth == 1)
	{
		std::cout << "Low health";
	}

	if (!m_active)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		{
			currentWeapon = weapons[0];
			newWeapon(currentWeapon);
			m_frames = 60;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			currentWeapon = weapons[1];
			newWeapon(currentWeapon);
			m_frames = 180;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		{
			currentWeapon = weapons[2];
			newWeapon(currentWeapon);
			m_frames = 30;
		}
		m_sprite.setPosition(10000, 10000);
	}
	m_frames++;
	//std::cout << m_frames << "\n";
}

// <summary>
/// Sets up assets
/// Called in Bullet constructor
/// </summary>
void Bullet::setupSprite()
{
	m_sprite.setPosition(m_location);
	m_sprite.setFillColor(sf::Color::Red);
	m_sprite.setRadius(10);

	m_boom.setFillColor(sf::Color::Yellow);
	m_boom.setRadius(20);

	m_flames.setFillColor(sf::Color::Yellow);
	m_flames.setRadius(5);
	m_flames.setOrigin(100, 1);
}


// <summary>
/// Calculates the velocity and trajectory of bullets fired.
/// Called in Game::update()
/// </summary>
/// <param name="t_target">Location of where the mouse clicked</param>
/// <param name="t_playerPos">Location of the detective</param>
/// <param name="t_playerHealth">Current health of detective</param>
void Bullet::prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos, int t_playerHealth)
{
	if (t_playerHealth > m_healthLimit)
	{
		m_sprite.setPosition(t_playerPos);
		m_location = t_playerPos;

		if (currentWeapon != Weapon::Pipe && currentWeapon != Weapon::Pipe2)
		{
			m_velocity = t_target - m_location;
			length = std::sqrtf((m_velocity.x * m_velocity.x) + (m_velocity.y * m_velocity.y));
			m_velocity /= length;
			m_velocity *= speed;
		}
		else //Assisted by Rob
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
		m_active = true;
	}
	
}

// <summary>
/// Calculates the movement of the fired bullet.
/// Called in Game::update()
/// </summary>
/// <param name="t_target">Location of where the mouse clicked</param>
/// <param name="t_playerPos">Location of the detective</param>
void Bullet::fire(sf::Vector2f t_target, sf::Vector2f t_playerPos)
{
	if (currentWeapon != Weapon::Pipe && currentWeapon != Weapon::Pipe2)
	{
		m_location = m_sprite.getPosition();
		m_location += m_velocity;
		m_sprite.setPosition(m_location);
	}
	else //Assisted by Rob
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
		m_sprite.setPosition(t_playerPos);

		if (currentWeapon == Weapon::Pipe2)
		{
			m_flames.setRotation(lerpy2);
			m_flames.setPosition(t_playerPos);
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

	boundaryCheck();
}



// <summary>
/// Resets the bullet if it exits the screen.
/// Called in Bullet::fire()
/// </summary>
void Bullet::boundaryCheck()
{
	if (m_location.x > SCREEN_WIDTH + 267 || m_location.x < 0)
	{
		reset();
	}
	if (m_location.y > SCREEN_HEIGHT + 232 || m_location.y < 0)
	{
		reset();
	}
}

// <summary>
/// Resets the bullet to a default position.
/// Called in Bullet::fire() and Bullet::fire()
/// </summary>
void Bullet::reset()
{
	m_booming = false;
	m_active = false;
	m_sprite.setPosition(10000, 10000); // (10000, 10000);
	m_flames.setPosition(10000, 10000);
}

// <summary>
/// Alters bullet behaviour with a switch statement if the weapon is switched.
/// Called in Bullet::Update()
/// </summary>
/// <param name="t_newWeapon">What weapon is being switched to</param>
void Bullet::newWeapon(Weapon t_newWeapon)
{
	switch (t_newWeapon)
	{
	case Weapon::Revolver:
	case Weapon::Revolver2:
		m_sprite.setScale(1, 1);
		m_damagePoints = 2;
		frameLimit = 60;
		m_sprite.setOrigin(1, 1);
		m_healthLimit = 1;
		break;
	case Weapon::Shotgun:
	case Weapon::Shotgun2:
		m_sprite.setScale(2, 2);
		m_damagePoints = 6;
		frameLimit = 180;
		m_sprite.setOrigin(1, 1);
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
	default:
		break;
	}
}

// <summary>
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



