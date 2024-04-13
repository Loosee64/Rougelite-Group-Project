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

<<<<<<< HEAD
void Bullet::update(sf::Window& t_window, sf::Vector2f t_playerPos, sf::Time &t_deltaTime)
{
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && m_frames >= frameLimit)
=======
void Bullet::update(sf::Window& t_window, sf::Vector2f t_playerPos, int t_playerHealth)
{
	
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && m_frames >= 60 && t_playerHealth > 1)
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
	{
		mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(t_window));
			prepareFire(mousePos, t_playerPos);
		m_frames = 0;
	}
	if (activeCheck())
	{
		fire(mousePos, t_playerPos, t_deltaTime);
	}
	if (!m_active)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		{
			currentWeapon = Weapon::Revolver;
			newWeapon(currentWeapon);
			m_frames = 60;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			currentWeapon = Weapon::Shotgun;
			newWeapon(currentWeapon);
			m_frames = 180;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		{
			currentWeapon = Weapon::Pipe;
			newWeapon(currentWeapon);
			m_frames = 30;
		}
	}
	if (t_playerHealth == 1)
	{
		std::cout << "Low health";
	}

	m_frames++;
	//std::cout << m_frames << "\n";
<<<<<<< HEAD

=======
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
}

void Bullet::setupSprite()
{
	m_sprite.setPosition(m_location);
	m_sprite.setFillColor(sf::Color::Blue);
	m_sprite.setRadius(10);
}

sf::CircleShape Bullet::getSprite()
{
	return m_sprite;
}

void Bullet::setPosition(sf::Vector2f t_newPos)
{
	m_location = t_newPos;
}

void Bullet::prepareFire(sf::Vector2f t_target, sf::Vector2f t_playerPos)
{
	m_sprite.setPosition(t_playerPos);
	m_location = t_playerPos;

	if (currentWeapon != Weapon::Pipe)
	{
		m_velocity = t_target - m_location;
		length = std::sqrtf((m_velocity.x * m_velocity.x) + (m_velocity.y * m_velocity.y));
		m_velocity /= length;
		m_velocity *= speed;
	}
	if (currentWeapon == Weapon::Pipe) //Assisted by Rob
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
	}

	m_active = true;
}


void Bullet::fire(sf::Vector2f t_target, sf::Vector2f t_playerPos, sf::Time &t_deltaTime)
{
	if (currentWeapon != Weapon::Pipe)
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
		m_sprite.setRotation(lerpy);
		m_sprite.setPosition(t_playerPos);
		if (lerpy > m_curveEnd)
		{
			reset();
		}
	}

	boundaryCheck();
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

bool Bullet::activeCheck()
{
	return m_active;
}

<<<<<<< HEAD
void Bullet::newWeapon(Weapon t_newWeapon)
{
	switch (t_newWeapon)
	{
	case Weapon::Revolver:
		m_sprite.setScale(1, 1);
		m_damagePoints = 2;
		frameLimit = 60;
		m_sprite.setOrigin(1, 1);
		break;
	case Weapon::Shotgun:
		m_sprite.setScale(2, 2);
		m_damagePoints = 6;
		frameLimit = 180;
		m_sprite.setOrigin(1, 1);
		break;
	case Weapon::Pipe:
		m_sprite.setScale(1, 1);
		m_damagePoints = 1;
		frameLimit = 30;
		m_sprite.setOrigin(100, 1);
		break;
	default:
		break;
	}
=======
int Bullet::getFrames()
{
	return m_frames;
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
}



