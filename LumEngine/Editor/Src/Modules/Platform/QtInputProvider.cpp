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
#include "Platform/Input/KeyCodes.hpp"

namespace lum::editor {

	bool QtInputProvider::KeyPressed( input::Key key ) {

		const auto index = static_cast<usize>(key);

		if (key == input::Key::MouseLeft || key == input::Key::MouseRight || key == input::Key::MouseMiddle) {
			const Qt::MouseButtons buttons = QGuiApplication::mouseButtons( );
			const auto qtButton = static_cast<Qt::MouseButton>(s_KeyMap[ index ]);
			return buttons.testFlag( qtButton );
		}

		return k_PressedKeysArray[ index ];
	}

	bool QtInputProvider::KeyPressedOnce( input::Key key ) {
		const auto index = static_cast<size_t>(key);
		if (index >= LUM_MAX_KEY_CODES) {
			return false;
		}

		const bool isDown = KeyPressed( key );
		if (isDown && !k_PressedKeysArray[ index ]) {
			k_PressedKeysArray[ index ] = true;
			return true;
		}

		if (!isDown) {
			k_PressedKeysArray[ index ] = false;
		}

		return false;
	}

	Vector2 QtInputProvider::GetMousePosition( ) const {
		if (m_FocusedWidget != nullptr) {
			const QPointF localPos = m_FocusedWidget( ).mapFromGlobal( QCursor::pos( ) );
			return Vector2{
				static_cast<float>(localPos.x( )),
				static_cast<float>(localPos.y( ))
			};
		}

		const QPointF globalPos = QCursor::pos( );
		return Vector2{
			static_cast<float>(globalPos.x( )),
			static_cast<float>(globalPos.y( ))
		};
	}

	void QtInputProvider::SetFocusedWidget( QWidget* widget ) {
		m_FocusedWidget = widget;
	}

} // namespace lum::editor