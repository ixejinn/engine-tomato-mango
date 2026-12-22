#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include "ECS/Systems/CharacterMovementSystem.h"
#include "ECS/Components/ActiveTag.h"
#include "ECS/Components/Camera.h"
#include "ECS/Components/Transform.h"
#include "ECS/Components/Velocity.h"
#include "ECS/Components/Movement.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Utils/Bitmask/BitmaskOperators.h"
#include "GameObject/Character/CharacterMovement.h"
#include "GameObject/Character/CharacterMovementConfig.h"
#include "GameObject/Character/CharacterInputActions.h"
#include "Simulation/SimulationConfig.h"

namespace tomato
{
    void CharacterMovementSystem::Update(SimContext &simCtx)
    {
        auto& registry = simCtx.state->GetRegistry();
        const auto& actions = simCtx.state->GetCharacterInputActions();

        const auto* camera = registry.try_get<CameraComponent>(registry.ctx().get<RenderContext>().mainCam);
        // 카메라의 right 벡터를 월드 좌표 수평면에 투영하여 캐릭터를 이동시킬 기저 벡터 right, forward를 구함
        const auto right = glm::normalize(glm::vec3{camera->right.x, 0, camera->right.z});
        const auto forward = glm::cross(glm::vec3{0, 1, 0}, right);

        auto view = registry.view<ActiveTag, VelocityComponent, PlayerControlledComponent, MovementComponent>();
        for (auto [e, velocity, controlled, move] : view.each())
        {
            const auto& snapshot = simCtx.state->GetPlayerInputTimelines()[controlled.playerIdx][simCtx.tick];
            if (snapshot.tick != simCtx.tick)
                continue;
            const InputAction down{snapshot.down};
            const InputAction pressed{snapshot.pressed};

            // Move
            int x = 0, y = 0;
            if (HasFlag(down, actions.moveUp))
                ++y;
            if (HasFlag(down, actions.moveDown))
                --y;
            if (HasFlag(down, actions.moveLeft))
                --x;
            if (HasFlag(down, actions.moveRight))
                ++x;

            const glm::vec3 moveDir = static_cast<float>(x) * right + static_cast<float>(y) * forward;
            glm::vec2 input{moveDir.x, moveDir.z};
            if (x != 0 && y != 0)
                input = glm::normalize(input);

            velocity.input = glm::vec3(0);
            if (x != 0 || y != 0)
            {
                switch (move.control)
                {
                    case InputControl::Direct:
                        velocity.input = glm::vec3(input.x, 0, input.y) * velocity.horizontalSpeed;
                        break;
                    case InputControl::Accelerate:
                    {
                        velocity.input = glm::vec3(0.0f);

                        glm::vec2 horizontal{velocity.velocity.x, velocity.velocity.z};
                        float prevSpeed = glm::length(horizontal);
                        float speedAlongInput = glm::dot(horizontal, input);
                        float addSpeed = velocity.horizontalSpeed - speedAlongInput;

                        if (addSpeed > 0)
                        {
                            horizontal += std::min(velocity.acceleration * FixedDeltaTime, addSpeed) * input;

                            // 입력으로 속력이 최고 속도(velocity.horizontalSpeed) 이상으로 빨라지지 않도록 제한
                            // prevSpeed가 입력 이외 요소로 더 빨라진 경우는 그대로 유지
                            float limit = std::max(velocity.horizontalSpeed, prevSpeed);
                            float speed = glm::length(horizontal);
                            if (speed > limit)
                                horizontal *= limit / speed;

                            velocity.velocity.x = horizontal.x;
                            velocity.velocity.z = horizontal.y;
                        }
                    }
                        break;
                }
            }

            // Jump
            if (HasFlag(pressed, actions.jump) && move.jumpCnt < MaxJumps)
                CharacterMovement::Jump(registry, e, move, velocity, JumpSpeed);
        }
    }
}
