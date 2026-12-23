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

#include "Core/Limits.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Ecs/ComponentPool.hpp"

namespace lum::ev {
    class EventBus;
}

namespace lum::ecs {

    class ComponentRegistry {
    public:

        ComponentRegistry() noexcept;
        ~ComponentRegistry();
        ComponentRegistry(ComponentRegistry&& other);

        void Initialize(ev::EventBus& bus);

    private:

        // Per-type component pool
        ComponentBasePool* m_ComponentPools[limits::k_MaxComponentTypes]{};

        SafePtr<ev::EventBus> m_EventBus = nullptr;

        /* @brief Deletes all allocated component pools. */
        void destroy_pools();

    };

} // namespace lum::ecs