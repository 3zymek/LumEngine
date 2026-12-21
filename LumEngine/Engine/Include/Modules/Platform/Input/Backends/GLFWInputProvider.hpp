//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: GLFW implementation of the engine input provider interface.
//
//=============================================================================//
#pragma once

#include <glfw3.h>
#include <array>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Platform/Input/InputProvider.hpp"
#include "Platform/Input/KeyCodes.hpp"
#include "Core/Math/Vec2.hpp"
#include "Core/Utils/Bitset.hpp"

namespace lum::input {

	/* @brief GLFW-backed implementation of IInputProvider.
	*
	* Handles platform-specific key and mouse state queries by mapping
	* internal engine Key enum values to GLFW key codes.
	*/
	class GLFWInputProvider final : public IInputProvider {
	public:

		GLFWInputProvider(GLFWwindow& window) : m_NativeWindow(window) {}

		void Update() override;
		bool IsKeyDown(Key key) override;
		bool IsKeyPressed(Key key) override;
		bool IsKeyReleased(Key key) override;
		bool IsMouseDown(MouseButton button) override;
		bool IsMousePressed(MouseButton button) override;
		bool IsMouseReleased(MouseButton button) override;
		Vector2 GetMousePosition() const override;

	private:

		SafePtr<GLFWwindow> m_NativeWindow = nullptr;

		/* @brief Internal lookup table mapping Key enum values to GLFW key codes.
		*
		* Indexed directly via static_cast<uint32>(Key::...); order must match
		* the Key enum layout precisely.
		*/
		static inline constexpr std::array<int32, LUM_KEYS_COUNT> s_KeyMap = {
			GLFW_KEY_SPACE,
			GLFW_KEY_APOSTROPHE, GLFW_KEY_COMMA, GLFW_KEY_MINUS, GLFW_KEY_PERIOD, GLFW_KEY_SLASH,
			GLFW_KEY_0, GLFW_KEY_1, GLFW_KEY_2, GLFW_KEY_3, GLFW_KEY_4,
			GLFW_KEY_5, GLFW_KEY_6, GLFW_KEY_7, GLFW_KEY_8, GLFW_KEY_9,
			GLFW_KEY_SEMICOLON, GLFW_KEY_EQUAL,
			GLFW_KEY_A, GLFW_KEY_B, GLFW_KEY_C, GLFW_KEY_D, GLFW_KEY_E, GLFW_KEY_F,
			GLFW_KEY_G, GLFW_KEY_H, GLFW_KEY_I, GLFW_KEY_J, GLFW_KEY_K, GLFW_KEY_L,
			GLFW_KEY_M, GLFW_KEY_N, GLFW_KEY_O, GLFW_KEY_P, GLFW_KEY_Q, GLFW_KEY_R,
			GLFW_KEY_S, GLFW_KEY_T, GLFW_KEY_U, GLFW_KEY_V, GLFW_KEY_W, GLFW_KEY_X,
			GLFW_KEY_Y, GLFW_KEY_Z,
			GLFW_KEY_LEFT_BRACKET, GLFW_KEY_BACKSLASH, GLFW_KEY_RIGHT_BRACKET, GLFW_KEY_GRAVE_ACCENT,
			GLFW_KEY_ESCAPE, GLFW_KEY_ENTER, GLFW_KEY_TAB, GLFW_KEY_BACKSPACE,
			GLFW_KEY_INSERT, GLFW_KEY_DELETE,
			GLFW_KEY_RIGHT, GLFW_KEY_LEFT, GLFW_KEY_DOWN, GLFW_KEY_UP,
			GLFW_KEY_PAGE_UP, GLFW_KEY_PAGE_DOWN, GLFW_KEY_HOME, GLFW_KEY_END,
			GLFW_KEY_CAPS_LOCK, GLFW_KEY_NUM_LOCK, GLFW_KEY_PRINT_SCREEN,
			GLFW_KEY_F1, GLFW_KEY_F2, GLFW_KEY_F3, GLFW_KEY_F4, GLFW_KEY_F5, GLFW_KEY_F6,
			GLFW_KEY_F7, GLFW_KEY_F8, GLFW_KEY_F9, GLFW_KEY_F10, GLFW_KEY_F11, GLFW_KEY_F12,
			GLFW_KEY_KP_0, GLFW_KEY_KP_1, GLFW_KEY_KP_2, GLFW_KEY_KP_3, GLFW_KEY_KP_4,
			GLFW_KEY_KP_5, GLFW_KEY_KP_6, GLFW_KEY_KP_7, GLFW_KEY_KP_8, GLFW_KEY_KP_9,
			GLFW_KEY_KP_DECIMAL, GLFW_KEY_KP_DIVIDE, GLFW_KEY_KP_MULTIPLY, GLFW_KEY_KP_SUBTRACT,
			GLFW_KEY_KP_ADD, GLFW_KEY_KP_ENTER, GLFW_KEY_KP_EQUAL,
			GLFW_KEY_LEFT_SHIFT, GLFW_KEY_LEFT_CONTROL, GLFW_KEY_LEFT_ALT, GLFW_KEY_LEFT_SUPER,
			GLFW_KEY_RIGHT_SHIFT, GLFW_KEY_RIGHT_CONTROL, GLFW_KEY_RIGHT_ALT, GLFW_KEY_RIGHT_SUPER,
			GLFW_KEY_MENU
		};
		LUM_ASSERT_KEY_ARRAY_SIZE(s_KeyMap.size());

		static inline constexpr std::array<int32, LUM_MOUSE_BUTTONS_COUNT> s_MouseButtonMap = {
			GLFW_MOUSE_BUTTON_LEFT,
			GLFW_MOUSE_BUTTON_RIGHT,
			GLFW_MOUSE_BUTTON_MIDDLE
		};
		LUM_ASSERT_MOUSE_ARRAY_SIZE(s_MouseButtonMap.size());

		Bitset<LUM_KEYS_COUNT> m_CurrentKeys{};
		Bitset<LUM_KEYS_COUNT> m_LastKeys{};
		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_CurrentButtons{};
		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_LastButtons{};

		inline uint32 get_native_key(Key key) {
			return s_KeyMap[static_cast<uint32>(key)];
		}

		inline uint32 get_native_button(MouseButton button) {
			return s_KeyMap[static_cast<uint32>(button)];
		}

	};

} // namespace lum::input