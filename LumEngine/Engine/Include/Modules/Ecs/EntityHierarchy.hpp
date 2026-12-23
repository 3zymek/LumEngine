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

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Ecs/EcsTypes.hpp"

namespace lum::ecs {

    class LUM_API EntityHierarchy {
    public:

        std::unordered_map<EntityID, EntityID> m_Parents{};
        std::unordered_map<EntityID, std::vector<EntityID>> m_Children{};

        void AttachChild(EntityID parent, EntityID child);
        void DetachChild(EntityID child);
        void RemoveEntity(EntityID entity);

    };

} // namespace lum::ecs
