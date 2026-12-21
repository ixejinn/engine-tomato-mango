#ifndef MANGO_EDITORCAMERASYSTEM_H
#define MANGO_EDITORCAMERASYSTEM_H

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <entt/fwd.hpp>
#include "ECS/Systems/System.h"
#include "ECS/SystemFramework/SystemFrameworkEventFwd.h"
#include "Input/InputEventsFwd.h"

namespace tomato
{
    class EditorCameraSystem : public System
    {
    public:
        EditorCameraSystem();

        void Update(SimContext& simCtx) override;

    private:
        enum ViewportNavigation
        {
            None,
            FreeLook,
            Pan
        };

        static constexpr float MouseLookSensitivityDist{500.f};
        static constexpr float CameraMoveSpeed{8.f};

        static constexpr glm::vec3 InitPos{0.f, 1.f, 10.f};
        static constexpr glm::vec3 InitRad{0.f};
        void OnChangeRunMode(const ChangeRunModeEvent& e);

        void UpdateFreeLook(SimContext& simCtx);
        void UpdatePan(SimContext& simCtx);

        glm::vec3 camPos{InitPos};
        glm::vec3 camRad{InitRad};
        bool resetTrf_{true};

        ViewportNavigation mode_{None};
        glm::vec2 preCursorPos;
    };
}

#endif //MANGO_EDITORCAMERASYSTEM_H