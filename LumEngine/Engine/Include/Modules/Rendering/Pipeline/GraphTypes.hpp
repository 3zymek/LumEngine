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

#include "Core/CoreTypes.hpp"
#include "Core/Utils/StrongID.hpp"
#include "Core/Utils/Flags.hpp"

namespace lum::render {

    using GraphID = uint32;

    enum class ResourceAccess : bitfield {
        Read = 0U,
        Write
    };
    using ResourceAccessFlags = Flags<ResourceAccess>;

    using GraphImageID = StrongID<struct GraphImageTag, GraphID>;

} // namespace lum::render