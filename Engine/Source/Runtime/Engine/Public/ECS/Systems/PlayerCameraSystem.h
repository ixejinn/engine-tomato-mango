#ifndef MANGO_PLAYERCAMERASYSTEM_H
#define MANGO_PLAYERCAMERASYSTEM_H

#include "ECS/Systems/System.h"
#include "ECS/SystemFramework/SystemFrameworkEventFwd.h"

namespace tomato
{
    class PlayerCameraSystem : public System
    {
    public:
        PlayerCameraSystem();

        void Update(SimContext& simCtx) override;

    private:
        static void OnChangeRunMode(const ChangeRunModeEvent& e);
    };
}

#endif //MANGO_PLAYERCAMERASYSTEM_H
