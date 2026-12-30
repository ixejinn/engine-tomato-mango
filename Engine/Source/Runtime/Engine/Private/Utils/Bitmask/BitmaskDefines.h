#ifndef MANGO_BITMASKFWD_H
#define MANGO_BITMASKFWD_H

#include <type_traits>
#include "Input/InputFwd.h"
#include "Collision/CollisionTypesFwd.h"
#include "ECS/Forward/SystemFrameworkFwd.h"
#include "ECS/Forward/TransformDirtyFwd.h"
#include "ECS/Forward/UIDirtyFwd.h"
#include "Render/ShaderFeature.h"
#include "Serialization/ComponentInfo.h"

namespace tomato {

    template<typename T>
    struct is_bitmask : std::false_type {};

    template<> struct is_bitmask<InputAction>       : std::true_type {};

    // template<> struct is_bitmask<CollisionLayer>    : std::true_type {};
    template<> struct is_bitmask<CollisionLayerFlag>: std::true_type {};
    template<> struct is_bitmask<ColliderType>      : std::true_type {};
    template<> struct is_bitmask<Transform::Dirty>  : std::true_type {};
    template<> struct is_bitmask<UI::Dirty>  : std::true_type {};

    template<> struct is_bitmask<RunMode>           : std::true_type {};

    template<> struct is_bitmask<ShaderFeature>     : std::true_type {};

    template<> struct is_bitmask<Serialization::ComponentFlags> : std::true_type {};
}

#endif //MANGO_BITMASKFWD_H