

#include "Player.h"   // include Player header file
#include <iostream>

// Player function definitions here
Player::Player()
{
	speed = 5;
	m_location = sf::Vector2f{ 200,200 };
	setupSprite();
}



void Player::setupSprite()
{
	if (!m_playerTexture.loadFromFile("ASSETS\\IMAGES\\player.png"))
	{
		std::cout << "player error\n";
	}
	m_sprite.setTexture(m_playerTexture);
	m_sprite.setPosition(m_location);
	m_sprite.setScale(2, 2);
	m_sprite.setTextureRect(sf::IntRect{0, 0, 64, 64});
}

//void Player::spriteDirection(int t_direction)
//{
//	switch (t_direction)
//	{
//	case SOUTH:
//		m_sprite.setTextureRect(sf::IntRect{0, 0, 64, 64});
//		break;
//	case WEST:
//		m_sprite.setTextureRect(sf::IntRect{0, 64, 64, 64});
//		break;
//	case EAST:
//		m_sprite.setTextureRect(sf::IntRect{0, 128, 64, 64});
//		break;
//	case NORTH:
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

//void Player::move(int t_direction)
//{
//	switch (t_direction)
//	{
//	case WEST:
//		m_location.x -= speed;
//		break;
//	case EAST:
//		m_location.x += speed;
//		break;
//	case NORTH:
//		m_location.y -= speed;
//		break;
//	case SOUTH:
//		m_location.y += speed;
//		break;
//	default:
//		break;
//	}
//	m_sprite.setPosition(m_location);
//
//	spriteDirection(t_direction);
//	checkBorder();
//}

//void Player::checkBorder()
//{
//	if (m_location.x > SCREEN_WIDTH - 100)
//	{
//		m_location.x = SCREEN_WIDTH - 100;
//	}
//	if (m_location.x < -30)
//	{
//		m_location.x = -30;
//	}
//	if (m_location.y > SCREEN_HEIGHT - 130)
//	{
//		m_location.y = SCREEN_HEIGHT - 130;
//	}
//	if (m_location.y < 0 - 20)
//	{
//		m_location.y = 0 - 20;
//	}
//}

sf::Sprite Player::getSprite()
{
	return m_sprite;
}

