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

void Bullet::update(sf::Window& t_window, sf::Vector2f t_playerPos, sf::Time t_deltaTime)
{
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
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
	m_frames++;
	//std::cout << m_frames << "\n";

	/*m_degreesTarget = (static_cast<sf::Vector2f>(sf::Mouse::getPosition(t_window)))-m_location;
	m_degreesTarget -= m_degrees0;
	angle = atan2(m_degreesTarget.x, m_degreesTarget.y);
	angle *= (180 / 3.14159);
	angle -= 180;
	angle *= -1;
	std::cout << angle << "\n";*/
}

void Bullet::setupSprite()
{


	if (!m_texture.loadFromFile("ASSETS\\IMAGES\\bullet.png"))
	{
		std::cout << "bullet error\n";
	}
	m_sprite.setTexture(m_texture);
	m_sprite.setPosition(m_location);
}

sf::Sprite Bullet::getSprite()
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
	if (currentWeapon == Weapon::Pipe)
	{
		m_degreesTarget = t_target - m_location;
		m_degreesTarget -= m_degrees0;
		angle = atan2(m_degreesTarget.x, m_degreesTarget.y);
		angle *= (180 / 3.14159);
		angle -= 180;
		angle *= -1;
		m_curveStart = angle - 30;
		m_curveEnd = angle + 30;
	}

	m_active = true;
}


void Bullet::fire(sf::Vector2f t_target, sf::Vector2f t_playerPos, sf::Time t_deltaTime)
{
	if (currentWeapon != Weapon::Pipe)
	{
		m_location = m_sprite.getPosition();
		m_location += m_velocity;
		m_sprite.setPosition(m_location);
	}
	else
	{
		//std::cout << "Rotating! \n\n";
		std::cout << "Click angle: " << angle << "\n";
		m_sprite.setRotation(m_curveStart + t_deltaTime.asSeconds() * (m_curveEnd - m_curveStart));
	}

	boundaryCheck();
}

void Bullet::boundaryCheck()
{
	if (m_location.x > SCREEN_WIDTH + 267 || m_location.x < 0)
	{
		m_velocity.x = 0;
		m_active = false;
	}
	if (m_location.y > SCREEN_HEIGHT + 232 || m_location.y < 0)
	{
		m_active = false;
	}
}

void Bullet::reset(sf::Vector2f t_playerPos)
{
	m_active = false;
	m_sprite.setPosition(200, 300); // (10000, 10000);
}

bool Bullet::activeCheck()
{
	return m_active;
}

void Bullet::newWeapon(Weapon t_newWeapon)
{
	switch (t_newWeapon)
	{
	case Weapon::Revolver:
		m_sprite.setScale(1, 1);
		m_damagePoints = 2;
		frameLimit = 60;
		break;
	case Weapon::Shotgun:
		m_sprite.setScale(2, 2);
		m_damagePoints = 6;
		frameLimit = 180;
		break;
	case Weapon::Pipe:
		m_sprite.setScale(1, 1);
		m_damagePoints = 1;
		frameLimit = 30;
		break;
	default:
		break;
	}
}



