//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: Keyboard input abstraction layer for GLFW
// 
//=============================================================================//
#pragma once

#include "Core/Utils/Assert.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Core/Utils/Flags.hpp"

namespace lum::input {

	/* @brief Unified virtual key codes for keyboard and mouse input handling.
	*
	* Maps platform-independent input layout
	* into a single enum class used by InputSystem and event dispatchers.
	*/
	enum class Key : uint8 {

		Space,
		Apostrophe, Comma, Minus, Period, Slash,
		Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
		Semicolon, Equal,
		A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
		LeftBracket, Backslash, RightBracket,
		GraveAccent, // @brief Backtick / tilde key (` / ~) placed below Escape.

		Escape, Enter, Tab, Backspace, Insert, Delete,
		Right, Left, Down, Up,
		PageUp, PageDown, Home, End,
		CapsLock, NumLock, PrintScreen,

		F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

		// @brief Numeric Keypad (Numpad) keys.
		Kp0, Kp1, Kp2, Kp3, Kp4, Kp5, Kp6, Kp7, Kp8, Kp9,
		KpDecimal, KpDivide, KpMultiply, KpSubtract, KpAdd, KpEnter, KpEqual,

		// @brief Modifier keys. 
		LeftShift, LeftControl, LeftAlt,
		LeftSuper,        // @brief Left Windows key on PC, Command key on macOS, Super key on Linux.
		RightShift, RightControl, RightAlt,
		RightSuper,       // @brief Right Windows key on PC, Command key on macOS, Super key on Linux.
		Menu             // Context menu key usually placed next to Right Control.

	};

#	define LUM_KEYS_COUNT t_EnumCount<lum::input::Key>

	/* @brief Bitmask of active keyboard modifier keys.
	*
	* Combines with bitwise operators (|, &, ^, ~, |=, &=) to represent
	* simultaneous modifier states or chord requirements independently of
	* left/right key indices in Key.
	*/
	enum class KeyModifier : uint8 {
		None	= 0,        /* @brief No modifier keys active. */
		Shift	= 1 << 0,   /* @brief Shift modifier (left or right). */
		Control = 1 << 1,   /* @brief Control modifier (left or right). */
		Alt		= 1 << 2,   /* @brief Alt / Option modifier (left or right). */
		Super	= 1 << 3    /* @brief Windows / Command / Super modifier (left or right). */
	};
	using KeyModifierFlags = Flags<KeyModifier>;
	LUM_ENABLE_ENUM_BITFLAG_OPERATIONS( KeyModifier );

#	define LUM_KEY_MODIFIER_COUNT t_EnumCount<lum::input::KeyModifier>

	// Unified mouse button codes for pointing device input handling.
	enum class MouseButton : uint8 {
		Left,
		Right,
		Middle // Scroll
	};

#	define LUM_MOUSE_BUTTONS_COUNT t_EnumCount<lum::input::MouseButton>

	/* @brief Compile-time assertion ensuring input mapping array size matches Key::MaxCount precisely.
	* @param size Size of the platform-specific key map array (e.g., s_KeyMap.size()).
	*/
#	define LUM_ASSERT_KEY_ARRAY_SIZE( size ) \
		LUM_SASSERT( size == static_cast<uint32>(t_EnumCount<input::Key>) && "Key map array size mismatch!" )

#	define LUM_ASSERT_MOUSE_ARRAY_SIZE(size) \
		LUM_SASSERT( size == static_cast<uint32>(t_EnumCount<input::MouseButton>) && "Mouse buttons map array size mismatch!" )

} // namespace lum::input