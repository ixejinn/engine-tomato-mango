#ifndef ENVIRONMENTCOMPONENT_H
#define ENVIRONMENTCOMPONENT_H

#include "GameObject/Character/MovementMode.h"

struct BaseStats
{
	float friction{ 1 };
	float accel{ 20 };
	float speed{ 3 };

	tomato::InputControl control{ tomato::InputControl::Direct };
};

#endif // !ENVIRONMENTCOMPONENT_H
