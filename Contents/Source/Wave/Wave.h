#ifndef MANGO_WAVE_H
#define MANGO_WAVE_H

#include <cstdint>
#include <entt/entt.hpp>
#include <glm/vec3.hpp>
#include "Simulation/Tick/TickFwd.h"

struct WaveComponent
{
	glm::vec3 origin{ 0 };
	float startRadius{ 0.5f };
	float maxRadius{ 10.f };
	float speed{ 2.f };
	float height{ 0.05f };
	float thickness{ 0.f };

	entt::entity owner{ entt::null };	// playerIdx 대체 또는 hitMask에 통합
	std::uint8_t hitMask{ 0 };
	tomato::Tick startTick{ 0 };
};

#endif // MANGO_WAVE_H
