#ifndef MANGO_ENTITY_HIERARCHY_H
#define MANGO_ENTITY_HIERARCHY_H

#include <entt/entt.hpp>
#include "ECS/Components/Hierarchy.h"

namespace tomato
{
    entt::entity GetRootEntity(entt::registry& registry, entt::entity cur);
    entt::entity GetRootEntity(entt::registry* registry, entt::entity cur);

    void SetHierarchy(entt::registry& registry, entt::entity parent, entt::entity child);
    bool IsDescendant(entt::registry& registry, entt::entity descendant, entt::entity ancestor);

    void OnHierarchyComponentDestroyed(entt::registry& registry, entt::entity entity);

    template<typename Component>
    void EmplaceComponentHierarchy(entt::registry& registry, const entt::entity root)
    {
        registry.emplace_or_replace<Component>(root);

        if (const auto* hierarchy = registry.try_get<HierarchyComponent>(root))
        {
            for (const entt::entity child : hierarchy->children)
                EmplaceComponentHierarchy<Component>(registry, child);
        }
    }
}

#endif //MANGO_ENTITY_HIERARCHY_H