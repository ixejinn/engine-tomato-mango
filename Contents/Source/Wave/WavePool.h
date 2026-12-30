#ifndef MANGO_WAVEPOOL_H
#define MANGO_WAVEPOOL_H

#include <entt/fwd.hpp>
#include <glm/vec3.hpp>
#include "Containers/EntityPool.h"

struct WavePoolTraits
{
	static constexpr uint32_t N = 32;
	static constexpr const char* Name = "Wave";

	static void Assemble(entt::registry& registry, entt::entity e);

	static void Reset(entt::registry& registry, entt::entity e,
		entt::entity owner, const glm::vec3& pos, float speed = 2.5f, float maxRadius = 10.f);
};

using WavePool = tomato::EntityPool<WavePoolTraits>;

#endif //MANGO_WAVEPOOL_H
