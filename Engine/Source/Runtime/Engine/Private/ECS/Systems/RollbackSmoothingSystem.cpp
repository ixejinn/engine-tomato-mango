#include "ECS/Systems/RollbackSmoothingSystem.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/Components/ActiveTag.h"
#include "ECS/Components/Rollback.h"
#include "ECS/Components/Transform.h"

namespace tomato
{
    namespace
    {
        constexpr float MaxFrameDT{0.1f};
        constexpr float SmoothingTimeConstant{0.08f};
        constexpr float MinOffset{1e-4f};
        constexpr float SnapDistance{2.f};
    }

    RollbackSmoothingSystem::RollbackSmoothingSystem()
        : lastTP_(std::chrono::steady_clock::now()) {}

    void RollbackSmoothingSystem::Update(SimContext& simCtx)
    {
        const auto now = std::chrono::steady_clock::now();
        float dt = std::min(std::chrono::duration<float>(now - lastTP_).count(), MaxFrameDT);

        lastTP_ = now;
        if (dt <= 0)
            return;

        const float decay = std::exp(-dt / SmoothingTimeConstant);    // 감쇠

        auto& reg = simCtx.state->GetRegistry();
        for (auto [e, smoothing] : reg.view<ActiveTag, RollbackSmoothingComponent>().each())
        {
            smoothing.offset *= decay;
            if (glm::dot(smoothing.offset, smoothing.offset) < MinOffset * MinOffset)
                smoothing.offset = glm::vec3(0);
        }
    }

    void RollbackSmoothingSystem::CaptureRenderPositions(entt::registry& reg)
    {
        auto view = reg.view<ActiveTag, RollbackSmoothingComponent, TransformComponent>();
        for (auto [e, smoothing, trf] : view.each())
            smoothing.preRenderPosition = trf.GetWorldPosition() + smoothing.offset;
    }

    void RollbackSmoothingSystem::ComputeCorrectionOffsets(entt::registry& reg)
    {
        auto view = reg.view<ActiveTag, RollbackSmoothingComponent, TransformComponent>();
        for (auto [e, smoothing, trf] : view.each())
        {
            const glm::vec3 offset = smoothing.preRenderPosition - trf.GetWorldPosition();
            smoothing.offset = offset;

            // 크게 차이나는 경우 보정없이 바로 이동
            if (glm::dot(offset, offset) > SnapDistance * SnapDistance)
                smoothing.offset = glm::vec3(0);
        }
    }

    glm::vec3 RollbackSmoothingSystem::GetSmoothedWorldPosition(const entt::registry& reg, entt::entity e, const TransformComponent& trf)
    {
        if (const auto* smoothing = reg.try_get<RollbackSmoothingComponent>(e))
            return trf.GetWorldPosition() + smoothing->offset;
        return trf.GetWorldPosition();
    }

    glm::mat4 RollbackSmoothingSystem::GetSmoothedModelMatrix(
        const entt::registry& reg, const entt::entity e, const TransformComponent& trf)
    {
        const auto& model = trf.GetTransformMatrix();

        const auto* smoothing = reg.try_get<RollbackSmoothingComponent>(e);
        if (!smoothing || smoothing->offset == glm::vec3(0))
            return model;

        // offset 만큼 이동 추가
        return glm::translate(glm::mat4{1}, smoothing->offset) * model;
    }
}