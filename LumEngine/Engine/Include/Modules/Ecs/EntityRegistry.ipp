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

namespace lum::ecs::detail {

    template<typename tCallback>
    void EntityRegistry::ForEach(tCallback&& callback) {
        for (auto [handle, value] : m_Entities.Iterate()) {
            callback(handle, value);
        }
    }

} // namespace lum::ecs::detail
