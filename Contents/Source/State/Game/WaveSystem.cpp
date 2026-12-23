#include "WaveSystem.h"
#include "ECS/Components/Components.h"
#include "WaveComponent.h"
#include "WavePool.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "State/State.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::TickPhase::Update, tomato::RunMode::Game, WaveSystem)

using namespace tomato;

void WaveSystem::Update(SimContext& simCtx)
{
	auto& reg = simCtx.state->GetRegistry();
	auto waveView = reg.view<ActiveTag, TransformComponent, WaveComponent>();

	for (auto [e, transform, wave] : waveView.each())
	{
		//if (!wave.active) continue; // change active tag?
		if (transform.GetLocalScale().x >= wave.radius * 2.f)
		{
			if (auto* waveManager = reg.ctx().find<WavePool>())
				waveManager->Release(reg, e);
		}

		if (wave.startTick == 0)
			wave.startTick = simCtx.tick;

		float x = transform.GetLocalScale().x + wave.speed * wave.radius;
		float z = transform.GetLocalScale().z + wave.speed * wave.radius;
		float y = transform.GetLocalScale().y;
		transform.SetScale({ x, y, z });

		//충돌 계산 업데이트

	}
}
