#include "EnvironmentRuleSystem.h"
#include "EnvironmentSchedule.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/Components/Components.h"
#include "Utils/RegistryEntry.h"
#include "State/Game/Environment/EnvironmentComponents.h"
REGISTER_SYSTEM(tomato::TickPhase::PreUpdate, tomato::RunMode::Game, EnvironmentRuleSystem)

void EnvironmentRuleSystem::Update(tomato::SimContext& simCtx)
{
	auto& registry = simCtx.state->GetRegistry();
	auto* environment = registry.ctx().find<EnvironmentContext>();
	if (!environment)
		return;

	EnvironmentType pre = environment->current.type;
	environment->current = EnvironmentSchedule::Evaluate(environment->seed, simCtx.tick, environment->forcedType);

	auto playerView = registry.view<tomato::ActiveTag, tomato::CharacterTag,
		tomato::FrictionComponent, tomato::VelocityComponent, tomato::MovementComponent, BaseStats>();
	for (auto [player, friction, velocity, movement, baseStats] :playerView.each())
	{
		float frictionMultiplier = 1.f;

		if (environment->current.type == EnvironmentType::IceAge)
		{
			frictionMultiplier = 0.2f;
			baseStats.control = tomato::InputControl::Accelerate;
		}
		else
			baseStats.control = tomato::InputControl::Direct;

		friction.groundFriction = 5.f * baseStats.friction * frictionMultiplier;
		velocity.acceleration = baseStats.accel;
		velocity.horizontalSpeed = baseStats.speed;
		movement.control = baseStats.control;
	}
}
