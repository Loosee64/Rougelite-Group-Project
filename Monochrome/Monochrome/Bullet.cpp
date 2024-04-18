/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>

#include "Bullet.h"
#include <iostream>

Bullet::Bullet()
{
	m_location = sf::Vector2f(200, 300); // sf::Vector2f{10000, 10000 };
	m_speed = 5;
	setupSprite();
}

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
			currentWeapon = Weapon::Revolver2;
			newWeapon(currentWeapon);
			m_frames = 60;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			currentWeapon = Weapon::Shotgun2;
			newWeapon(currentWeapon);
			m_frames = 180;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		{
			currentWeapon = Weapon::Pipe2;
			newWeapon(currentWeapon);
			m_frames = 30;
		}
		m_sprite.setPosition(10000, 10000);
	}
	m_frames++;
	//std::cout << m_frames << "\n";
}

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



void Bullet::prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos, int t_playerHealth)
{
	if (t_playerHealth > m_healthLimit)
	{
		m_sprite.setPosition(t_playerPos);
		m_location = t_playerPos;

		if (currentWeapon < Weapon::Pipe)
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
			angle *= (180 / 3.14159);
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


void Bullet::fire(sf::Vector2f t_target, sf::Vector2f t_playerPos)
{
	if (currentWeapon < Weapon::Pipe)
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
			if (lerpy > m_curveEnd)
			{
				reset();
			}
		}
		if (currentWeapon == Weapon::Pipe2)
		{
			if (lerpy2 > m_curveEnd && lerpy2 > m_curveStart + 180)
			{
				reset();
			}
		}
	}

	boundaryCheck();
}

int Bullet::shotgun2Boom(sf::Vector2f t_target)
{

	int radius = m_boom.getRadius();

	m_boom.setPosition(t_target);
	if (radius < 100 && !m_maxBoomReached)
	{
		m_boom.setRadius(radius+= 5);
	}
	if (radius >= 100)
	{
		m_maxBoomReached = true;
	}
	if (radius > 0 && m_maxBoomReached)
	{
		m_boom.setRadius(radius-=2);
	}
	if (radius < 1)
	{
		m_maxBoomReached = false;
		return 0;
	}
	else
	{
		return 1;
	}
}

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

void Bullet::reset()
{
	m_active = false;
	m_sprite.setPosition(10000, 10000); // (10000, 10000);
}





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

void Bullet::upgradeWeapon(Weapon t_weapon)
{
	switch (t_weapon)
	{
	case Weapon::Revolver:
		currentWeapon = Weapon::Revolver2;
		break;
	case Weapon::Shotgun:
		currentWeapon = Weapon::Shotgun2;
		break;
	case Weapon::Pipe:
		currentWeapon = Weapon::Pipe2;
		break;
	default:
		break;
	}
	
}

void Bullet::setInactive()
{
	/*if (currentWeapon <= Weapon::Revolver2 && m_revolver2Bump) {
		m_revolver2Bump = false; 
	}

	else if (currentWeapon > Weapon::Revolver2){ 
		m_active = false; 
	}*/

	m_active = false;
}



