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

#include "Ecs/EntityComponentSystem.hpp"

#include "Event/EventBus.hpp"
#include "Event/Events/EntityEvents.hpp"

#include "Core/Utils/Assert.hpp"

namespace lum::ecs {

	//=======================================================//
	// AddComponent
	//=======================================================//

	template<detail::cComponent tType>
	const tType& ECS::AddComponent(EntityHandle entity, tType component) {
		return AddComponent<tType>(entity.m_Id, component);
	}

	template<detail::cComponent tType>
	const tType& ECS::AddComponent(EntityID entityId, tType component) {
		const tType& result = m_ComponentRegistry.AddComponent<tType>(entityId, component);
		m_EventBus().Emit(EComponentAdded<tType>{.m_EntityId = entityId, .m_Component = &result});
		return result;
	}

	template<detail::cComponent tType, typename tField>
	void ECS::ChangeComponentField(EntityID entityId, tField tType::* field, const tField& value) {
		auto* component = m_ComponentRegistry.GetComponent<tType>(entityId);
		if (!component)
			return;
		component->*field = value;
		m_EventBus().Emit(EComponentChanged<tType>{
			.m_EntityId = entityId,
				.m_Component = component
		});
	}

	template<detail::cComponent tType, typename tCallback>
	void ECS::ChangeComponent(EntityID entityId, tCallback&& callback) {
		auto* component = m_ComponentRegistry.GetComponent<tType>(entityId);
		if (!component)
			return;
		callback(*component);
		m_EventBus().Emit(EComponentChanged<tType>{
			.m_EntityId = entityId,
				.m_Component = component
		});
	}

	//=======================================================//
	// GetComponent
	//=======================================================//

	template<detail::cComponent tType>
	SafePtr<const tType> ECS::GetComponent(EntityHandle entity) {
		return GetComponent<tType>(entity.m_Id);
	}

	template<detail::cComponent tType>
	SafePtr<const tType> ECS::GetComponent(EntityID entityId) {
		return m_ComponentRegistry.GetComponent<tType>(entityId);
	}


	//=======================================================//
	// RemoveComponent
	//=======================================================//

	template<detail::cComponent tType>
	void ECS::RemoveComponent(EntityHandle entity) {
		RemoveComponent<tType>(entity.m_Id);
	}

	template<detail::cComponent tType>
	void ECS::RemoveComponent(EntityID entityId) {
		m_ComponentRegistry.RemoveComponent<tType>(entityId);
		m_EventBus().Emit(EComponentRemoved<tType>{.m_EntityId = entityId});
	}


	//=======================================================//
	// HasComponent / HasComponents
	//=======================================================//

	template<detail::cComponent tType>
	bool ECS::HasComponent(EntityHandle entity) {
		return m_ComponentRegistry.HasComponent<tType>(entity.m_Id);
	}

	template<detail::cComponent tType>
	bool ECS::HasComponent(EntityID entityId) {
		return m_ComponentRegistry.HasComponent<tType>(entityId);
	}

	template<detail::cComponent tFirst, detail::cComponent... tRest>
	bool ECS::HasComponents(EntityHandle entity) {
		return (HasComponent<tFirst>(entity.m_Id) && (HasComponent<tRest>(entity.m_Id) && ...));
	}

	template<detail::cComponent tFirst, detail::cComponent... tRest>
	bool ECS::HasComponents(EntityID entityId) {
		return (HasComponent<tFirst>(entityId) && (HasComponent<tRest>(entityId) && ...));
	}


	//=======================================================//
	// Each
	//=======================================================//

	template<detail::cComponent tFirst, detail::cComponent... tRest, typename tCallback>
	void ECS::Iterate(tCallback&& callback) {
		auto& pool = m_ComponentRegistry.GetPool<tFirst>();
		for (auto [id, component] : pool.m_Components.Each()) {
			bool hasAll = true;
			if constexpr (sizeof...(tRest) > 0)
				hasAll = HasComponents<tFirst, tRest...>(id);
			if (hasAll)
				callback(*component, *m_ComponentRegistry.GetComponent<tRest>(id)...);
		}
	}

	template<detail::cComponent tFirst, detail::cComponent... tRest, typename tCallback>
	void ECS::EachWithID(tCallback callback) {
		auto& pool = m_ComponentRegistry.GetPool<tFirst>();
		for (auto [id, component] : pool.m_Components.Each()) {
			bool hasAll = true;
			if constexpr (sizeof...(tRest) > 0)
				hasAll = HasComponents<tFirst, tRest...>(id);
			if (hasAll)
				callback(id, *component, *m_ComponentRegistry.GetComponent<tRest>(id)...);
		}
	}

	template<typename tCallback>
	void ECS::ForEachComponent(EntityHandle entity, tCallback&& callback) {
		if (!m_EntityRegistry.Contains(entity))
			return;
		for (int32 i = 0; i < limits::k_MaxComponentTypes; i++) {
			auto pool = m_ComponentRegistry.GetPool(i);
			if (!pool || !pool().Contains(entity.m_Id))
				continue;
			callback(pool().GetBase(entity.m_Id), pool.Ptr());
		}
	}

} // namespace lum::ecs
