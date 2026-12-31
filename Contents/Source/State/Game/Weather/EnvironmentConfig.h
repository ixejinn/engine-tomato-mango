#ifndef ENVIRONMENTCONFIG_H
#define ENVIRONMENTCONFIG_H

#include <array>
#include "EnvironmentTypes.h"
/*
* 환경별로 적용할 설정 값
*/

struct EnvironmentConfig
{
	float duration = 30.f;

	// Physics modifiers
	float frictionMultiplier = 1.f;
	float gravityMultiplier = 1.f;

	// Gameplay modifiers
	float scoreMultiplier = 1.f;
	float itemMultiplier = 1.f;
};

class EnvironmentConfigs
{
public:
	EnvironmentConfigs()
	{
		configs_[static_cast<size_t>(EnvironmentType::Normal)] = {};
	}

	const EnvironmentConfig& Get(EnvironmentType type) const
	{
		return configs_[static_cast<size_t>(type)];
	}

private:
	std::array<EnvironmentConfig,
		static_cast<size_t>(EnvironmentType::COUNT)> configs_;
};

#endif // !ENVIRONMENTCONFIG_H
