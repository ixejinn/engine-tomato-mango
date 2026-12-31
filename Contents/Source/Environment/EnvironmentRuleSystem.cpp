#include "EnvironmentRuleSystem.h"
#include "EnvironmentSchedule.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/Components/Components.h"
#include "Utils/RegistryEntry.h"
#include "Environment/EnvironmentComponents.h"
REGISTER_SYSTEM(tomato::TickPhase::PreUpdate, tomato::RunMode::Game | tomato::RunMode::Rollback, EnvironmentRuleSystem)

void EnvironmentRuleSystem::Update(tomato::SimContext& simCtx)
{
	auto& registry = simCtx.state->GetRegistry();
	auto* environment = registry.ctx().find<EnvironmentContext>();
	if (!environment)
		return;

	EnvironmentType pre = environment->current.type;
	environment->current =
		EnvironmentSchedule::Evaluate(environment->seed, simCtx.tick, environment->forcedType);

	auto playerView = registry.view<tomato::ActiveTag, tomato::CharacterTag,
		tomato::FrictionComponent, tomato::VelocityComponent, tomato::MovementComponent, BaseStats>();
	for (auto [player, friction, velocity, movement, base] :playerView.each())
	{
		float groundFriction = base.friction;
		float accel = base.accel;
		float speed = base.speed;
		auto control = base.control;

		/* 환경 적용 */
		if (environment->current.type == EnvironmentType::IceAge)
		{
			groundFriction *= 0.2f;
			accel *= 0.3f;
			control = tomato::InputControl::Accelerate;
		}

		friction.groundFriction = groundFriction;
		velocity.acceleration = accel;
		velocity.horizontalSpeed = speed;
		movement.control = control;
	}
}
