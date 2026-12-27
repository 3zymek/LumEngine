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

#include "Core/Utils/SparseSet.hpp"
#include "Core/Limits.hpp"
#include "Ecs/EcsTypes.hpp"

namespace lum::ecs { class ECS; }

namespace lum::ecs {

	/* @brief Type-erased base for all component pools.
	*
	* Allows EntityComponentSystem to store pools of different types
	* in a single array and call Remove without knowing the component type.
	*/
	struct ComponentBasePool {
		virtual bool Contains(EntityID entityId) = 0;      /* @brief Returns true if the entity has this component. */
		virtual void Remove(EntityID entityId) = 0;       /* @brief Removes the component from the entity. */
		virtual SafePtr<const ComponentBase> GetBase(EntityID entityId) = 0;
		virtual StringView GetCategoryName() = 0;
		virtual StringView GetDisplayName() = 0;
		virtual ComponentTypeID GetTypeId() = 0;
		virtual ~ComponentBasePool() = default;
	};

	namespace detail {

		/* @brief Typed component pool backed by a SparseSet.
		*
		* Stores components of type tType indexed by EntityID.
		* Provides O(1) add, remove, lookup and cache-friendly iteration.
		* Each component type has its own pool managed by EntityComponentSystem.
		*
		* @tparam tType Component type. Must satisfy the cComponent concept.
		*/
		template<cComponent tType>
		class ComponentPool : public ComponentBasePool {
		public:

			friend class lum::ecs::ECS;

			/* @brief Adds a component to the given entity.
			* If the entity already has this component, returns the existing one.
			* @param entityId Target entity ID.
			* @param component Component value to store.
			* @return Reference to the stored component.
			*/
			tType& Add(EntityID entityId, tType component) {
				if (!Has(entityId))
					m_Components.Append(component, entityId);
				return m_Components[entityId];
			}

			/* @brief Returns a pointer to the component on the given entity.
			* @param entityId Target entity ID.
			* @return Pointer to component, or nullptr if not present.
			*/
			tType* Get(EntityID entityId) {
				return m_Components.Get(entityId);
			}

			/* @brief Returns a pointer to ComponentBase for reflection and editor tools.
			* @param entityId Target entity ID.
			* @return Pointer to base component, or nullptr if not present.
			*/
			SafePtr<const ComponentBase> GetBase(EntityID entityId) override {
				return m_Components.Get(entityId);
			}

			/* @brief Removes the component from the given entity.
			* @param entityId Target entity ID to remove from the component pool.
			*/
			void Remove(EntityID entityId) override {
				m_Components.Remove(entityId);
				entityId = k_NullEntity;
			}

			/* @brief Virtual check whether the given entity has this component.
			* @param entityId Target entity ID.
			* @return True if the component exists on the entity.
			*/
			bool Contains(EntityID entityId) override {
				return Has(entityId);
			}

			/* @brief Checks whether the given entity has this component.
			* @param entityId Target entity ID.
			* @return True if the component exists on the entity.
			*/
			bool Has(EntityID entityId) {
				return m_Components.Contains(entityId);
			}

			/* @brief Returns unique static type ID for this component type. */
			ComponentTypeID GetTypeId() override {
				return tType::GetTypeId();
			}

			/* @brief Returns category name defined in EcsTraits for editor grouping. */
			StringView GetCategoryName() override {
				return EcsTraits<tType>::s_CategoryName;
			}

			/* @brief Returns display name defined in EcsTraits for UI inspector. */
			StringView GetDisplayName() override {
				return EcsTraits<tType>::s_DisplayName;
			}

		protected:

			SparseSet<EntityID, tType> m_Components{ limits::k_MaxEntities };

		};

	} // namespace detail

} // namespace lum::ecs
