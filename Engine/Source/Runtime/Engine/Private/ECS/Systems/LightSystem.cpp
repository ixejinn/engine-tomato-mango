#include "ECS/Systems/LightSystem.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/Components/ActiveTag.h"
#include "ECS/Components/Transform.h"
#include "ECS/Components/Visibility.h"
#include "ECS/Components/Render.h"
#include "ECS/Components/Light.h"
#include "ECS/Entity/Entity.h"
#include "Render/UniformBlocks.h"

namespace tomato
{
    LightSystem::LightSystem() : lightUBO_(sizeof(LightUniforms), UniformBindingPoint::Light)
    {
        lightUBO_.Bind();
    }

    void LightSystem::Update(SimContext& simCtx)
    {
        auto& registry = simCtx.state->GetRegistry();

        LightUniforms lightUniforms;

        auto view = registry.view<ActiveTag, VisibilityComponent, TransformComponent, LightComponent>();
        for (const auto& [e, visibility, trf, light]: view.each())
        {
            if (!IsVisible(visibility))
                continue;

            if (!registry.all_of<RenderComponent>(e))
                continue;

            switch (light.type)
            {
                case LightType::Point:
                    if (lightUniforms.pointCount >= MaxLights)
                        continue;

                    lightUniforms.points[lightUniforms.pointCount++] = PointLight
                    {
                        .position = trf.GetWorldPosition(),
                        .range = light.range,
                        .color = light.color,
                        .strength = light.strength,
                    };
                    break;

                case LightType::Spotlight:
                    if (lightUniforms.spotlightCount >= MaxLights)
                        continue;

                    light.coneAngleOuter = std::clamp(light.coneAngleOuter, 0.f, 90.f);
                    light.coneAngleInner = std::clamp(light.coneAngleInner, 0.f, light.coneAngleOuter);

                    lightUniforms.spotlights[lightUniforms.spotlightCount++] = SpotlightLight
                    {
                        .light = PointLight
                        {
                            .position = trf.GetWorldPosition(),
                            .range = light.range,
                            .color = light.color,
                            .strength = light.strength
                        },
                        .direction = glm::normalize(light.direction),
                        .cosConeAngleInner = glm::cos(glm::radians(light.coneAngleInner)),
                        .cosConeAngleOuter = glm::cos(glm::radians(light.coneAngleOuter))
                    };
                    break;

                case LightType::Ring:
                    if (lightUniforms.ringCount >= MaxLights)
                        continue;

                    lightUniforms.rings[lightUniforms.ringCount++] = RingLight
                    {
                        .light = PointLight
                        {
                            .position = trf.GetWorldPosition(),
                            .range = light.range,
                            .color = light.color,
                            .strength = light.strength
                        },
                        .radius = trf.GetWorldScale().x * 0.5f
                    };
                    break;
            }
        }

        lightUBO_.Update(lightUniforms);
    }
}