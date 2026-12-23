#pragma once

#include "Core/CoreTypes.hpp"
#include "Core/CoreDefines.hpp"

#include <atomic>
#include <concepts>

namespace lum {

	/* @brief Generates a unique numeric ID for a given type.
	* Each instantiation maintains its own atomic counter starting at tNullVal + 1.
	* @tparam tType  Type to generate IDs for.
	* @tparam tNullVal Sentinel null value; the counter starts one above this.
	*/
	template<typename tType, std::integral tIntegral = usize, tIntegral tNullVal = 0>
	struct LUM_API UniqueID {

		/* @brief Returns the next available unique ID.
		* @return Atomically incremented uint32 identifier.
		*/
		static tIntegral Get() {
			return s_Id.fetch_add(1, std::memory_order_relaxed);
		}

	private:

		/* @brief Shared atomic counter for this type instantiation. */
		inline static std::atomic<tIntegral> s_Id = tNullVal;

	};

	/* @brief Generates a unique ID per type.
	* Each distinct type receives a single ID assigned on first call.
	* @tparam tDomain Creates a new counter (starting from 0).
	*/
	template<typename tDomain>
	struct LUM_API TypeRegistryImpl {

		/* @brief Returns the unique ID assigned to tType and current domain.
		* @tparam tType Type to retrieve the ID for.
		* @return uint32 identifier for the given type.
		*/
		template<typename tType>
		static uint32 GetTypeId() {
			static uint32 id = s_Id.fetch_add(1, std::memory_order_relaxed);
			return id;
		}

	private:

		// Counter local to this TypeRegistry domain.
		inline static std::atomic<uint32> s_Id = 0;

	};

	using TypeRegistry = TypeRegistryImpl<struct DefaultDomain>;

} // namespace lum