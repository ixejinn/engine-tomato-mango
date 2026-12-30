#include <entt/entt.hpp>
#include "Wave/WavePool.h"
#include "Wave/Wave.h"
#include "ECS/Components/Render.h"
#include "ECS/Components/Light.h"
#include "ECS/Components/Transform.h"
#include "ECS/Components/Movement.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Resource/AssetHash.h"
#include "Resource/Render/Shader.h"

using namespace tomato;

void WavePoolTraits::Assemble(entt::registry& registry, const entt::entity e)
{
    auto& render = registry.emplace<RenderComponent>(e);
    render.mesh = GetAssetID("Primitive::OpenCylinder_50_0");
    render.shader = GetAssetID(Shader::PrimitiveUnlitName);
    render.priority = RenderPriority::Transparent;
    render.blendMode = BlendMode::Additive;
    render.doubleSided = true;

    auto& stencil = registry.emplace<StencilComponent>(e);
    stencil.func = GL_EQUAL;
    stencil.readMask = 1 << 0;
    stencil.ref = 1 << 0;

    auto& light = registry.emplace<LightComponent>(e);
    light.type = LightType::Ring;

    auto& wave = registry.emplace<WaveComponent>(e);
}

void WavePoolTraits::Reset(entt::registry& registry, const entt::entity e,
    entt::entity owner, const glm::vec3& pos, float speed, float maxRadius)
{
    auto& waveComp = registry.get<WaveComponent>(e);
    waveComp.origin = pos;
    waveComp.maxRadius = maxRadius;
    waveComp.speed = speed;
    waveComp.owner = owner;
    waveComp.hitMask = 1 << registry.get<PlayerControlledComponent>(owner).playerIdx;
    waveComp.startTick = registry.ctx().get<SimContext>().tick;

    auto& transform = registry.get<TransformComponent>(e);
    transform.SetPosition(pos + glm::vec3{0, waveComp.height * 0.5f, 0});
    transform.SetScale(waveComp.startRadius * 2, waveComp.height, waveComp.startRadius * 2);

    glm::vec3 color = registry.get<RenderComponent>(owner).color;
    registry.get<RenderComponent>(e).color = glm::vec4{color, 1};
    registry.get<LightComponent>(e).color = color;
}