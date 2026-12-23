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

namespace lum {

	template<ecs::detail::cComponent tType>
	tType& ManagedEntity::AddComponent(tType component) {
		return m_EntityManager().AddComponent<tType>(GetId(), component);
	}

	template<ecs::detail::cComponent tType>
	tType* ManagedEntity::GetComponent() {
		return m_EntityManager().GetComponent<tType>(GetId());
	}

	template<ecs::detail::cComponent tType>
	ManagedEntity& ManagedEntity::RemoveComponent() {
		m_EntityManager().RemoveComponent<tType>(GetId());
		return *this;
	}

	template<ecs::detail::cComponent tType>
	bool ManagedEntity::HasComponent() {
		return m_EntityManager().HasComponent<tType>(GetId());
	}

	template<ecs::detail::cComponent tType, ecs::detail::cComponent... tRest>
	bool ManagedEntity::HasComponents() {
		return m_EntityManager().HasComponents<tType, tRest...>(GetId());
	}

}