#ifndef ENVIRONMENTSCHEDULE_H
#define ENVIRONMENTSCHEDULE_H

#include <algorithm>
#include <array>
#include <utility>
#include "EnvironmentTypes.h"


/* 특정 시드로 지금 틱이면 어떤 환경인지 결정 */
namespace EnvironmentSchedule
{

	/*  넣은 값이 같으면 결과도 같은 해시 함수 사용
		롤백으로 여러 번 호출해도 안전

		splitmix64
		@TODO: stream 값 추가 (용도별로 난수 사용)
	*/
	inline std::uint64_t Hash(std::uint64_t x)
	{
		x += 0x9E3779B97F4A7C15ull;
		x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
		x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
		return x ^ (x >> 31);
	}

	inline std::uint64_t Random(std::uint32_t seed, int index)
	{
		// 이 시드의 i번째 난수
		// seed와 index 둘 중 하나만 달라도 결과가 달라짐
		return Hash(Hash(seed) ^ static_cast<std::uint64_t>(index));
	}

	/*
	* Fisher-Yates 셔플 - 환경 종류가 들어 있는 배열 순서를 무작위로 섞음
	* 난수가 고르면 모든 순서가 같은 확률로 나옴, 중복 비허용
	*/
	inline constexpr int TypeCount = static_cast<int>(EnvironmentType::COUNT);
	inline std::array<EnvironmentType, TypeCount> MakeOrder(std::uint32_t seed)
	{
		std::array<EnvironmentType, TypeCount> order{};

		// order[0..6]에 7가지 Type 차례대로 채우기
		for (int i = 0; i < static_cast<int>(order.size()); ++i)
			order[i] = static_cast<EnvironmentType>(i);

		// i부터 0까지 역순으로 진행
		// Random()으로 교환할 위치를 결정하고 현재 위치와 교환
		for (int i = static_cast<int>(order.size()) - 1; i > 0; --i)
			std::swap(order[i], order[Random(seed, i) % (i + 1)]);

		return order;
	}

	/* forcedType 0 이상이면 환경 변경 (디버그용) */
	inline EnvironmentState Evaluate(std::uint32_t seed, tomato::Tick tick, int forcedType = -1)
	{
		// seed에 대하여 환경 순서 뽑기
		const auto order = MakeOrder(seed);

		EnvironmentState state;
		// 현재 phase와 localTick 계산
		state.phase = static_cast<int>(
			std::min<tomato::Tick>(tick / EnvironmentPhaseTicks, EnvironmentPhaseCount - 1));
		state.localTick = tick - state.phase * EnvironmentPhaseTicks;

		const bool hasNext = state.phase + 1 < EnvironmentPhaseCount;
		state.type = order[state.phase];
		state.nextType = hasNext ? order[state.phase + 1] : state.type;	// 마지막 페이즈는 nextType == type
		state.warning = hasNext && state.localTick >= EnvironmentPhaseTicks - EnvironmentWarningTicks;

		/* 디버그용, 환경 변경*/
		if (forcedType >= 0 && forcedType < static_cast<int>(EnvironmentType::COUNT))
		{
			state.type = state.nextType = static_cast<EnvironmentType>(forcedType);
			state.warning = false;
		}

		return state;
	}
}

#endif // !ENVIRONMENTSCHEDULE_H
