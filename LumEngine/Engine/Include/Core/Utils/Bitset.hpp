//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: Defines a fixed-size bitset type with compile-time storage size
//          and basic bit manipulation operations.
//
//=============================================================================//
#pragma once

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Assert.hpp"

namespace lum {

	/* @brief Fixed-size bitset stored as an array of 64-bit unsigned integers.
	* Provides bit manipulation operations for compile-time defined bit counts.
	* @tparam tSize Number of bits stored in the bitset.
	*/
	template<uint32 tSize>
	struct Bitset {

		static_assert(tSize > 0, "Bitset size must be greater than 0");

		/* @brief Internal storage containing packed bits. */
		uint64 m_Bits[ (tSize + 63) / 64 ]{};

		/* @brief Sets a bit at the specified index.
		* @param bit Index of the bit to set.
		* @param val True (1) or False (0)
		*/
		void Set( uint32 bit, bool val ) {
			LUM_ASSERT( bit < tSize, "{} out of range of Bitset<{}>", bit, tSize );
			const uint64 mask = (1ULL << (bit % 64));
			if (val)
				m_Bits[ bit / 64 ] |= mask;
			else
				m_Bits[ bit / 64 ] &= ~mask;
		}

		/* @brief Switches specific bit.
		* @param bit Index of the bit to switch.
		*/
		void Toggle( uint32 bit ) {
			LUM_ASSERT( bit < tSize, "{} out of range of Bitset<{}>", bit, tSize );
			m_Bits[ bit / 64 ] ^= (1ULL << (bit % 64));
		}

		/* @brief Checks whether a bit is set.
		* @param bit Index of the bit to check.
		* @return True if the bit is set, otherwise false.
		*/
		bool Has( uint32 bit ) const {
			LUM_ASSERT( bit < tSize, "{} out of range of Bitset<{}>", bit, tSize );
			return (m_Bits[ bit / 64 ] & (1ULL << (bit % 64))) != 0;
		}

		/* @brief Clears all bits in the bitset. */
		void Clear( ) {
			std::memset( m_Bits, 0, sizeof( m_Bits ) );
		}

	};

} // namespace lum