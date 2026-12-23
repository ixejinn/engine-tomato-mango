#include "ECS/Systems/BlobShadowSystem.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/Components/ActiveTag.h"
#include "ECS/Components/BlobShadow.h"
#include "ECS/Components/Render.h"
#include "ECS/Components/Transform.h"
#include "ECS/Components/Visibility.h"
#include "ECS/Entity/Entity.h"
#include "ECS/Systems/RollbackSmoothingSystem.h"
#include "Render/UniformBlocks.h"

namespace tomato
{
    BlobShadowSystem::BlobShadowSystem() : shadowUBO_(sizeof(BlobShadowUniforms), UniformBindingPoint::BlobShadow)
    {
        shadowUBO_.Bind();
    }

    void BlobShadowSystem::Update(SimContext& simCtx)
    {
        auto& registry = simCtx.state->GetRegistry();

        BlobShadowUniforms shadowUniforms;

        auto view = registry.view<ActiveTag, VisibilityComponent, TransformComponent, BlobShadowComponent>();
        for (const auto& [e, visibility, trf, blob] : view.each())
        {
            if (!IsVisible(visibility))
                continue;

            if (!registry.all_of<RenderComponent>(e))
                continue;

            if (shadowUniforms.count >= MaxShadows)
            {
                TMT_WARN << "Over MaxShadows";
                break;
            }

            const glm::vec3 scl = trf.GetWorldScale();
            glm::vec3 footPos = RollbackSmoothingSystem::GetSmoothedWorldPosition(registry, e, trf);
            footPos.y -= scl.y * 0.5f;
            shadowUniforms.shadows[shadowUniforms.count++] = BlobShadowInfo
            {
                .footPos = footPos,
                .radius = scl.x * 0.5f * blob.radiusScale
            };
        }

        shadowUBO_.Update(shadowUniforms);
    }
}
