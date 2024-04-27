#include "Giant.h"

void Giant::update()
{
	animate();
}

void Giant::animate()
{
	animateSprite();
	animateTransform();
}
