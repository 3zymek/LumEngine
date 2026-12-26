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

#include "Core/CoreTypes.hpp"
#include "Core/CoreDefines.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Core/Limits.hpp"

#include "Ecs/EcsTypes.hpp"
#include "Ecs/ComponentPool.hpp"
#include "Ecs/ComponentRegistry.hpp"
#include "Ecs/EntityHierarchy.hpp"
#include "Ecs/EntityRegistry.hpp"

namespace lum {

	namespace ev { class EventBus; }
	class ManagedEntity;
	class Entity;

	namespace ecs {

		class ECS {
		public:

			/* @brief Connects the ECS to the event bus used for component events. */
			void Initialize(ev::EventBus& bus);

			//=========================================================================
			// Entity creation
			//=========================================================================

			/* @brief Creates and registers a new entity. */
			EntityHandle CreateEntity();

			/* @brief Removes an entity, its components, and hierarchy links. */
			void DestroyEntity(EntityHandle entity);

			/* @brief Returns the mutable entity hierarchy owned by this ECS. */
			EntityHierarchy& GetHierarchy() noexcept { return m_Hierarchy; }

			/* @brief Returns the entity hierarchy owned by this ECS. */
			const EntityHierarchy& GetHierarchy() const noexcept { return m_Hierarchy; }

			usize EntitiesCount() const noexcept { return m_EntityRegistry.EntitiesCount(); }

			/* @brief Calls a function for every currently registered entity. */
			template<typename tCallback>
			void ForEachEntity(tCallback&& callback) { m_EntityRegistry.ForEach(static_cast<tCallback&&>(callback)); }

			//=========================================================================
			// Component add
			//=========================================================================

			/* @brief Adds a component of type tType to the given entity.
			* @param entity    Target entity.
			* @param component Component value to store (default constructed if not provided).
			* @return Reference to the newly added component.
			*/
			template<detail::cComponent tType>
			const tType& AddComponent(EntityHandle entity, tType component = {});

			/* @brief Adds a component of type tType to the given entity.
			* @param entityId  Target entity ID.
			* @param component Component value to store (default constructed if not provided).
			* @return Reference to the newly added component.
			*/
			template<detail::cComponent tType>
			const tType& AddComponent(EntityID entityId, tType component = {});

			template<detail::cComponent tType, typename tField>
			void ChangeComponentField(EntityID entityId, tField tType::* field, const tField& value);

			template<detail::cComponent tType, typename tCallback>
			void ChangeComponent(EntityID entityId, tCallback&& callback);

			//=========================================================================
			// Component get
			//=========================================================================

			/* @brief Returns a pointer to the component of type tType on the given entity.
			* @param entity Target entity.
			* @return Pointer to component, or nullptr if not present.
			*/
			template<detail::cComponent tType>
			SafePtr<const tType> GetComponent(EntityHandle entity);

			/* @brief Returns a pointer to the component of type tType on the given entity.
			* @param entityId Target entity ID.
			* @return Pointer to component, or nullptr if not present.
			*/
			template<detail::cComponent tType>
			SafePtr<const tType> GetComponent(EntityID entityId);

			//=========================================================================
			// Component remove
			//=========================================================================

			/* @brief Removes a component of type tType from the given entity.
			* @param entity Target entity.
			*/
			template<detail::cComponent tType>
			void RemoveComponent(EntityHandle entity);

			/* @brief Removes a component of type tType from the given entity.
			* @param entityId Target entity ID.
			*/
			template<detail::cComponent tType>
			void RemoveComponent(EntityID entityId);

			//=========================================================================
			// Component queries
			//=========================================================================

			/* @brief Checks whether the given entity has a component of type tType.
			* @param entity Target entity.
			* @return True if the component exists on the entity.
			*/
			template<detail::cComponent tType>
			bool HasComponent(EntityHandle entity);

			/* @brief Checks whether the given entity has a component of type tType.
			* @param entityId Target entity ID.
			* @return True if the component exists on the entity.
			*/
			template<detail::cComponent tType>
			bool HasComponent(EntityID entityId);

			/* @brief Checks whether the given entity has all specified component types.
			* @param entity Target entity.
			* @return True if all components exist on the entity.
			*/
			template<detail::cComponent tType, detail::cComponent... tRest>
			bool HasComponents(EntityHandle entity);

			/* @brief Checks whether the given entity has all specified component types.
			* @param entityId Target entity ID.
			* @return True if all components exist on the entity.
			*/
			template<detail::cComponent tType, detail::cComponent... tRest>
			bool HasComponents(EntityID entityId);


			//=========================================================================
			// Iteration
			//=========================================================================

			/* @brief Iterates over all entities that have tFirst and all tRest components.
			* Callback receives component references without entity ID.
			* @param callback Callable with signature (tFirst&, tRest&...).
			*/
			template<detail::cComponent tFirst, detail::cComponent... tRest, typename tCallback>
			void Iterate(tCallback&& callback);

			/* @brief Iterates over all entities that have tFirst and all tRest components.
			* Callback receives entity ID followed by component references.
			* @param callback Callable with signature (EntityID, tFirst&, tRest&...).
			*/
			template<detail::cComponent tFirst, detail::cComponent... tRest, typename tCallback>
			void EachWithID(tCallback callback);

			/* @brief Iterates over all component pools that contain the given entity.
			* @param entityId Target entity ID.
			* @param callback Callable with signature [](ComponentBase* base, ecs::ComponentBasePool* pool) -> void.
			*/
			template<typename tCallback>
			void ForEachComponent(EntityHandle entity, tCallback&& callback);

		private:

			// ECS coordinates the complete entity lifecycle. EntityRegistry stores
			// handles only; components and hierarchy links are removed by ECS.

			detail::EntityRegistry m_EntityRegistry{};
			ComponentRegistry m_ComponentRegistry{};
			EntityHierarchy m_Hierarchy{};

			SafePtr<ev::EventBus> m_EventBus = nullptr;

		};

		using EntityComponentSystem = ECS;

	} // namespace ecs

} // namespace lum
#include "Ecs/EntityComponentSystem.ipp"
