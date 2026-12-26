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

    EntityHandle ECS::CreateEntity() {
        // ECS remains the only public entry point for entity creation.
        return m_EntityRegistry.CreateEntity();
    }
    void ECS::DestroyEntity(EntityHandle entity) {
        // Remove dependent data before returning the handle to the pool.
        m_ComponentRegistry.RemoveForEntity(entity.m_Id);
        m_Hierarchy.RemoveEntity(entity.m_Id);
        m_EntityRegistry.RemoveEntity(entity);
    }

    void ECS::Initialize(ev::EventBus& bus) {
        m_EventBus = bus;
    }

}
