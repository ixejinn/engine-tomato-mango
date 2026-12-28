#ifndef ENVIRONMENTCONTEXT_H
#define ENVIRONMENTCONTEXT_H

#include <cstdint>
#include "Simulation/Tick/TickFwd.h"
#include "EnvironmentTypes.h"

struct EnvironmentContext
{
	EnvironmentType currentType = EnvironmentType::Normal;

	tomato::Tick startTick = 0;
	tomato::Tick endTick = 0;

	uint32_t environmentIndex = 0;
};
#endif // !ENVIRONMENTCONTEXT_H
