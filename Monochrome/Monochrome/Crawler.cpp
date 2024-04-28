/// <summary>
/// Crawler class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Crawler.h"

/// <summary>
/// Inherits from Enemy, crawls on ground towards player, melees when in range.
/// Load & set texture, origin and scale, call respawn.
/// </summary>
Crawler::Crawler()
{
	m_texture.loadFromFile("ASSETS/IMAGES/Crawler.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setOrigin(0.f, m_sprite.getGlobalBounds().height);
	m_sprite.scale(2.f, 2.f);
	respawn();
}

/// <summary>
/// Standard Crawler behavior
/// </summary>
void Crawler::update()
{
	setUpTextures();
	move();
	animate();
}

/// <summary>
/// Crawler moves towards player
/// </summary>
void Crawler::move()
{
}

/// <summary>
/// sets up Crawler textures
/// </summary>
void Crawler::setUpTextures()
{
	if (!m_crawlerAttackBack.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerBackAttack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerAttackBack.setRepeated(true);

	if (!m_crawlerAttackFront.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerFrontAttack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerAttackFront.setRepeated(true);

	if (!m_crawlerAttackSide.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerAttack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerAttackSide.setRepeated(true);


	if (!m_crawlerIdleBack.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerIdleBack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerIdleBack.setRepeated(true);

	if (!m_crawlerIdleFront.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerIdleFront.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerIdleFront.setRepeated(true);

	if (!m_crawlerIdleSide.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerIdleSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerIdleSide.setRepeated(true);


	if (!m_crawlerWalkBack.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerBackMovement.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerWalkBack.setRepeated(true);

	if (!m_crawlerWalkFront.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerFrontMovement.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerWalkFront.setRepeated(true);

	if (!m_crawlerWalkSide.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerMovementSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerWalkSide.setRepeated(true);


	if (!m_crawlerDeathBack.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerBackDeath.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerDeathBack.setRepeated(true);

	if (!m_crawlerDeathFront.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerFrontDeath.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerDeathFront.setRepeated(true);

	if (!m_crawlerDeathSide.loadFromFile("ASSETS\\IMAGES\\Animations Crawler\\CrawlerDeathSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_crawlerDeathSide.setRepeated(true);
}

/// <summary>
/// Play relevant Crawler animations
/// </summary>
void Crawler::animate()
{
	animateSprite();
	animateTransform();
}

/// <summary>
/// Animations for Crawler,
/// Death, Idle, Walk, Attack
/// </summary>
void Crawler::animateSprite()
{
	int frameIdle = 0;
	int frameAttack = 0;
	int frameDeath = 0;
	int frameWalk = 0;

	crawlerIdleFramesCounter += crawlerIdleFramesIncrement;
	frameIdle = static_cast<int>(crawlerIdleFramesCounter);

	crawlerAttackFramesCounter += crawlerAttackFramesIncrement;
	frameAttack = static_cast<int>(crawlerAttackFramesCounter);

	crawlerDeathFramesCounter += crawlerDeathFramesIncrement;
	frameDeath = static_cast<int>(crawlerDeathFramesCounter);

	crawlerWalkFramesCounter += crawlerWalkFramesIncrement;
	frameWalk = static_cast<int>(crawlerWalkFramesCounter);


	if (attacking && m_direction == Direction::South)
	{
		m_textureRectSize = { 62,56 };

		if (crawlerAttackFrames != frameAttack)
		{
			frameAttack = crawlerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerAttackFront);
		}

	}
	else if (attacking && m_direction == Direction::North)
	{
		m_textureRectSize = { 49,52 };

		if (crawlerAttackFrames != frameAttack)
		{
			frameAttack = crawlerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerAttackBack);
		}

	}
	else if (attacking && m_direction == Direction::East)
	{
		m_textureRectSize = { 62,48 };

		if (crawlerAttackFrames != frameAttack)
		{
			frameAttack = crawlerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerAttackSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (attacking && m_direction == Direction::West)
	{
		m_textureRectSize = { 62,48 };

		if (crawlerAttackFrames != frameAttack)
		{
			frameAttack = crawlerAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerAttackSide);
		}
	}

	if (health == 0 && m_direction == Direction::North)
	{
		m_textureRectSize = { 31,52 };

		if (crawlerDeathFrames != frameDeath)
		{
			frameDeath = crawlerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerDeathFront);
		}
	}
	else if (health == 0 && m_direction == Direction::South)
	{
		m_textureRectSize = { 31,55 };

		if (crawlerDeathFrames != frameDeath)
		{
			frameDeath = crawlerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerDeathBack);
		}
	}
	else if (health == 0 && m_direction == Direction::East)
	{
		m_textureRectSize = { 57,49 };

		if (crawlerDeathFrames != frameDeath)
		{
			frameDeath = crawlerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerDeathSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (health == 0 && m_direction == Direction::West)
	{
		m_textureRectSize = { 57,49 };

		if (crawlerDeathFrames != frameDeath)
		{
			frameDeath = crawlerDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerDeathSide);
		}
	}

	if (m_idle && m_direction == Direction::North)
	{
		m_textureRectSize = { 31,52 };

		if (crawlerIdleFrames != frameIdle)
		{
			frameIdle = crawlerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerIdleFront);
		}
	}
	else if (m_idle && m_direction == Direction::South)
	{
		m_textureRectSize = { 31,44 };

		if (crawlerIdleFrames != frameIdle)
		{
			frameIdle = crawlerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerIdleBack);
		}
	}
	else if (m_idle && m_direction == Direction::East)
	{
		m_textureRectSize = { 48,46 };

		if (crawlerIdleFrames != frameIdle)
		{
			frameIdle = crawlerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerIdleSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (m_idle && m_direction == Direction::West)
	{
		m_textureRectSize = { 48,46 };

		if (crawlerIdleFrames != frameIdle)
		{
			frameIdle = crawlerIdleFrames;
			m_sprite.setTextureRect(sf::IntRect(frameIdle * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerIdleSide);
		}
	}


	if (m_direction == Direction::North)
	{
		m_textureRectSize = { 31,56 };

		if (crawlerWalkFrames != frameWalk)
		{
			frameWalk = crawlerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerWalkFront);
		}
	}
	else if (m_direction == Direction::South)
	{
		m_textureRectSize = { 31,55 };

		if (frameWalk != crawlerWalkFrames)
		{
			frameWalk = crawlerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerWalkBack);
		}
	}
	else if (m_direction == Direction::East)
	{
		m_textureRectSize = { 68,58 };

		if (crawlerWalkFrames != frameWalk)
		{
			frameWalk = crawlerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerWalkSide);
			m_sprite.scale(-1, 1);
		}
	}
	if (m_direction == Direction::West)
	{
		m_textureRectSize = { 68,58 };

		if (crawlerWalkFrames != frameWalk)
		{
			frameWalk = crawlerWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_crawlerWalkSide);
		}
	}
}

void Crawler::animateTransform()
{
}
