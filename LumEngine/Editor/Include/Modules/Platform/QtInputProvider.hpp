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

#include <Qt>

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

		Bitset<LUM_KEYS_COUNT> m_CurrentPressedKeys{};
		Bitset<LUM_KEYS_COUNT> m_LastPressedKeys{};

		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_CurrentPressedButtons{};
		Bitset<LUM_MOUSE_BUTTONS_COUNT> m_LastPressedButtons{};

		static Optional<input::Key> map_qt_key(int32 qtKey, Qt::KeyboardModifiers mods) noexcept;
		static Optional<input::MouseButton> map_qt_button(int32 qtButton) noexcept;

	};


} // namespace lum::editor
