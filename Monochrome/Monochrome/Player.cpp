/// <summary> 
/// @author Stephen Arthur (C00295678)
/// @author Cialan Patterson (C00297034)
/// @author Kacie Franklin (C00299407)
/// @date April 2024
/// </summary>

#include "Player.h"   // include Player header file
#include "Game.h"
#include <iostream>

/// <summary>
/// loads player textures for animations
/// </summary>
void Player::setUpTextures()
{
	if (!m_playerDeathBack.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveDeathBack.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerDeathBack.setRepeated(true);

	if (!m_playerDeathFront.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveDeathFront.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerDeathFront.setRepeated(true);

	if (!m_playerDeathSide.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveDeathSide.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerDeathSide.setRepeated(true);


	if (!m_playerIdleBack.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveIdleBack.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerIdleBack.setRepeated(true);

	if (!m_playerIdleFront.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveIdleFront.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerIdleFront.setRepeated(true);

	if (!m_playerIdleSide.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveIdleSide.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerIdleSide.setRepeated(true);


	if (!m_playerWalkBack.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveBackWalk.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerWalkBack.setRepeated(true);

	if (!m_playerWalkFront.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveFrontWalk.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerWalkFront.setRepeated(true);

	if (!m_playerWalkSide.loadFromFile("ASSETS\\IMAGES\\Animations Player\\DetectiveSideWalk.png"))
	{
		std::cout << "problem loading death back";
	}
	m_playerWalkSide.setRepeated(true);
}

/// <summary>
/// animates player,
/// Walk, death, idle
/// </summary>
void Player::animationSprite(Direction t_direction)
{
	int frameIdle = 0;
	int frameDeath = 0;
	int frameWalk = 0;

	playerIdleFramesCounter += playerIdleFramesIncrement;
	frameIdle = static_cast<int>(playerIdleFramesCounter);

	playerDeathFramesCounter += playerDeathFramesIncrement;
	frameDeath = static_cast<int>(playerDeathFramesCounter);

	playerWalkFramesCounter += playerWalkFramesIncrement;
	frameWalk = static_cast<int>(playerWalkFramesCounter);

	if (t_direction == Direction::South)
	{
		m_textureRectSize = { 32,48 };

		if (playerWalkFrames != frameWalk)
		{
			frameWalk = playerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerWalkFront);
		}
	}
	else if (t_direction == Direction::North)
	{
		m_textureRectSize = { 32,48 };

		if (playerWalkFrames != frameWalk)
		{
			frameWalk = playerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerWalkBack);
		}
	}
	else if (t_direction == Direction::East)
	{
		m_textureRectSize = { 32,48 };

		if (playerWalkFrames != frameWalk)
		{
			frameWalk = playerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerWalkSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (t_direction == Direction::West)
	{
		m_textureRectSize = { 32,48 };

		if ( playerWalkFrames != frameWalk)
		{
			frameWalk = playerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerWalkSide);
		}
	}

	if (health == 0 && t_direction == Direction::North)
	{
		m_textureRectSize = { 32,48 };

		if (playerDeathFrames != frameDeath)
		{
			frameDeath = playerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerDeathFront);
		}
	}
	else if (health == 0 && t_direction == Direction::South)
	{
		m_textureRectSize = { 32,48 };

		if (playerDeathFrames != frameDeath)
		{
			frameDeath = playerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerDeathBack);
		}
	}
	else if (health == 0 && t_direction == Direction::East)
	{
		m_textureRectSize = { 32,48 };

		if (playerDeathFrames != frameDeath)
		{
			frameDeath = playerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerDeathSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (health == 0 && t_direction == Direction::West)
	{
		m_textureRectSize = { 32,48 };

		if (playerDeathFrames != frameDeath)
		{
			frameDeath = playerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerDeathSide);
		}
	}

	if (m_idle && t_direction == Direction::North)
	{
		m_textureRectSize = { 32,48 };

		if (playerIdleFrames != frameIdle)
		{
			frameIdle = playerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerIdleFront);
		}
	}
	else if (m_idle && t_direction == Direction::South)
	{
		m_textureRectSize = { 32,48 };

		if (playerIdleFrames != frameIdle)
		{
			frameIdle = playerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerIdleBack);
		}
	}
	else if (m_idle && t_direction == Direction::East)
	{
		m_textureRectSize = { 32,48 };

		if (playerIdleFrames != frameIdle)
		{
			frameIdle = playerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerIdleSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (m_idle && t_direction == Direction::West)
	{
		m_textureRectSize = { 32,48 };

		if (playerIdleFrames != frameIdle)
		{
			frameIdle = playerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_playerIdleSide);
		}
	}
}

/// <summary>
/// Player Constructor
/// </summary>
Player::Player()
{
	speed = 5;
	m_location = sf::Vector2f{ 200,200 };
	setUpTextures();
	animationSprite(m_direction);
	setupSprite();
	std::cout << m_sprite.getOrigin().x;
	std::cout << "\n" << m_sprite.getOrigin().y;
	// Game::setGameState(GameState::Gameplay);
}

/// <summary>
/// Update function for the Player.
/// Called in Game::update()
/// </summary>
void Player::update()
{
	if (m_frames >= 180 && health < 6 && health > 0)
	{
		m_frames = 0;
		regenHealth();
		
	}
	//std::cout << health << "\n";
}


/// <summary>
/// Sets up assets for the Player.
/// Called in Player constructor
/// </summary>
void Player::setupSprite()
{
	if (!m_playerTexture.loadFromFile("ASSETS\\IMAGES\\Detective.png"))
	{
		//std::cout << "player error\n";
	}
	m_sprite.setTexture(m_playerTexture);
	m_sprite.setPosition(m_location);
	m_sprite.setOrigin(24, 16);
	m_sprite.setScale(2, 2);
	m_sprite.setTextureRect(sf::IntRect{0, 0, 32, 48});
	m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

/// <summary>
/// Returns current location of Player.
/// Called Game::update(), Game::render(), Game::checkCollisions() and Game::playerMovement()
/// </summary>
/// <returns>Location of Player</returns>
sf::Vector2f Player::getPosition()
{
	return m_location;
}

/// <summary>
/// Deals damage to Player.
/// Called in Game::checkCollisions()
/// </summary>
void Player::damage()
{
	health--;
	//m_location = { 750.f, 400.f };
	if (health == 0)
	{
		m_alive = false;
		death();
	}
}

/// <summary>
/// Checks current status of Player life.
/// </summary>
/// <returns>If Player is alive</returns>
bool Player::checkAlive()
{
	return m_alive;
}

/// <summary>
/// Resets Player.
/// </summary>
void Player::reset()
{
	//m_location = sf::Vector2f{ 718.f,368.f };
	health = 6;
	max_health = 6;
	m_alive = true;
	m_sprite.setPosition(m_location);
}



/// <summary>
/// Regenerates Player health.
/// </summary>
void Player::regenHealth()
{
	if (health < max_health && health > 0)
	{
		health += 1;
	}
}


/// <summary>
/// Damages the Player when they fire.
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
/// Gets the current health value.
/// Called in Game::update()
/// </summary>
/// <returns>Player health</returns>
int Player::getHealth()
{
	return health;
}

/// <summary>
/// Gets the hitbox of the player.
/// Called in Game::playerMovement(), Game::checkCollisions() and Game::moveRooms()
/// </summary>
/// <returns>Global Bounds of Player</returns>
sf::FloatRect Player::getHitBox()
{
	sf::FloatRect bounds = m_sprite.getGlobalBounds();
	return bounds;
}

/// <summary>
/// Increases Health.
/// </summary>
void Player::upgradeHealth()
{
	if (max_health <= 12)
	{
		max_health++;
		std::cout << "Health2\n";
	}
}

/// <summary>
/// Increases the Player's health, while keeping the health within a set range of health.
/// Called in 
/// </summary>
/// <param name="valueAddedToHealth"></param>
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

/// <summary>
/// Sets the Player to a dead visual state.
/// Called in Player::damage()
/// </summary>
void Player::death()
{
	m_sprite.setColor(sf::Color::Red);
	m_sprite.rotate(90.f);
}

/// <summary>
/// Moves the Player based on the direction they are moving.
/// Called in Game::playerMovement()
/// </summary>
/// <param name="t_direction">Direction the Player is heading</param>
/// <returns>Movement for the Player</returns>
sf::Vector2f Player::move(Direction t_direction)
{
	sf::Vector2f movement = { 0.f, 0.f };
	float moveSpeed = float(speed);
	switch (t_direction)
	{
	case Direction::West:
		movement.x = -moveSpeed;
		m_direction = Direction::West;
		break;
	case Direction::East:
		movement.x = moveSpeed;
		m_direction = Direction::East;
		break;
	case Direction::North:
		movement.y = -moveSpeed;
		m_direction = Direction::North;
		break;
	case Direction::South:
		movement.y = moveSpeed;
		m_direction = Direction::South;
		break;
	default:
		break;
	}
	return movement;
	//spriteDirection(t_direction);
}

/// <summary>
/// Applies the amount the Player is moving to their location, if not moving then incriment a frames counter.
/// Called in Game::playerMovement()
/// </summary>
/// <param name="t_move"></param>
void Player::moveBy(sf::Vector2f t_move)
{
	if (t_move == sf::Vector2f{ 0.f, 0.f })
	{
		m_frames++;
	}
	else
	{
		m_location += t_move;
		m_sprite.setPosition(m_location);
	}
}


/// <summary>
/// Gets the sprite for the Player.
/// Called in Game::render()
/// </summary>
/// <returns>Player sprite</returns>
sf::Sprite Player::getSprite()
{
	return m_sprite;
}