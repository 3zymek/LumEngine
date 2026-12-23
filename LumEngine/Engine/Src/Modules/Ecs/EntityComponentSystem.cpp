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

#include "Ecs/EntityComponentSystem.hpp"
#include "Ecs/EntityHierarchy.hpp"

#include <algorithm>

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


    EntityComponentSystem::EntityComponentSystem() {
        initialize_pools();
    }
    EntityComponentSystem::~EntityComponentSystem() {
        destroy_pools();
    }

    EntityComponentSystem::EntityComponentSystem(EntityComponentSystem&& other) noexcept {
        for (int32 i = 0; i < limits::k_MaxComponentTypes; i++) {
            m_ComponentPools[i] = other.m_ComponentPools[i];
            other.m_ComponentPools[i] = nullptr;
        }
        m_EventBus = other.m_EventBus;
        other.m_EventBus = nullptr;
    }


    void EntityComponentSystem::Initialize(ev::EventBus& bus) {
        m_EventBus = bus;
    }

    ManagedEntity EntityComponentSystem::CreateEntity() {
        return ManagedEntity{ this };
    }

    void EntityComponentSystem::DestroyEntity(EntityID& entityID) {

        for (EntityID i = 0; i < limits::k_MaxComponentTypes; i++) {
            if (m_ComponentPools[i] != nullptr)
                m_ComponentPools[i]->Remove(entityID);

        }
    }

    void EntityComponentSystem::DestroyEntity(Entity& entity) {
        for (EntityID i = 0; i < limits::k_MaxComponentTypes; i++) {

            if (m_ComponentPools[i] != nullptr)
                m_ComponentPools[i]->Remove(entity.m_Id);

        }
    }



    //=======================================================//
    // Private
    //=======================================================//

    void EntityComponentSystem::initialize_pools() {
        for (int32 i = 0; i < limits::k_MaxComponentTypes; i++) {
            m_ComponentPools[i] = nullptr;
        }
    }

    void EntityComponentSystem::destroy_pools() {
        for (int32 i = 0; i < limits::k_MaxComponentTypes; i++) {
            if (m_ComponentPools[i] != nullptr) {
                delete m_ComponentPools[i];
                m_ComponentPools[i] = nullptr;
            }
        }
    }

}
