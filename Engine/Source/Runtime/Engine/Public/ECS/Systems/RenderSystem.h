#ifndef MANGO_RENDERSYSTEM_H
#define MANGO_RENDERSYSTEM_H

#include <vector>
#include <entt/fwd.hpp>
#include <glad/glad.h>
#include "ECS/Systems/System.h"
#include "Render/GLStateFwd.h"
#include "Render/UniformBuffer.h"

namespace tomato
{
    class RenderSystem : public System
    {
    public:
        RenderSystem();

        void Update(SimContext& simCtx) override;

    private:
        bool UpdateDrawList(SimContext& simCtx);

        struct DrawItem
        {
            uint64_t sortKey;
            entt::entity entity;
        };
        std::vector<DrawItem> drawList_;

        /// 프레임 공통으로 사용하는 데이터(카메라 행렬, 광원 위치 등)
        /// UniformBindingPoint::View 참고
        UniformBuffer viewUBO_;
    };
}

#endif //MANGO_RENDERSYSTEM_H