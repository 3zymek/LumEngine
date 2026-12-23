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

#include "Ecs/EntityHierarchy.hpp"

namespace lum::ecs {

    void EntityHierarchy::AttachChild(EntityID parent, EntityID child) {
        if (parent == child || m_Parents.contains(child)) return;

        EntityID current = parent;
        while (m_Parents.contains(current)) {
            current = m_Parents[current];
            if (current == child) return;
        }

        m_Parents[child] = parent;
        m_Children[parent].push_back(child);
    }

    void EntityHierarchy::DetachChild(EntityID child) {
        if (!m_Parents.contains(child)) return;

        EntityID parent = m_Parents[child];
        m_Parents.erase(child);

        auto& children = m_Children[parent];
        children.erase(std::remove(children.begin(), children.end(), child), children.end());
        if (children.empty()) m_Children.erase(parent);
    }

    void EntityHierarchy::RemoveEntity(EntityID entity) {
        auto children = m_Children.find(entity);
        if (children != m_Children.end()) {
            for (EntityID child : children->second)
                RemoveEntity(child);
            m_Children.erase(entity);
        }
        DetachChild(entity);
    }

} // namespace lum::ecs
