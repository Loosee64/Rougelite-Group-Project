/// <summary>
/// Enemy class definition
/// parent of: Blinker, Crawler, Eyeris, Giant
/// @author Cialan Patterson (C00297034)
/// </summary>
#include "Enemy.h"

/// <summary>
/// Get the sf::Sprite for this particular enemy.
/// Called from Game.cpp for m_window.draw()
/// </summary>
/// <returns>sf::sprite for Enemy</returns>
sf::Sprite Enemy::getBody()
{
    return m_sprite;
}

/// <summary>
/// Get enemy Global Bounds for collision
/// Called from Enemy.cpp line 27 and Game.cpp 462&465 for intersection
/// </summary>
/// <returns>sf::FloatRect extents of enemy</returns>
sf::FloatRect Enemy::getHitBox()
{
    sf::FloatRect bounds = m_sprite.getGlobalBounds();
    return bounds;
}

sf::Vector2f Enemy::getPosition()
{
    return m_location;
}

/// <summary>
/// Checks if player bullet has hit the enemy body
/// Called from blinker / child enemy objects.
/// </summary>
/// <param name="t_bullet"></param>
/// <returns>true if enemy was hit, false otherwise</returns>
bool Enemy::checkBounds(sf::FloatRect t_bullet)
{
    if (getHitBox().intersects(t_bullet)) {
        damage();
        return true;
    }
    return false;
}

void Enemy::setPlayerPos(sf::Vector2f t_pos)
{
    playerPos = t_pos;
}

/// <summary>
/// Resets health, color, rotation. Sets new random position.
/// Called by Crawler in Constructor, called by Eyeris in Constructor
/// Called in Roomgen.h
/// </summary>
void Enemy::respawn()
{
    health = max_health;
    m_sprite.setColor(sf::Color::White);
    m_sprite.setRotation(0.f);

    float xPos = 0.f;
    float yPos = 0.f;

    xPos = (float)(rand() % (ENEMY_SPAWN_X)+WALL_BUFFER * 2);
    yPos = (float)(rand() % (ENEMY_SPAWN_Y)+WALL_BUFFER * 2);
    m_location = {xPos, yPos};
    m_sprite.setPosition(m_location);
}

/// <summary>
/// Decrements health on call, if no health than call death.
/// </summary>
void Enemy::damage()
{
    health--;
    if (health == 0) {
        death();
    }
}

/// <summary>
/// Cause enemy to visually 'die' - rotate 90 degrees and 
/// recolour to red.
/// </summary>
void Enemy::death()
{
    m_sprite.setColor(sf::Color::Red);
    m_sprite.rotate(90.f);
}
