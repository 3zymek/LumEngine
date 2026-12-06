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

namespace lum {

	/*
	* @brief Wraps an arithmetic value in a distinct, strongly typed identifier.
	*
	* StrongID prevents identifiers with different tag types from being used
	* interchangeably, even when they share the same underlying arithmetic type.
	* The wrapped value is public and can be read or modified through m_Value.
	* Equality compares the wrapped values of two identifiers of the same type.
	*
	* @tparam tTag Tag type that distinguishes this identifier from other IDs.
	* @tparam tArithmeticType Arithmetic type used to store the identifier value.
	*/
	template<typename tTag, cArithmetic tType>
	class LUM_API StrongID {
	public:

		/* @brief Underlying identifier value. */
		tType m_Value{};

		/*
		* @brief Creates an identifier from its underlying value.
		* @param val Value to store in the identifier.
		*/
		constexpr explicit StrongID(tType val) : m_Value(val) {}

		constexpr explicit StrongID() { *this = Null(); }

		/*
		* @brief Compares two identifiers of the same StrongID type.
		* @param The identifier to compare with this one.
		* @return True when both identifiers contain the same value.
		*/
		constexpr bool operator==( const StrongID oth ) const {
			return m_Value == oth.m_Value;
		}

		static constexpr StrongID Null() noexcept { return StrongID(MaxValue<tType>()); }
		constexpr bool IsValid() noexcept { return m_Value == StrongID<tTag, tType>::Null().m_Value; }

		constexpr explicit operator tType() const {
			return m_Value;
		}

	};



} // namespace lum
