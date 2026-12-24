/*******************************************************/
/* /                                                 \ */
/*|-------------------|LumEngine|---------------------|*/
/*|            Cross-Platform Game Engine             |*/
/*|===================================================|*/
/*|                    GitHub:                        |*/
/*|       https://github.com/3zymek/LumEngine         |*/
/*|                                                   |*/
/*|        Copyright (c) 2025-present 3zymek          |*/
/*|          Licensed under the MIT License           |*/
/* \                                                 / */
/*******************************************************/
#pragma once

#include <unordered_map>
#include <vector>

#include "Core/CoreTypes.hpp"
#include "Ecs/EcsTypes.hpp"

namespace lum::ecs {

    class EntityHierarchy {
    public:

        /** @brief Maps each child entity ID to its parent entity ID. */
        std::unordered_map<EntityID, EntityID> m_Parents{};
        /** @brief Maps each parent entity ID to its child entity IDs. */
        std::unordered_map<EntityID, std::vector<EntityID>> m_Children{};

        /** @brief Attaches a child to a parent unless this would create a cycle. */
        void AttachChild(EntityID parent, EntityID child);
        /** @brief Detaches an entity from its current parent. */
        void DetachChild(EntityID child);
        /** @brief Removes an entity and all hierarchy references to it. */
        void RemoveEntity(EntityID entity);

    };

} // namespace lum::ecs
