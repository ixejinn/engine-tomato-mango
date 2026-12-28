#ifndef MANGO_WAVECOMPONENT_H
#define MANGO_WAVECOMPONENT_H

#include <cstdint>
#include <entt/entt.hpp>
#include <glm/vec3.hpp>
#include "Simulation/Tick/TickFwd.h"

struct WaveComponent
{
	glm::vec3 origin{ 0 };
	float startRadius{ 0.5f };
	float maxRadius{ 10.f };
	float speed{ 0.05f };
	float height{ 0.5f };
	float thickness{ 0.f };

	tomato::Tick startTick{ 0 };
	entt::entity owner{ entt::null };
	std::uint8_t hitMask{ 0 };
};

struct WaveColliderComponent
{
	entt::entity wave{ entt::null };
};

struct WaveColliderTag {};

#endif // MANGO_WAVECOMPONENT_H
