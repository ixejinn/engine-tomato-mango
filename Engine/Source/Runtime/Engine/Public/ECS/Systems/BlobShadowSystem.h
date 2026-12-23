#ifndef MANGO_BLOBSHADOWSYSTEM_H
#define MANGO_BLOBSHADOWSYSTEM_H

#include "ECS/Systems/System.h"
#include "Render/UniformBuffer.h"

namespace tomato
{
    class BlobShadowSystem : public System
    {
    public:
        BlobShadowSystem();

        void Update(SimContext& simCtx) override;

    private:
        UniformBuffer shadowUBO_;
    };
}

#endif //MANGO_BLOBSHADOWSYSTEM_H