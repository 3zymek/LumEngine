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

#include "Ecs/ComponentRegistry.hpp"

#include "Ecs/EcsTypes.hpp"
#include "Event/EventBus.hpp"
#include "Core/Limits.hpp"
#include "Ecs/ComponentPool.hpp"

namespace lum::ecs {

    ComponentRegistry::ComponentRegistry() noexcept {

    }
    ComponentRegistry::~ComponentRegistry() {
        destroy_pools();
    }
    ComponentRegistry::ComponentRegistry(ComponentRegistry&& other) {
        if (this == &other) return;
        destroy_pools();
        for (usize i = 0; i < limits::k_MaxComponentTypes; i++) {
            m_ComponentPools[i] = other.m_ComponentPools[i];
            other.m_ComponentPools[i] = nullptr;
        }
    }

    void ComponentRegistry::Initialize(ev::EventBus& bus) {
        m_EventBus = bus;
    }

    void ComponentRegistry::RemoveForEntity(EntityID entityId) {
        for (usize i = 0; i < limits::k_MaxComponentTypes; i++) {
            if (m_ComponentPools[i] != nullptr)
                m_ComponentPools[i]->Remove(entityId);
        }
    }

    SafePtr<ComponentBasePool> ComponentRegistry::GetPool(usize typeId) {
        LUM_ASSERT(typeId < limits::k_MaxComponentTypes, "Component type index out of bounds");
        return m_ComponentPools[typeId];
    }



    void ComponentRegistry::destroy_pools() {
        for (usize i = 0; i < limits::k_MaxComponentTypes; i++) {
            if (m_ComponentPools[i] != nullptr) {
                delete m_ComponentPools[i];
                m_ComponentPools[i] = nullptr;
            }
        }
    }

} // namespace lum::ecs
