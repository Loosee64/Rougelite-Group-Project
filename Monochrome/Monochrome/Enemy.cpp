#include "Enemy.h"

sf::Sprite Enemy::getBody()
{
    return m_sprite;
}

sf::FloatRect Enemy::getHitBox()
{
    sf::FloatRect bounds = m_sprite.getGlobalBounds();
    return bounds;
}

void Enemy::checkBounds(sf::FloatRect t_bullet)
{
    if (getHitBox().intersects(t_bullet)) {
        damage();
    }
}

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

void Enemy::damage()
{
    health--;
    if (health == 0) {
        death();
    }
}

void Enemy::death()
{
    m_sprite.setColor(sf::Color::Red);
    m_sprite.rotate(90.f);
}
