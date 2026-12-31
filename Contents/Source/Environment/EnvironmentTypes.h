#ifndef ENVIRONMENTTYPES_H
#define ENVIRONMENTTYPES_H

#include <cstdint>
#include "entt/entt.hpp"
#include "Simulation/Tick/TickFwd.h"

inline constexpr tomato::Tick EnvironmentPhaseTicks{ 30 * 60 };
inline constexpr int EnvironmentPhaseCount{ 3 };
inline constexpr int EnvironmentWarningTicks{ 3 * 60 }; // 경고 시간

enum class EnvironmentType : std::uint8_t
{
	Normal, IceAge, LowGravity, Typhoon, Blackout, Lightning, Rainbow, COUNT
};

enum class BlackoutMode : std::uint8_t
{
	None, Flash, Silhouette
};

struct EnvironmentState
{
	EnvironmentType type{ EnvironmentType::Normal };
	EnvironmentType nextType{ EnvironmentType::Normal }; // 마지막 phase에서는 type == nextType

	BlackoutMode blackout{ BlackoutMode::None };

	int phase{ 0 }; 
	tomato::Tick localTick{ 0 }; // phase 안에서 지난 틱

	//float windX{ 0.f };	// 방향 저장 (길이 1)
	//float windY{ 0.f };

	bool warning{ false };
};

struct EnvironmentContext
{
	std::uint32_t seed{ 0 };
	bool allowDebug{ false };
	int forcedType{ -1 };	// 디버그용, -1이면 스케줄대로
	EnvironmentState current{};
};

struct EnvironmentUIContext
{
	entt::entity currentText{ entt::null };
	entt::entity warningText{ entt::null };
};

#endif // !ENVIRONMENTTYPES_H
