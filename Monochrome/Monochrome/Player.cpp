/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @date April 2024
/// </summary>

#include "Player.h"   // include Player header file
#include <iostream>

// Player function definitions here
Player::Player()
{
	speed = 5;
	m_location = sf::Vector2f{ 200,200 };
	setupSprite();
}

void Player::update()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		move(Direction::North);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		move(Direction::South);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		move(Direction::West);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		move(Direction::East);
	}
<<<<<<< HEAD
	
=======
	if (!m_alive)
	{
		std::cout << "ding";
	}
	if (m_frames >= 180 && health < 6 && health > 0)
	{
		m_frames = 0;
		regenHealth();
		std::cout << health << "\n";
	}
	m_frames++;
>>>>>>> 0395a086cf5d027f70bdd7a8078b76591397cb6d
}



void Player::setupSprite()
{
	if (!m_playerTexture.loadFromFile("ASSETS\\IMAGES\\Detective.png"))
	{
		std::cout << "player error\n";
	}
	m_sprite.setTexture(m_playerTexture);
	m_sprite.setPosition(m_location);
	m_sprite.setOrigin(24, 16);
	m_sprite.setScale(2, 2);
	m_sprite.setTextureRect(sf::IntRect{0, 0, 32, 48});
}

//void Player::spriteDirection(Direction t_direction)
//{
//	switch (t_direction)
//	{
//	case Direction::South:
//		m_sprite.setTextureRect(sf::IntRect{0, 0, 64, 64});
//		break;
//	case Direction::West:
//		m_sprite.setTextureRect(sf::IntRect{0, 64, 64, 64});
//		break;
//	case Direction::East:
//		m_sprite.setTextureRect(sf::IntRect{0, 128, 64, 64});
//		break;
//	case Direction::North:
//		m_sprite.setTextureRect(sf::IntRect{0, 192, 64, 64});
//		break;
//	default:
//		break;
//	}
//}

sf::Vector2f Player::getPosition()
{
	return m_location;
}

void Player::damage()
{
	health--;
	m_location = { 750, 400 };
	if (health <= 0)
	{
		m_alive = false;
	}
}

bool Player::checkAlive()
{
	return m_alive;
}

void Player::reset()
{
	m_location = sf::Vector2f{ 718,368 };
	health = 10;
	m_sprite.setPosition(m_location);
}

void Player::setAlive()
{
	m_alive = true;
}

void Player::regenHealth()
{
	if (health < 6)
	{
		health += 1;
	}
}

void Player::shootingDamage()
{
	health--;
	if (health <= 0)
	{
		m_alive = false;
	}
}

int Player::getHealth()
{
	return health;
}

void Player::move(Direction t_direction)
{
	switch (t_direction)
	{
	case Direction::West:
		m_location.x -= speed;
		break;
	case Direction::East:
		m_location.x += speed;
		break;
	case Direction::North:
		m_location.y -= speed;
		break;
	case Direction::South:
		m_location.y += speed;
		break;
	default:
		break;
	}
	m_sprite.setPosition(m_location);

	//spriteDirection(t_direction);
	checkBorder();
}

void Player::checkBorder()
{
	if (m_location.x > SCREEN_WIDTH - 100)
	{
		m_location.x = SCREEN_WIDTH - 100;
	}
	if (m_location.x < -30)
	{
		m_location.x = -30;
	}
	if (m_location.y > SCREEN_HEIGHT - 130)
	{
		m_location.y = SCREEN_HEIGHT - 130;
	}
	if (m_location.y < 0 - 20)
	{
		m_location.y = 0 - 20;
	}
}

sf::Sprite Player::getSprite()
{
	return m_sprite;
}

