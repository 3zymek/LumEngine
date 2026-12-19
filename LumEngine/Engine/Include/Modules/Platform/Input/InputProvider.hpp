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

        virtual ~IInputProvider( ) = default;

        /* @brief Checks whether a key is currently pressed. */
        virtual bool KeyPressed( Key key ) = 0;

        /* @brief Checks whether a key was pressed once. */
        virtual bool KeyPressedOnce( Key key ) = 0;

        /* @brief Returns the current mouse position. */
        virtual Vector2 GetMousePosition( ) const = 0;

    };

} // namespace lum::input