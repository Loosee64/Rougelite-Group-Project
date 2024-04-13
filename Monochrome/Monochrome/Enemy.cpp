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
