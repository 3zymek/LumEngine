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

#include <vector>

#include "Core/CoreDefines.hpp"
#include "Core/Utils/Assert.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"

namespace lum::render::detail {

    class DebugResourceDeclarations {
    public:

#   ifdef LUM_DEBUG

        std::vector<std::pair<GraphImageID, ResourceAccessFlags>> m_Images;

        void DeclareImage(GraphImageID id, ResourceAccessFlags flags) {
            m_Images.push_back({ id, flags });
        }

        void ValidateImage(GraphImageID id, const StringView passName) const {
            bool hasDeclaration = false;
            for (const auto& [id, usage] : m_Images) {
                hasDeclaration = true;
            }
            LUM_ASSERT(hasDeclaration, "Graph image ({}) not declared to use in {} Pass", id.m_Value, passName);
        }

#   else

        void DeclareImage(GraphResourceID, ImageUsage) {}
        void ValidateImage(GraphResourceID) const {}

#   endif

    };

} // namespace lum::render::detail