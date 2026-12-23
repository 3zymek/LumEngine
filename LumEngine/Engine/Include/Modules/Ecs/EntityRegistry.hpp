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

        EntityHandle CreateEntity() noexcept;
        void DestroyEntity(EntityHandle entity);

    private:

        HandlePool<EntityHandle, EntityID> m_Entities{ limits::k_MaxEntities };

    };

} // namespace lum::ecs
