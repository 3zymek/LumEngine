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

// Header file impl
#include "Ecs/EntityRegistry.hpp"

#include "Ecs/EcsTypes.hpp"

namespace lum::ecs::detail {

    EntityHandle EntityRegistry::CreateEntity() noexcept {

        return m_Entities.Append({});

    }
    void EntityRegistry::RemoveEntity(EntityHandle entity) {

        if (!m_Entities.Contains(entity))
            return;

        m_Entities.Remove(entity);

    }
    bool EntityRegistry::Contains(EntityHandle entity) const noexcept {
        return m_Entities.Contains(entity);
    }

    usize EntityRegistry::EntitiesCount() const noexcept {
        return m_Entities.DenseSize();
    }

} // namespace lum::ecs::detail
