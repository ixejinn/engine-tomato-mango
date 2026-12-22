#ifndef MANGO_VIEWGIZMORENDERSYSTEM_H
#define MANGO_VIEWGIZMORENDERSYSTEM_H

#include "ECS/Systems/System.h"
#include "Render/UniformBuffer.h"

namespace tomato
{
    class ViewGizmoRenderSystem : public System
    {
    public:
        ViewGizmoRenderSystem();

        void Update(SimContext& simCtx) override;

    private:
        UniformBuffer viewUBO_; // RenderSystem과 별도의 view 유니폼 블록 사용
    };
}

#endif //MANGO_VIEWGIZMORENDERSYSTEM_H