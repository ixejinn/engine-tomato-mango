#ifndef ENVIRONMENTRULESYSTEM_H
#define ENVIRONMNETRULESYSTEM_H

#include "ECS/Systems/System.h"

class EnvironmentRuleSystem : public tomato::System
{
public:
	void Update(tomato::SimContext& simCtx) override;
};

#endif // !ENVIRONMENTRULESYSTEM_H
