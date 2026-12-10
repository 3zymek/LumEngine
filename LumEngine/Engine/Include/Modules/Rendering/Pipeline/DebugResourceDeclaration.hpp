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

	class ResourceDeclarations {
	public:

#   ifdef LUM_DEBUG

		std::vector<std::pair<GraphImageID, GraphImageDeclaration>> m_Images;

		void DeclareImage(const GraphImageID id, const GraphImageDeclaration& decl) {
			m_Images.push_back({ id, decl });
		}

		void ValidateImage(const GraphImageID id, const StringView passName, const rhi::ImageUse use, const ResourceAccess access) const {
			for (const auto [declaredId, usage] : m_Images) {
				if (id == declaredId) {
					LUM_ASSERT(usage.m_Use == use, "Invalid graph image ({}) use in {} Pass", id.m_Value, passName);
					LUM_ASSERT(usage.m_Access.Has(access), "Invalid graph image ({}) access in {} Pass", id.m_Value, passName);
					return;
				}
			}
			LUM_ASSERT(false, "Graph image ({}) not declared to use in {} Pass", id.m_Value, passName);
		}

#   else

		void DeclareImage(GraphResourceID, ImageUsage) {}
		void ValidateImage(GraphResourceID) const {}

#   endif

	};

} // namespace lum::render::detail