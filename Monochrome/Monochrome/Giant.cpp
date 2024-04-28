/// <summary>
/// Giant class definition
/// parent: Enemy
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Giant.h"

Giant::Giant()
{
}

void Giant::update()
{
	animate();
}

void Giant::setUpTextures()
{
	if (!m_giantAttackBack.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantAttackBack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantAttackBack.setRepeated(true);

	if (!m_giantAttackFront.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantAttack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantAttackFront.setRepeated(true);

	if (!m_giantAttackSide.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantAttackSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantAttackSide.setRepeated(true);


	if (!m_giantWalkBack.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantWalkBack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantWalkBack.setRepeated(true);

	if (!m_giantWalkFront.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantWalkFront.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantWalkFront.setRepeated(true);

	if (!m_giantWalkSide.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantWalkSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantWalkSide.setRepeated(true);


	if (!m_giantDeathBack.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantDeathBack.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantDeathBack.setRepeated(true);

	if (!m_giantDeathFront.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantDeathFront.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantDeathFront.setRepeated(true);

	if (!m_giantDeathSide.loadFromFile("ASSETS\\IMAGES\\Animations Giant\\GiantDeathSide.png"))
	{
		std::cout << "Problem loading attack back";
	}
	m_giantDeathSide.setRepeated(true);
}

void Giant::animate()
{
	animateSprite();
	animateTransform();
}

void Giant::animateSprite()
{
	int frameAttack = 0;
	int frameDeath = 0;
	int frameWalk = 0;

	giantAttackFramesCounter += giantAttackFramesIncrement;
	frameAttack = static_cast<int>(giantAttackFramesCounter);

	giantDeathFramesCounter += giantDeathFramesIncrement;
	frameDeath = static_cast<int>(giantDeathFramesCounter);

	giantWalkFramesCounter += giantWalkFramesIncrement;
	frameWalk = static_cast<int>(giantWalkFramesCounter);


	if (m_attacking && m_direction == Direction::South)
	{
		m_textureRectSize = { 143,127 };

		if (giantAttackFrames != frameAttack)
		{
			frameAttack = giantAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantAttackFront);
		}

	}
	else if (m_attacking && m_direction == Direction::North)
	{
		m_textureRectSize = { 143,127 };

		if (giantAttackFrames != frameAttack)
		{
			frameAttack = giantAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantAttackBack);
		}

	}
	else if (m_attacking && m_direction == Direction::East)
	{
		m_textureRectSize = { 120,127 };

		if (giantAttackFrames  != frameAttack)
		{
			frameAttack = giantAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantAttackSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (m_attacking && m_direction == Direction::West)
	{
		m_textureRectSize = { 120,127 };

		if (frameAttack != giantAttackFrames)
		{
			frameAttack = giantAttackFrames;
			m_sprite.setTextureRect(sf::IntRect(frameAttack * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantAttackSide);
		}
	}

	if (health == 0 && m_direction == Direction::North)
	{
		m_textureRectSize = { 143,127 };

		if (giantDeathFrames != frameDeath)
		{
			frameDeath = giantDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantDeathFront);
		}
	}
	else if (health == 0 && m_direction == Direction::South)
	{
		m_textureRectSize = { 143,127 };

		if (giantDeathFrames != frameDeath)
		{
			frameDeath = giantDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantDeathBack);
		}
	}
	else if (health == 0 && m_direction == Direction::East)
	{
		m_textureRectSize = { 80,127 };

		if (giantDeathFrames != frameDeath)
		{
			frameDeath = giantDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantDeathSide);
			m_sprite.scale(-1, 1);
		}
	}
	else if (health == 0 && m_direction == Direction::West)
	{
		m_textureRectSize = { 80,127 };

		if (giantDeathFrames != frameDeath)
		{
			frameDeath = giantDeathFrames;
			m_sprite.setTextureRect(sf::IntRect(frameDeath * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantDeathSide);
		}
	}


	if (m_direction == Direction::North)
	{
		m_textureRectSize = { 143,127 };

		if (giantWalkFrames != frameWalk)
		{
			frameWalk = giantWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantWalkFront);
		}
	}
	else if (m_direction == Direction::South)
	{
		m_textureRectSize = { 143,127 };

		if (giantWalkFrames != frameWalk)
		{
			frameWalk = giantWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantWalkBack);
		}
	}
	else if (m_direction == Direction::East)
	{
		m_textureRectSize = { 112,127 };

		if (giantWalkFrames != frameWalk)
		{
			frameWalk = giantWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantWalkSide);
			m_sprite.scale(-1, 1);
		}
	}
	if (m_direction == Direction::West)
	{
		m_textureRectSize = { 112,127 };

		if (giantWalkFrames != frameWalk)
		{
			frameWalk = giantWalkFrames;
			m_sprite.setTextureRect(sf::IntRect(frameWalk * m_textureRectSize.x, 0, m_textureRectSize.x, m_textureRectSize.y));
			m_sprite.setTexture(m_giantWalkSide);
		}
	}
}

void Giant::animateTransform()
{
}
