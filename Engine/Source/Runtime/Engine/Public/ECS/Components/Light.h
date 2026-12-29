#ifndef MANGO_LIGHT_H
#define MANGO_LIGHT_H

#include <glm/vec3.hpp>

namespace tomato
{
    enum class LightType
    {
        Point,
        Spotlight,
        Ring
    };

    struct LightComponent
    {
        LightType type{LightType::Point};

        float range{1};
        glm::vec3 color{1, 1, 1};
        float strength{1};

        // for spotlight
        glm::vec3 direction{0};
        float coneAngleInner{0};    // 원뿔의 중심축에서 가장자리까지의 각도(반각)이므로 [0, 90] 범위로 고정됨
        float coneAngleOuter{0};
    };
}

#endif //MANGO_LIGHT_H