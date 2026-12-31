#ifndef ENVIRONMENTVISUALSYSTEM_H
#define ENVIRONMENTVISUALSYSTEM_H

#include "ECS/Systems/System.h"
#include "EnvironmentTypes.h"

class EnvironmentVisualSystem : public tomato::System
{
public:
	void Update(tomato::SimContext& simCtx) override;

private:

	std::string ToString(EnvironmentType type);

	int lastType_{ -1 };
	int lastPhase_{ -1 };
	bool warned_{ false };
	int heldKey_{ -1 };
};

#endif // !ENVIRONMENTVISUALSYSTEM_H
