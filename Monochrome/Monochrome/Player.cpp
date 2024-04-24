/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @date April 2024
/// </summary>

#include "Player.h"   // include Player header file
#include "Game.h"
#include <iostream>

// Player function definitions here
Player::Player()
{
	speed = 5;
	m_location = sf::Vector2f{ 200,200 };
	setupSprite();
	std::cout << m_sprite.getOrigin().x;
	std::cout << "\n" << m_sprite.getOrigin().y;
	Game::setGameState(GameState::Gameplay);
}

/// <summary>
/// Update function for the Player
/// </summary>
void Player::update()
{
	float normalise = 0.f;
	sf::Vector2f moveAmount{ 0.f, 0.f };
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		moveAmount += move(Direction::North);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		moveAmount += move(Direction::South);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		moveAmount += move(Direction::West);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		moveAmount += move(Direction::East);
	}
	if (moveAmount == sf::Vector2f{ 0.f, 0.f }) 
	{
		m_frames++;
	}
	else
	{
		normalise = float(speed) / sqrtf((moveAmount.x * moveAmount.x) + (moveAmount.y * moveAmount.y));
		moveAmount = normalise * moveAmount;
		m_location += moveAmount;
		m_sprite.setPosition(m_location);
		checkBorder();
	}
}


/// <summary>
/// Sets up assets for the Player
/// </summary>
void Player::setupSprite()
{
	if (!m_playerTexture.loadFromFile("ASSETS\\IMAGES\\Detective.png"))
	{
		std::cout << "player error\n";
	}
	m_sprite.setTexture(m_playerTexture);
	m_sprite.setPosition(m_location);
	m_sprite.setScale(2, 2);
	m_sprite.setTextureRect(sf::IntRect{0, 0, 32, 48});
	m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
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

/// <summary>
/// Returns current location of Player
/// </summary>
/// <returns>Location of Player</returns>
sf::Vector2f Player::getPosition()
{
	return m_location;
}

/// <summary>
/// Deals damage to Player
/// </summary>
void Player::damage()
{
	health--;
	//m_location = { 750.f, 400.f };
	if (health <= 0)
	{
		m_alive = false;
	}
}

/// <summary>
/// Checks current status of Player life
/// </summary>
/// <returns>If Player is alive</returns>
bool Player::checkAlive()
{
	return m_alive;
}

/// <summary>
/// Resets Player
/// </summary>
void Player::reset()
{
	//m_location = sf::Vector2f{ 718.f,368.f };
	health = 10;
	m_sprite.setPosition(m_location);
}

/// <summary>
/// Sets the Player to alive
/// </summary>
void Player::setAlive()
{
	m_alive = true;
}

/// <summary>
/// Regenerates Player health
/// </summary>
void Player::regenHealth()
{
	if (health < 6)
	{
		health += 1;
	}
}

/// <summary>
/// Alerts (via cout) if player dead, otherwise increases current health on 180 frame loop
/// </summary>
void Player::playerHealth()
{
	if (!m_alive)
	{
		std::cout << "dead";
	}
	if (m_frames >= 180 && health < 6 && health > 0)
	{
		m_frames = 0;
		regenHealth();
	}
	m_frames++;
}

/// <summary>
/// Damages the Player when they fire
/// </summary>
/// <param name="t_weapon"></param>
void Player::shootingDamage(Weapon t_weapon)
{
	if (t_weapon != Weapon::Pipe)
	{
		if (t_weapon == Weapon::Revolver && health > 1){ health--; }
		else if (t_weapon == Weapon::Shotgun && health > 2){ health -= 2; }
		
		if (health <= 0) { m_alive = false; }
	}
}

/// <summary>
/// Gets the current health value
/// </summary>
/// <returns>Player health</returns>
int Player::getHealth()
{
	return health;
}

/// <summary>
/// Gets the hitbox of the player
/// </summary>
/// <returns>Global Bounds of Player</returns>
sf::FloatRect Player::getHitBox()
{
	sf::FloatRect bounds = m_sprite.getGlobalBounds();
	return bounds;
}

/// <summary>
/// Increases Health
/// </summary>
void Player::upgradeHealth()
{
	if (max_health <= 12)
	{
		max_health++;
		std::cout << "Health2\n";
	}
}

void Player::setPlayerHealth(int valueAddedToHealth)
{
	health += valueAddedToHealth;
	if (health > max_health)
	{
		health = max_health;
	}
	if (health < 0)
	{
		health = 0;
	}
}

void Player::death()
{
	m_sprite.setColor(sf::Color::Red);
	m_sprite.rotate(90.f);
}

/// <summary>
/// Moves the Player
/// </summary>
/// <param name="t_direction">Direction the Player is heading</param>
/// <returns>Movement for the Player</returns>
sf::Vector2f Player::move(Direction t_direction)
{
	sf::Vector2f movement = { 0.f, 0.f };
	switch (t_direction)
	{
	case Direction::West:
		movement.x--;
		break;
	case Direction::East:
		movement.x++;
		break;
	case Direction::North:
		movement.y--;
		break;
	case Direction::South:
		movement.y++;
		break;
	default:
		break;
	}
	return movement;
	//spriteDirection(t_direction);
}

/// <summary>
/// Keeps Player within game border
/// </summary>
void Player::checkBorder()
{
	if (m_location.x > SCREEN_WIDTH - m_sprite.getGlobalBounds().width / 2.f)
	{
		m_location.x = SCREEN_WIDTH - m_sprite.getGlobalBounds().width / 2.f;
	}
	if (m_location.x < m_sprite.getGlobalBounds().width / 2.f)
	{
		m_location.x = m_sprite.getGlobalBounds().width / 2.f;
	}
	if (m_location.y > SCREEN_HEIGHT - m_sprite.getGlobalBounds().height / 2.f)
	{
		m_location.y = SCREEN_HEIGHT - m_sprite.getGlobalBounds().height / 2.f;
	}
	if (m_location.y < m_sprite.getGlobalBounds().height / 2.f)
	{
		m_location.y = m_sprite.getGlobalBounds().height / 2.f;
	}
	m_sprite.setPosition(m_location);
}

/// <summary>
/// Gets the sprite for the Player
/// </summary>
/// <returns>Player sprite</returns>
sf::Sprite Player::getSprite()
{
	return m_sprite;
}

