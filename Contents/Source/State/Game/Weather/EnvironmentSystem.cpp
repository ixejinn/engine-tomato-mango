#include "EnvironmentSystem.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "State/State.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::TickPhase::Update, tomato::RunMode::Game, EnvironmentSystem)

using namespace tomato;

void EnvironmentSystem::Update(SimContext& simCtx)
{
	//std::cout << __FUNCTION__ << '\n';
	auto& registry = simCtx.state->GetRegistry();
	auto& context = registry.ctx().get<EnvironmentContext>();

	if (simCtx.tick < context.endTick)
		return;

	if (context.environmentIndex >= 2)
	{
		std::cout << "EndRound\n";
		return;
	}

	const uint64_t nextStartTick = context.endTick;
	context.endTick += nextStartTick;
	++context.environmentIndex;

	std::cout << "ChangeEnvironment\n";
}
