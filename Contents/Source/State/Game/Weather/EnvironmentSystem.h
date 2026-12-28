#ifndef ENVIRONMENTSYSTEM_H
#define ENVIRONMENTSYSTEM_H

#include "ECS/Systems/System.h"
#include <entt/fwd.hpp>

#include "EnvironmentConfig.h"
#include "EnvironmentContext.h"

class EnvironmentSystem : public tomato::System
{
public:
	void Update(tomato::SimContext& simCtx);
	/*void StartRound();
	void EndRound();*/

private:
	EnvironmentType SelectNextEnvironment();
	void ChangeEnvironment(EnvironmentType type, tomato::Tick startTick);

private:
	EnvironmentConfigs configs_;
};
#endif // !ENVIRONMENTSYSTEM_H
