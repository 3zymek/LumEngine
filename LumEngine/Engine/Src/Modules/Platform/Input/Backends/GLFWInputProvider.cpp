//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: GLFW implementation of the engine input provider interface.
//
//=============================================================================//

#include <glfw3.h>

#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec2.hpp"
#include "Core/Utils/SafeCast.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Platform/Input/Backends/GLFWInputProvider.hpp"
#include "Platform/Input/KeyCodes.hpp"

namespace lum::input {

	//=======================================================//
	// Public
	//=======================================================//

	void GLFWInputProvider::Update() {

		m_LastKeys = m_CurrentKeys;
		m_LastButtons = m_CurrentButtons;

	}

	bool GLFWInputProvider::IsKeyDown(Key key) {

		return glfwGetKey(m_NativeWindow.Ptr(), get_native_key(key)) == GLFW_PRESS;

	}

	bool GLFWInputProvider::IsKeyPressed(Key key) {

		bool pressed = IsKeyDown(key);
		int32 keyCode = ToUnderlyingEnum(key);

		if (pressed && !m_CurrentKeys.Has(keyCode)) {
			m_CurrentKeys.Set(keyCode, true);
			return true;
		}

		if (!pressed)
			m_CurrentKeys.Set(keyCode, false);

		return false;

	}

	bool GLFWInputProvider::IsKeyReleased(Key key) {

		auto keyCode = ToUnderlyingEnum(key);

		if (!m_CurrentKeys.Has(keyCode) &&
			m_LastKeys.Has(keyCode)) {
			return true;
		}

		return false;

	}

	bool GLFWInputProvider::IsMouseDown(MouseButton button) {

		return glfwGetMouseButton(m_NativeWindow.Ptr(), get_native_button(button)) == GLFW_PRESS;

	}

	bool GLFWInputProvider::IsMousePressed(MouseButton button) {

		bool pressed = IsMouseDown(button);
		uint32 buttonCode = ToUnderlyingEnum(button);

		if (pressed && !m_CurrentButtons.Has(buttonCode)) {
			m_CurrentButtons.Set(buttonCode, true);
			return true;
		}

		if (!pressed)
			m_CurrentButtons.Set(buttonCode, false);

		return false;

	}

	bool GLFWInputProvider::IsMouseReleased(input::MouseButton button) {

		auto buttonCode = ToUnderlyingEnum(button);

		if (m_LastButtons.Has(buttonCode) &&
			!m_CurrentButtons.Has(buttonCode)) {
			return true;
		}

		return false;

	}

	Vector2 GLFWInputProvider::GetMousePosition() const {
		float64 x{}, y{};
		glfwGetCursorPos(m_NativeWindow.Ptr(), &x, &y);
		return Vector2(SafeCast<float32>(x), SafeCast<float32>(y));
	}

}