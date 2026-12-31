#include <algorithm>
#include "Wave/WaveSystem.h"
#include "Wave/WavePool.h"
#include "Wave/Wave.h"
#include "ECS/Components/Components.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Engine/Engine.h"
#include "State/State.h"
#include "Simulation/SimulationConfig.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::TickPhase::Update, tomato::RunMode::Game | tomato::RunMode::Rollback, WaveSystem)

using namespace tomato;

namespace
{
	float GetWaveRadius(const WaveComponent& wave, const Tick elapsedTick)
	{
		return wave.startRadius + wave.speed * static_cast<float>(std::max<Tick>(elapsedTick, 0)) * FixedDeltaTime;
	}

	/// 2차원에서 보았을 때, 파동 벽[prevR, nowR] 직사각형에서 원(플레이어)과 가장 가까운 점을 찾아, 그 점이 원의 내부에 있으면 맞은 것으로 판단함
	bool IsWaveHit(const WaveComponent& wave, const glm::vec3& playerPos, float playerR, float prevR, float nowR)
	{
		const float dist = glm::length(glm::vec2{ playerPos.x - wave.origin.x, playerPos.z - wave.origin.z });
		const glm::vec2 closestPoint{
			std::clamp(dist, prevR, nowR),
			std::clamp(playerPos.y, wave.origin.y, wave.origin.y + wave.height)};
		const float dx = dist - closestPoint.x;
		const float dy = playerPos.y - closestPoint.y;
		const float reach = playerR + wave.thickness * 0.5f;
		return dx * dx + dy * dy <= reach * reach;
	}
}

void WaveSystem::Update(SimContext& simCtx)
{
	auto& reg = simCtx.state->GetRegistry();

	auto waveView = reg.view<ActiveTag, TransformComponent, WaveComponent>();
	for (auto [e, trf, wave] : waveView.each())
	{
		const auto elapsedTick = simCtx.tick - wave.startTick;
		const float prevR = GetWaveRadius(wave, elapsedTick - 1);
		// 웨이브 소멸
		if (prevR >= wave.maxRadius)
		{
			if (auto* pool = reg.ctx().find<WavePool>())
				pool->Release(reg, e);
			continue;
		}

		const float nowR = std::min(GetWaveRadius(wave, elapsedTick), wave.maxRadius);
		trf.SetScale(nowR * 2.f, wave.height, nowR * 2.f);

		// 충돌 검사
		auto playerView = reg.view<ActiveTag, CharacterTag, TransformComponent>();
		for (auto [player, pTrf] : playerView.each())
		{
			const uint8_t bit = 1 << reg.get<PlayerControlledComponent>(player).playerIdx;
			if (wave.hitMask & bit)
				continue;

			if (IsWaveHit(wave, pTrf.GetLocalPosition(), pTrf.GetLocalScale().x * 0.5f, prevR, nowR))
			{
				wave.hitMask |= bit;
				std::cout << simCtx.tick << " | Hit\n";
			}
		}
	}
}

