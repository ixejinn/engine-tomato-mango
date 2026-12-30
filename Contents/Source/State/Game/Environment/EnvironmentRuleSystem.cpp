#include "EnvironmentRuleSystem.h"
#include "EnvironmentSchedule.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::TickPhase::PreUpdate, tomato::RunMode::Game, EnvironmentRuleSystem)

void EnvironmentRuleSystem::Update(tomato::SimContext& simCtx)
{
	auto* environment = simCtx.state->GetRegistry().ctx().find<EnvironmentContext>();
	if (!environment)
		return;

	EnvironmentType pre = environment->current.type;
	environment->current = EnvironmentSchedule::Evaluate(environment->seed, simCtx.tick, environment->forceType);
	if (pre != environment->current.type)
		std::cout << simCtx.tick << " | " << (int)environment->current.type << '\n';
}
