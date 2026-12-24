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
#include "Core/Utils/TypeID.hpp"
#include "Core/Utils/Assert.hpp"
#include "Event/EventBus.hpp"
#include "Event/Events/EntityEvents.hpp"

namespace lum::ecs {

    using ComponentTypeRegistry = TypeRegistryImpl<struct ComponentDomain>;

    template<detail::cComponent tType>
    detail::ComponentPool<tType>& ComponentRegistry::GetPool() {
        auto typeId = ComponentTypeRegistry::template GetTypeId<tType>();
        LUM_ASSERT(typeId < limits::k_MaxComponentTypes, "Component type ID overflow");
        if (m_ComponentPools[typeId] == nullptr)
            m_ComponentPools[typeId] = new detail::ComponentPool<tType>;
        return *static_cast<detail::ComponentPool<tType>*>(m_ComponentPools[typeId]);
    }

    template<detail::cComponent tType>
    tType& ComponentRegistry::AddComponent(EntityID entityId, tType component) {
        tType& result = GetPool<tType>().Add(entityId, component);
        m_EventBus().Emit(EComponentAdded<tType>{.m_Id = entityId, .m_Component = &result});
        return result;
    }

    template<detail::cComponent tType>
    void ComponentRegistry::RemoveComponent(EntityID entityId) {
        GetPool<tType>().Remove(entityId);
        m_EventBus().Emit(EComponentRemoved<tType>{.m_Id = entityId});
    }

    template<detail::cComponent tType>
    tType* ComponentRegistry::GetComponent(EntityID entityId) {
        return GetPool<tType>().Get(entityId);
    }

    template<detail::cComponent tType>
    bool ComponentRegistry::HasComponent(EntityID entityId) {
        return GetPool<tType>().Has(entityId);
    }

} // namespace lum::ecs
