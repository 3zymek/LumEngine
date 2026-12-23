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

namespace lum::ecs {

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
