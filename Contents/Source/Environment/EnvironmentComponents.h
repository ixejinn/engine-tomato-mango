#ifndef ENVIRONMENTCOMPONENT_H
#define ENVIRONMENTCOMPONENT_H

#include "GameObject/Character/MovementMode.h"

struct BaseStats
{
	float friction{ 5.f };
	float accel{ 20.f };
	float speed{ 3.f };

	tomato::InputControl control{ tomato::InputControl::Direct };
};

#endif // !ENVIRONMENTCOMPONENT_H
