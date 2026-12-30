#ifndef MANGO_LIGHTSYSTEM_H
#define MANGO_LIGHTSYSTEM_H

#include "ECS/Systems/System.h"
#include "Render/UniformBuffer.h"

namespace tomato
{
    class LightSystem : public System
    {
    public:
        LightSystem();

        void Update(SimContext& simCtx) override;

    private:
        UniformBuffer lightUBO_;
    };
}

#endif //MANGO_LIGHTSYSTEM_H