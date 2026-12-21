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

// Header file impl
#include "Platform/QtInputProvider.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Platform/Input/KeyCodes.hpp"
#include "Core/Math/Vec2.hpp"
#include "Core/Utils/Optional.hpp"

namespace lum::editor {

	bool QtInputProvider::eventFilter(QObject* watched, QEvent* event) {

		if (watched != m_TargetObject.Ptr()) return false;

		if (event->type() == QEvent::KeyPress) {

			auto* keyEvent = static_cast<QKeyEvent*>(event);
			auto nativeKey = map_qt_key(keyEvent->key(), keyEvent->modifiers());
			if (!nativeKey)
				return false;
			m_CurrentPressedKeys.Set(ToUnderlyingEnum(nativeKey.Value()), true);

		}
		else if (event->type() == QEvent::KeyRelease) {

			auto* keyEvent = static_cast<QKeyEvent*>(event);
			auto nativeKey = map_qt_key(keyEvent->key(), keyEvent->modifiers());
			if (!nativeKey) {
				return false;
			}
			m_CurrentPressedKeys.Set(ToUnderlyingEnum(nativeKey.Value()), false);

		}
		else if (event->type() == QEvent::MouseButtonPress) {

			auto* mouseEvent = static_cast<QMouseEvent*>(event);
			auto nativeButton = map_qt_button(mouseEvent->button());
			if (!nativeButton)
				return false;
			m_CurrentPressedButtons.Set(ToUnderlyingEnum(nativeButton.Value()), true);

		}
		else if (event->type() == QEvent::MouseButtonRelease) {

			auto* mouseEvent = static_cast<QMouseEvent*>(event);
			auto nativeButton = map_qt_button(mouseEvent->button());
			if (!nativeButton)
				return false;
			m_CurrentPressedButtons.Set(ToUnderlyingEnum(nativeButton.Value()), false);

		}

		return false;

	}

	void QtInputProvider::Update() {
		m_LastPressedKeys = m_CurrentPressedKeys;
		m_LastPressedButtons = m_CurrentPressedButtons;
	}

	bool QtInputProvider::IsKeyDown(input::Key key) {

		return m_CurrentPressedKeys.Has(ToUnderlyingEnum(key));

	}

	bool QtInputProvider::IsKeyPressed(input::Key key) {

		uint32 keyCode = ToUnderlyingEnum(key);

		if (m_CurrentPressedKeys.Has(keyCode) &&
			!m_LastPressedKeys.Has(keyCode)) {
			return true;
		}

		return false;

	}

	bool QtInputProvider::IsKeyReleased(input::Key key) {

		auto keyCode = ToUnderlyingEnum(key);

		if (m_LastPressedKeys.Has(keyCode) &&
			!m_CurrentPressedKeys.Has(keyCode)) {
			return true;
		}

		return false;

	}

	bool QtInputProvider::IsMouseDown(input::MouseButton button) {

		return m_CurrentPressedButtons.Has(ToUnderlyingEnum(button));

	}

	bool QtInputProvider::IsMousePressed(input::MouseButton button) {

		uint32 buttonCode = ToUnderlyingEnum(button);

		if (m_CurrentPressedButtons.Has(buttonCode) &&
			!m_LastPressedButtons.Has(buttonCode)) {
			return true;
		}

		return false;

	}

	bool QtInputProvider::IsMouseReleased(input::MouseButton button) {

		auto buttonCode = ToUnderlyingEnum(button);

		if (m_LastPressedButtons.Has(buttonCode) &&
			!m_CurrentPressedButtons.Has(buttonCode)) {
			return true;
		}

		return false;

	}

	Vector2 QtInputProvider::GetMousePosition() const {

		const QPoint globalPos = QCursor::pos();

		if (auto* widget = qobject_cast<QWidget*>(m_TargetObject.Ptr())) {
			const QPoint localPos = widget->mapFromGlobal(globalPos);
			return {
				static_cast<float>(localPos.x()),
				static_cast<float>(localPos.y())
			};
		}

		if (auto* window = qobject_cast<QWindow*>(m_TargetObject.Ptr())) {
			const QPoint localPos = window->mapFromGlobal(globalPos);
			return {
				static_cast<float>(localPos.x()),
				static_cast<float>(localPos.y())
			};
		}

		return {
			static_cast<float>(globalPos.x()),
			static_cast<float>(globalPos.y())
		};

	}

	void QtInputProvider::SetTargetObject(QObject* obj) {
		m_TargetObject = obj;
	}

	Optional<input::Key> QtInputProvider::map_qt_key(int32 qtKey, Qt::KeyboardModifiers mods) noexcept {
		const bool keypad = mods.testFlag(Qt::KeypadModifier);

		using Key = input::Key;

		switch (qtKey) {
		case Qt::Key_Space:         return Key::Space;
		case Qt::Key_Apostrophe:    return Key::Apostrophe;
		case Qt::Key_Comma:         return Key::Comma;
		case Qt::Key_Minus:         return keypad ? Key::KpSubtract : Key::Minus;
		case Qt::Key_Period:        return keypad ? Key::KpDecimal : Key::Period;
		case Qt::Key_Slash:         return keypad ? Key::KpDivide : Key::Slash;

		case Qt::Key_0:             return keypad ? Key::Kp0 : Key::Num0;
		case Qt::Key_1:             return keypad ? Key::Kp1 : Key::Num1;
		case Qt::Key_2:             return keypad ? Key::Kp2 : Key::Num2;
		case Qt::Key_3:             return keypad ? Key::Kp3 : Key::Num3;
		case Qt::Key_4:             return keypad ? Key::Kp4 : Key::Num4;
		case Qt::Key_5:             return keypad ? Key::Kp5 : Key::Num5;
		case Qt::Key_6:             return keypad ? Key::Kp6 : Key::Num6;
		case Qt::Key_7:             return keypad ? Key::Kp7 : Key::Num7;
		case Qt::Key_8:             return keypad ? Key::Kp8 : Key::Num8;
		case Qt::Key_9:             return keypad ? Key::Kp9 : Key::Num9;

		case Qt::Key_Semicolon:     return Key::Semicolon;
		case Qt::Key_Equal:         return keypad ? Key::KpEqual : Key::Equal;

		case Qt::Key_A:             return Key::A;
		case Qt::Key_B:             return Key::B;
		case Qt::Key_C:             return Key::C;
		case Qt::Key_D:             return Key::D;
		case Qt::Key_E:             return Key::E;
		case Qt::Key_F:             return Key::F;
		case Qt::Key_G:             return Key::G;
		case Qt::Key_H:             return Key::H;
		case Qt::Key_I:             return Key::I;
		case Qt::Key_J:             return Key::J;
		case Qt::Key_K:             return Key::K;
		case Qt::Key_L:             return Key::L;
		case Qt::Key_M:             return Key::M;
		case Qt::Key_N:             return Key::N;
		case Qt::Key_O:             return Key::O;
		case Qt::Key_P:             return Key::P;
		case Qt::Key_Q:             return Key::Q;
		case Qt::Key_R:             return Key::R;
		case Qt::Key_S:             return Key::S;
		case Qt::Key_T:             return Key::T;
		case Qt::Key_U:             return Key::U;
		case Qt::Key_V:             return Key::V;
		case Qt::Key_W:             return Key::W;
		case Qt::Key_X:             return Key::X;
		case Qt::Key_Y:             return Key::Y;
		case Qt::Key_Z:             return Key::Z;

		case Qt::Key_BracketLeft:   return Key::LeftBracket;
		case Qt::Key_Backslash:     return Key::Backslash;
		case Qt::Key_BracketRight:  return Key::RightBracket;
		case Qt::Key_QuoteLeft:     return Key::GraveAccent;

		case Qt::Key_Escape:        return Key::Escape;
		case Qt::Key_Return:        return Key::Enter;
		case Qt::Key_Enter:         return Key::KpEnter;
		case Qt::Key_Tab:           return Key::Tab;
		case Qt::Key_Backspace:     return Key::Backspace;
		case Qt::Key_Insert:        return Key::Insert;
		case Qt::Key_Delete:        return Key::Delete;

		case Qt::Key_Right:         return Key::Right;
		case Qt::Key_Left:          return Key::Left;
		case Qt::Key_Down:          return Key::Down;
		case Qt::Key_Up:            return Key::Up;

		case Qt::Key_PageUp:        return Key::PageUp;
		case Qt::Key_PageDown:      return Key::PageDown;
		case Qt::Key_Home:          return Key::Home;
		case Qt::Key_End:           return Key::End;

		case Qt::Key_CapsLock:      return Key::CapsLock;
		case Qt::Key_NumLock:       return Key::NumLock;
		case Qt::Key_Print:         return Key::PrintScreen;

		case Qt::Key_F1:            return Key::F1;
		case Qt::Key_F2:            return Key::F2;
		case Qt::Key_F3:            return Key::F3;
		case Qt::Key_F4:            return Key::F4;
		case Qt::Key_F5:            return Key::F5;
		case Qt::Key_F6:            return Key::F6;
		case Qt::Key_F7:            return Key::F7;
		case Qt::Key_F8:            return Key::F8;
		case Qt::Key_F9:            return Key::F9;
		case Qt::Key_F10:           return Key::F10;
		case Qt::Key_F11:           return Key::F11;
		case Qt::Key_F12:           return Key::F12;

		case Qt::Key_Asterisk:      return Key::KpMultiply;
		case Qt::Key_Plus:          return Key::KpAdd;

		case Qt::Key_Shift:         return Key::LeftShift;
		case Qt::Key_Control:       return Key::LeftControl;
		case Qt::Key_Alt:           return Key::LeftAlt;
		case Qt::Key_Meta:          return Key::LeftSuper;
		case Qt::Key_Menu:          return Key::Menu;

		default:                    return Optional<input::Key>::Empty();
		}
	}

	Optional<input::MouseButton> QtInputProvider::map_qt_button(int32 qtButton) noexcept {
		switch (qtButton) {
		case static_cast<int32>(Qt::LeftButton):   return input::MouseButton::Left;
		case static_cast<int32>(Qt::RightButton):  return input::MouseButton::Right;
		case static_cast<int32>(Qt::MiddleButton): return input::MouseButton::Middle;
		default:                                   return Optional<input::MouseButton>::Empty();
		}
	}

} // namespace lum::editor