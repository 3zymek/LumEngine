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

#include "Platform/Input/KeyCodes.hpp"
#include "Core/Math/Vec2.hpp"

namespace lum::input {

    /* @brief Abstract interface for platform-specific input handling.
     *  Implemented by platform layers to provide keyboard and mouse input.
     */
    class IInputProvider {
    public:

        virtual ~IInputProvider() = default;

        virtual void Update() {}

        // Checks whether a key is currently pressed.
        virtual bool IsKeyDown(Key key) = 0;

        // Checks whether a key was pressed once.
        virtual bool IsKeyPressed(Key key) = 0;

        // Checks whether a key was released.
        virtual bool IsKeyReleased(Key key) = 0;

        // Checks whether a mouse button is currently pressed.
        virtual bool IsMouseDown(MouseButton button) = 0;

        // Checks whether a mouse button was pressed once.
        virtual bool IsMousePressed(MouseButton button) = 0;

        // Checks whether a mouse button was released.
        virtual bool IsMouseReleased(MouseButton button) = 0;

        // Returns the current mouse position.
        virtual Vector2 GetMousePosition() const = 0;

    };

} // namespace lum::input