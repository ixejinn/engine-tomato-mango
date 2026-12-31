#ifndef MANGO_DIRECTIONALLIGHT_H
#define MANGO_DIRECTIONALLIGHT_H

#include <glm/vec3.hpp>

namespace tomato
{
	/* state 당 1개만 존재해야 함 */
	struct DirectionalLightComponent
	{
		glm::vec3 direction{ 0, 1, 0 };
	};
}

#endif // !MANGO_DIRECTIONALLIGHT_H
