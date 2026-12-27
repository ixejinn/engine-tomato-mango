#ifndef MANGO_WAVESYSTEM_H
#define MANGO_WAVESYSTEM_H

#include "ECS/Systems/System.h"
#include <entt/fwd.hpp>
#include <glm/glm.hpp>
#include "WaveComponent.h"
class WaveSystem : public tomato::System
{
public:
    void Update(tomato::SimContext& simCtx);

private:
    bool isWaveHit(tomato::SimContext& simCtx, entt::entity wave, entt::entity player);
    bool isWaveHit(const WaveComponent& wave, const glm::vec3& p, float pr, float prevR, float nowR);
};

#endif //MANGO_WAVESYSTEM_H
