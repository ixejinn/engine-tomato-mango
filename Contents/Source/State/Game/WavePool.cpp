#include "WavePool.h"
#include <entt/entt.hpp>

#include "ECS/Components/Nametag.h"
#include "ECS/Components/Transform.h"
#include "ECS/Components/Render.h"
#include "ECS/Components/Visibility.h"
#include "ECS/Components/Hierarchy.h"
#include "ECS/Components/Character.h"
#include "ECS/Components/EditorTag.h"
#include "WaveComponent.h"
#include "ECS/Entity/Entity.h"
#include "Prefab/Prefab.h"

#include "Resource/AssetRegistry.h"
#include "Resource/Render/Shader.h"
#include "Resource/Render/Texture.h"

using namespace tomato;

void WavePoolTraits::Assemble(entt::registry& registry_, entt::entity wave)
{
    auto& transform = registry_.get<TransformComponent>(wave);
    transform.SetPosition(glm::vec3{ 0, -2.9f, 0 });
    transform.SetScale(glm::vec3{ 0, 0.1f, 0 });

    auto& render = registry_.emplace<RenderComponent>(wave);
    render.mesh = GetAssetID("Primitive::OpenCylinder_50_10");
    render.doubleSided = true;
    render.color.a = 0.8f;

    auto& stencil = registry_.emplace<StencilComponent>(wave);
    stencil.func = GL_NOTEQUAL;
    stencil.readRef = 1 << 0;
    stencil.readRef = 1 << 0;

    auto& waveCmp = registry_.emplace<WaveComponent>(wave);
}

void WavePoolTraits::Reset(entt::registry& registry_, entt::entity e, entt::entity owner, glm::vec3 pos, float speed, float radius)
{
    auto& waveComp = registry_.get<WaveComponent>(e);
    waveComp.owner = owner;
    waveComp.origin = pos;
    waveComp.speed = speed;
    waveComp.maxRadius = radius;
    waveComp.startTick = 0;
    waveComp.hitMask = 0;

    auto& transform = registry_.get<TransformComponent>(e);
    transform.SetPosition(pos + glm::vec3{0, waveComp.height/2, 0});
    transform.SetScale({ waveComp.startRadius*2, waveComp.height, waveComp.startRadius*2 });

    auto& visibility = registry_.get<VisibilityComponent>(e);
    visibility.visible = true;
}

bool WavePoolTraits::Deactivate(entt::registry& registry_, entt::entity e)
{
    auto& visibility = registry_.get<VisibilityComponent>(e);
    visibility.visible = false;

    return true;
}
