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
#include "Ecs/EcsTypes.hpp"

namespace lum::ev {
    class EventBus;
}

namespace lum::ecs {

    class ComponentRegistry {
    public:

        ComponentRegistry() noexcept;
        ~ComponentRegistry();
        ComponentRegistry(ComponentRegistry&& other);

        /* @brief Binds the registry to the event bus used for component lifecycle events.
        * @param bus Event bus that receives component lifecycle events.
        */
        void Initialize(ev::EventBus& bus);

        /* @brief Adds a component to an entity.
        * @param entityId Target entity ID.
        * @param component Component value to store.
        * @return Reference to the stored component.
        */
        template<detail::cComponent tType>
        tType& AddComponent(EntityID entityId, tType component = {});

        /* @brief Removes a component from an entity.
        * @param entityId Target entity ID.
        */
        template<detail::cComponent tType>
        void RemoveComponent(EntityID entityId);

        /* @brief Returns a component attached to an entity.
        * @param entityId Target entity ID.
        * @return Pointer to the component, or nullptr if it is not present.
        */
        template<detail::cComponent tType>
        tType* GetComponent(EntityID entityId);

        /* @brief Checks whether an entity has a component.
        * @param entityId Target entity ID.
        * @return True if the component is attached to the entity.
        */
        template<detail::cComponent tType>
        bool HasComponent(EntityID entityId);

        /* @brief Removes all components belonging to an entity.
        * @param entityId Target entity ID.
        */
        void RemoveForEntity(EntityID entityId);

        /* @brief Returns component pool of given type index
        * @param typeId Component type index.
        * @returns SafePtr to the component pool.
        */
        SafePtr<ComponentBasePool> GetPool(usize typeId);

        template<detail::cComponent tType>
        detail::ComponentPool<tType>& GetPool();

    private:

        // Per-type component pool
        ComponentBasePool* m_ComponentPools[limits::k_MaxComponentTypes]{};
        SafePtr<ev::EventBus> m_EventBus = nullptr;

        /* @brief Deletes all allocated component pools. */
        void destroy_pools();

        /* @brief Returns the component pool for type tType, creating it if it doesn't exist.
        * @return Reference to the ComponentPool for tType.
        */
    };

} // namespace lum::ecs

#include "Ecs/ComponentRegistry.ipp"
