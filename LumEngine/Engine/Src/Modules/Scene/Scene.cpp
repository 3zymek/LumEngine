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

#include "Scene/Scene.hpp"

namespace lum {

	void Scene::AttachChild(EntityID parent, EntityID child) {
		EntityHierarchy::AttachChild(parent, child);
	}

	void Scene::DetachChild(EntityID child) {

		EntityHierarchy::DetachChild(child);
	}

	Optional<Entity> Scene::GetEntity(EntityID entity) {

		auto it = m_Entities.find(entity);
		return (it != m_Entities.end()) ? it->second : Optional<Entity>::Empty();

	}

	Entity& Scene::CreateEntity() {

		EntityID id = UniqueID<Entity>::Get();
		return m_Entities.emplace(id, Entity(id)).first->second;

	}

	void Scene::DeleteEntity(EntityID entity) {

		auto it = m_Entities.find(entity);
		if (it != m_Entities.end())
			EntityHierarchy::RemoveEntity(entity);
		m_Entities.erase(entity);
		m_EntityMgr.DestroyEntity(entity);

	}

} // namespace lum
