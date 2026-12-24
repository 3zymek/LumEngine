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

#include "Ecs/EcsTypes.hpp"
#include "Core/Utils/HandlePool.hpp"
#include "Core/Limits.hpp"

namespace lum::ecs {

    class EntityRegistry {
    public:

        /** @brief Creates a new entity handle and stores it in the registry. */
        EntityHandle CreateEntity() noexcept;
        /** @brief Removes an entity handle from the registry. */
        void RemoveEntity(EntityHandle entity);
        /** @brief Checks whether an entity handle is currently registered. */
        bool Contains(EntityHandle entity) const noexcept { return m_Entities.Contains(entity); }

        /** @brief Invokes a callback with each registered entity handle and value. */
        template<typename tCallback>
        void ForEach(tCallback&& callback) { for (auto [handle, value] : m_Entities.Iterate()) callback(handle, value); }

    private:

        HandlePool<EntityHandle, EntityID> m_Entities{ limits::k_MaxEntities };

    };

} // namespace lum::ecs
