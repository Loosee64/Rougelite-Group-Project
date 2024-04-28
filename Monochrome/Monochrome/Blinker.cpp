/// <summary>
/// Blinker class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Blinker.h"

/// <summary>
/// Inherits from Enemy. Teleports around room, aggros on damage from player.
/// Load & set texture, origin, scale. Set default position and health.
/// </summary>
Blinker::Blinker()
{
	setUpTexture();
	m_sprite.setOrigin(0.f, m_sprite.getLocalBounds().height);
	m_sprite.scale(2.f, 2.f);
	health = 2;
	max_health = 2;
	m_teleport = false;
	o_bullet.newWeapon(Weapon::Orb);
}

void Blinker::update()
{
	animate();
	move();
}

void Blinker::moveAggro()
{
	shoot();
}

void Blinker::shoot()
{
	o_bullet.update();
	if (o_bullet.getFrames() > 20) {
		o_bullet.prepareFire(playerPos, m_location);
		o_bullet.setFramesZero();
	}
	o_bullet.fire(playerPos, m_location);
}

void Blinker::animate()
{
	animateSprite();
	animateTransform();
}

/// <summary>
/// Animations for the Blinker,
/// Idle, Attack mode, Death, Teleport
/// </summary>
void Blinker::animateSprite()
{
	int frameIdle = 0;
	int frameAttack = 0;
	int frameDeath = 0;
	int frameTeleport = 0;
	
	blinkerIdleFramesCounter += blinkerIdleFramesIncrement;
	frameIdle = static_cast<int>(blinkerIdleFramesCounter);

	blinkerAttackFramesCounter += blinkerAttackFramesIncrement;
	frameAttack = static_cast<int>(blinkerAttackFramesCounter);

	blinkerDeathFramesCounter += blinkerDeathFramesIncrement;
	frameDeath = static_cast<int>(blinkerDeathFramesCounter);

	blinkerTeleportFramesCounter += blinkerTeleportFramesIncrement;
	frameTeleport = static_cast<int>(blinkerTeleportFramesCounter);

	if (m_passive && m_direction == Direction::South)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerIdleFrames != frameIdle)
		{
			frameIdle = blinkerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerIdleFront);
		}
		
	}
	else if (m_passive && m_direction == Direction::North)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerIdleFrames != frameIdle)
		{
			blinkerIdleFrames = frameIdle;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerIdleBack);
		}
	}
	else if (m_passive && m_direction == Direction::East)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerIdleFrames != frameIdle )
		{
			frameIdle = blinkerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerIdleSide);
			m_sprite.scale(-1.f, 1.f);
		}
	}
	else if (m_passive && m_direction == Direction::West)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerIdleFrames != frameIdle)
		{
			frameIdle = blinkerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerIdleSide);
		}
	}


	if (!m_passive && m_direction == Direction::South)
	{
		m_textureRectSize = { 32,38 };

		if (blinkerAttackFrames != frameAttack)
		{
			frameAttack = blinkerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerAttackModeBack);
		}
	}
	else if (!m_passive && m_direction == Direction::North)
	{
		m_textureRectSize = { 32,38 };

		if (blinkerAttackFrames != frameAttack)
		{
			frameAttack = blinkerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerAttackModeFront);
		}
	}
	else if (!m_passive && m_direction == Direction::East)
	{
		m_textureRectSize = { 32,38 };

		if (frameAttack != blinkerAttackFrames)
		{
			frameAttack = blinkerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerAttackModeSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (!m_passive && m_direction == Direction::West)
	{
		m_textureRectSize = { 32,38 };

		if (blinkerAttackFrames != frameAttack)
		{
			frameAttack = blinkerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerAttackModeSide);
		}
	}


	if (health == 0 && m_direction == Direction::North)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerDeathFrames != frameDeath)
		{
			frameDeath = blinkerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerDeathFront);
		}
	}
	else if (health == 0 && m_direction == Direction::South)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerDeathFrames != frameDeath)
		{
			frameDeath = blinkerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerDeathBack);
		}
	}
	else if (health == 0 && m_direction == Direction::East)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerDeathFrames != frameDeath)
		{
			frameDeath = blinkerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerDeathSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (health == 0 && m_direction == Direction::West)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerDeathFrames != frameDeath)
		{
			frameDeath = blinkerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerDeathSide);
		}
	}

	if (m_teleport && m_direction == Direction::North)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerTeleportFrames != frameTeleport)
		{
			frameTeleport = blinkerTeleportFrames;
			m_sprite.setTextureRect(sf::IntRect(frameTeleport * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerTeleportFront);
		}
	}

	if (m_teleport && m_direction == Direction::South)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerTeleportFrames != frameTeleport)
		{
			frameTeleport = blinkerTeleportFrames;
			m_sprite.setTextureRect(sf::IntRect(frameTeleport * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerTeleportBack);
		}
	}

	if (m_teleport && m_direction == Direction::East)
	{
		m_textureRectSize = { 32,32 };

		if (blinkerTeleportFrames != frameTeleport)
		{
			frameTeleport = blinkerTeleportFrames;
			m_sprite.setTextureRect(sf::IntRect(frameTeleport * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerTeleportSide);
			m_sprite.scale(-1, 1);
		}
	}

	if (m_teleport && m_direction == Direction::West)
	{
		m_textureRectSize = { 32,32 };

		if ( blinkerTeleportFrames != frameTeleport)
		{
			frameTeleport = blinkerTeleportFrames;
			m_sprite.setTextureRect(sf::IntRect(frameTeleport * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_blinkerTeleportSide);
		}
	}
}

void Blinker::animateTransform()
{
	m_idling++;
	if (m_idling > 30)
	{
		m_idleUp = !m_idleUp;
		m_idling = 0;
	}
	if (m_idleUp)
	{
		m_sprite.setScale(2.f, 2.f);
	}
	else
	{
		m_sprite.setScale(2.f, 1.5f);
	}
}

void Blinker::move()
{
	if (m_passive) {
		movePassive();
	}
	else {
		moveAggro();
	}
}

/// <summary>
/// sets up and loads Blinker textures
/// </summary>
void Blinker::setUpTexture()
{
	if (!m_blinkerAttackModeBack.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerAttackModeBack.png"))
	{
		std::cout << "Problem loading attack mode back";
	}
	m_blinkerAttackModeBack.setRepeated(true);

	if (!m_blinkerAttackModeFront.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerAttackModeFront.png"))
	{
		std::cout << "Problem loading attack mode front";
	}
	m_blinkerAttackModeFront.setRepeated(true);

	if (!m_blinkerAttackModeSide.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerAttackModeSide.png"))
	{
		std::cout << "Problem loading attack mode side";
	}
	m_blinkerAttackModeSide.setRepeated(true);

	if (!m_blinkerDeathBack.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerDeathBack.png"))
	{
		std::cout << "Problem loading death back";
	}
	m_blinkerDeathBack.setRepeated(true);

	if (!m_blinkerDeathFront.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerDeathFront.png"))
	{
		std::cout << "Problem loading death front";
	}
	m_blinkerDeathFront.setRepeated(true);

	if (!m_blinkerDeathSide.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerDeathSide.png"))
	{
		std::cout << "Problem loading death Side";
	}
	m_blinkerDeathSide.setRepeated(true);

	if (!m_blinkerTeleportBack.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerTeleportBack.png"))
	{
		std::cout << "Problem loading teleport back";
	}
	m_blinkerTeleportBack.setRepeated(true);

	if (!m_blinkerTeleportFront.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerTeleportFront.png"))
	{
		std::cout << "Problem loading teleport front";
	}
	m_blinkerTeleportFront.setRepeated(true);
	
	if (!m_blinkerTeleportSide.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerTeleportSide.png"))
	{
		std::cout << "Problem loading teleport side";
	}
	m_blinkerTeleportFront.setRepeated(true);

	if (!m_blinkerIdleBack.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerIdleBack.png"))
	{
		std::cout << "Problem loading idle back";
	}
	m_blinkerIdleBack.setRepeated(true);

	if (!m_blinkerIdleFront.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerIdleFront.png"))
	{
		std::cout << "Problem loading idle front";
	}
	m_blinkerIdleFront.setRepeated(true);

	if (!m_blinkerIdleSide.loadFromFile("ASSETS\\IMAGES\\Animations Blinker\\BlinkerIdleSide.png"))
	{
		std::cout << "Problem loading idle side";
	}
	m_blinkerIdleSide.setRepeated(true);
}

void Blinker::movePassive()
{
	if (m_idleUp) {
		if (m_idling == 0) {
			jump = { 1.f, -5.f };
		}
		else if (jump.y < 0.f) {
			jump.y += 1.f;
		}
		moveBy(jump);
	}
}

void Blinker::moveBy(sf::Vector2f t_moveV)
{
	m_location += t_moveV;
	m_sprite.setPosition(m_location);
}
