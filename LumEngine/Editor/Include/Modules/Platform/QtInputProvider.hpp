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

#include <array>
#include <Qt>
#include <QWidget>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Bitset.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Platform/Input/InputProvider.hpp"
#include "Platform/Input/KeyCodes.hpp"
#include "Core/Math/Vec2.hpp"
#include "Core/Utils/Optional.hpp"

namespace lum::editor {

	class QtInputProvider final : public input::IInputProvider, public QObject {
	public:

		bool eventFilter(QObject* watched, QEvent* event) override;

		void Update() override;
		bool IsKeyDown(input::Key key) override;
		bool IsKeyPressed(input::Key key) override;
		bool IsKeyReleased(input::Key key) override;
		bool IsMouseDown(input::MouseButton button) override;
		bool IsMousePressed(input::MouseButton button) override;
		bool IsMouseReleased(input::MouseButton button) override;

		Vector2 GetMousePosition() const override;

		void SetTargetObject(QObject* obj);

	private:

		SafePtr<QObject> m_TargetObject = nullptr;

		static inline constexpr std::array<int32, LUM_KEYS_COUNT> s_KeyMap = {
			Qt::Key_Space,
			Qt::Key_Apostrophe, Qt::Key_Comma, Qt::Key_Minus, Qt::Key_Period, Qt::Key_Slash,
			Qt::Key_0, Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4,
			Qt::Key_5, Qt::Key_6, Qt::Key_7, Qt::Key_8, Qt::Key_9,
			Qt::Key_Semicolon, Qt::Key_Equal,
			Qt::Key_A, Qt::Key_B, Qt::Key_C, Qt::Key_D, Qt::Key_E, Qt::Key_F,
			Qt::Key_G, Qt::Key_H, Qt::Key_I, Qt::Key_J, Qt::Key_K, Qt::Key_L,
			Qt::Key_M, Qt::Key_N, Qt::Key_O, Qt::Key_P, Qt::Key_Q, Qt::Key_R,
			Qt::Key_S, Qt::Key_T, Qt::Key_U, Qt::Key_V, Qt::Key_W, Qt::Key_X,
			Qt::Key_Y, Qt::Key_Z,
			Qt::Key_BracketLeft, Qt::Key_Backslash, Qt::Key_BracketRight,
			Qt::Key_QuoteLeft, // GraveAccent (` / ~)
			Qt::Key_Escape, Qt::Key_Return, Qt::Key_Tab, Qt::Key_Backspace,
			Qt::Key_Insert, Qt::Key_Delete,
			Qt::Key_Right, Qt::Key_Left, Qt::Key_Down, Qt::Key_Up,
			Qt::Key_PageUp, Qt::Key_PageDown, Qt::Key_Home, Qt::Key_End,
			Qt::Key_CapsLock, Qt::Key_NumLock, Qt::Key_Print,
			Qt::Key_F1, Qt::Key_F2, Qt::Key_F3, Qt::Key_F4, Qt::Key_F5, Qt::Key_F6,
			Qt::Key_F7, Qt::Key_F8, Qt::Key_F9, Qt::Key_F10, Qt::Key_F11, Qt::Key_F12,
			Qt::Key_0, Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4,
			Qt::Key_5, Qt::Key_6, Qt::Key_7, Qt::Key_8, Qt::Key_9,
			Qt::Key_Period, Qt::Key_Slash, Qt::Key_Asterisk, Qt::Key_Minus,
			Qt::Key_Plus, Qt::Key_Enter, Qt::Key_Equal,
			Qt::Key_Shift, Qt::Key_Control, Qt::Key_Alt, Qt::Key_Meta, // Left*
			Qt::Key_Shift, Qt::Key_Control, Qt::Key_Alt, Qt::Key_Meta, // Right*
			Qt::Key_Menu
		};

		static inline constexpr std::array<uint32, LUM_MOUSE_BUTTONS_COUNT> s_MouseButtonMap = {
			static_cast<int32>(Qt::LeftButton),
			static_cast<int32>(Qt::RightButton),
			static_cast<int32>(Qt::MiddleButton)
		};

		Bitset<LUM_KEYS_COUNT> m_CurrentPressedKeys{};
		Bitset<LUM_KEYS_COUNT> m_LastPressedKeys{};

		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_CurrentPressedButtons{};
		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_LastPressedButtons{};

		static Optional<input::Key> map_qt_key(int32 qtKey, Qt::KeyboardModifiers mods) noexcept;
		static Optional<input::MouseButton> map_qt_button(int32 qtButton) noexcept;

	};


} // namespace lum::editor