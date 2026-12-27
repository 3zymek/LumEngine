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

#include <type_traits>

#include "Core/CoreTypes.hpp"
#include "Core/CoreDefines.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Core/Utils/HandlePool.hpp"

namespace lum {

	/* @brief Base tag struct for all ECS components.
	* Inherit from this to mark a struct as a valid component.
	*/
	struct LUM_API ComponentBase {};

	// Numeric type of entity id
	using EntityID = uint64;

	// Numeric type of component type id
	using ComponentTypeID = uint64;

	// Handle used for entity identification
	using EntityHandle = BaseHandle<struct EntityTag, uint32>;

	/* @brief Entity Component System namespace.
	*  Provides core ECS primitives including entity management,
	*  component storage and system iteration.
	*/
	namespace ecs {

		/* @brief Internal implementation details for the ECS.
		*  Not intended for direct use outside of the ECS subsystem.
		*/
		namespace detail {

			/* @brief Concept validating a well-formed ECS component type.
			* Requires the type to inherit from lum::Component,
			* be trivially copyable and trivially destructible.
			*/
			template<typename tType>
			concept cComponent = std::is_base_of_v<lum::ComponentBase, tType>;

		} // namespace lum::ecs::detail

		/* @brief Means that entity doesn't exists. */
		inline constexpr EntityID k_NullEntity = MaxValue<EntityID>();

		template<detail::cComponent tType>
		struct EcsTraits;

	} // namespace lum::ecs

} // namespace lum
