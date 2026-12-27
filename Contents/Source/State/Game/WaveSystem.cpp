#include <algorithm>
#include "WaveSystem.h"
#include "ECS/Components/Components.h"
#include "WaveComponent.h"
#include "WavePool.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Engine/Engine.h"
#include "State/State.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::TickPhase::Update, tomato::RunMode::Game, WaveSystem)

using namespace tomato;

void WaveSystem::Update(SimContext& simCtx)
{
	auto& reg = simCtx.state->GetRegistry();
	auto waveView = reg.view<ActiveTag, TransformComponent, WaveComponent>();

	for (auto [e, transform, wave] : waveView.each())
	{/*
		if (transform.GetLocalScale().x >= wave.radius * 2.f)
		{
			if (auto* waveManager = reg.ctx().find<WavePool>())
				waveManager->Release(reg, e);
			continue;
		}*/
	
		if (wave.startTick == 0)
			wave.startTick = simCtx.tick;

		const auto n = simCtx.tick - wave.startTick;
		const float prevR = wave.startRadius + wave.speed * static_cast<float>(n > 0 ? n - 1 : 0);
		if (prevR >= wave.maxRadius)
		{
			if (auto* pool = reg.ctx().find<WavePool>())
				pool->Release(reg, e);
			continue;
		}

		const float nowR = std::min(wave.startRadius + wave.speed * static_cast<float>(n), wave.maxRadius);
		transform.SetScale({ nowR * 2.f, wave.height, nowR * 2.f });

		//충돌 계산 업데이트
		auto playerView = reg.view<ActiveTag, CharacterTag, TransformComponent>();
		for (auto [player, pTrans] : playerView.each())
		{
			auto playerId = reg.get<PlayerControlledComponent>(player).playerIdx;
			const auto bit = 1u << playerId;
			if (wave.owner == player || (wave.hitMask & bit))
				continue;

			if (isWaveHit(wave, pTrans.GetLocalPosition(), pTrans.GetLocalScale().x * 0.5f, prevR, nowR))
			{
				wave.hitMask |= bit;
				std::cout << simCtx.tick << " | Hit\n";
			}
		}
	}
}

bool WaveSystem::isWaveHit(tomato::SimContext& simCtx, entt::entity wave, entt::entity player)
{
	auto& registry = simCtx.state->GetRegistry();

	auto& wTrans = registry.get<TransformComponent>(wave);
	auto& pTrans = registry.get<TransformComponent>(player);

	auto wavePos = wTrans.GetLocalPosition();
	auto playerPos = pTrans.GetLocalPosition();

	float dist = glm::length(glm::vec2{ playerPos.x, playerPos.z } - glm::vec2{ wavePos.x, wavePos.z });
	float dx = dist - wTrans.GetLocalScale().x / 2.f;
	float yq = std::clamp(playerPos.y, wavePos.y, wavePos.y + wTrans.GetLocalScale().y);
	float dy = playerPos.y - yq;
	float pr = (pTrans.GetLocalScale().x / 2.f);

	return dx * dx + dy * dy < pr * pr;
}

bool WaveSystem::isWaveHit(const WaveComponent& wave, const glm::vec3& p, float pr, float prevR, float nowR)
{
	const float dist = glm::length(glm::vec2{ p.x - wave.origin.x, p.z - wave.origin.z });
	const float dx = dist - std::clamp(dist, prevR, nowR);
	const float dy = p.y - std::clamp(p.y, wave.origin.y, wave.origin.y + wave.height);
	const float reach = pr + wave.thickness * 0.5f;
	return dx * dx + dy * dy < reach * reach;
}

