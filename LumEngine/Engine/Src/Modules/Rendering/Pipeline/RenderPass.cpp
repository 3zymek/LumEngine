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
#include "Core/CorePch.hpp"

// Header impl file
#include "Rendering/Pipeline/RenderPass.hpp"

#include "Core/CoreDefines.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Core/Utils/Flags.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Utils/TypeID.hpp"

namespace lum::render {

	rhi::ImageHandle ExecutePassContext::GetImage(const GraphImageID id) const {

		m_Declarations.ValidateImage(id, m_PassName);
		return m_Images()[static_cast<GraphID>(id)];

	}

	GraphImageID PassBuilder::CreateImage(const rhi::ImageCreateInfo& info) {

		GraphImageID id(UniqueID<GraphImageID>::Get());

		m_RegisteredImages.push_back({ id, info });

		return id;

	}

	void PassBuilder::DeclareImageAccess(const GraphImageID id, ResourceAccessFlags access) noexcept {

		m_Declarations.DeclareImage(id, access);

	}

} // namespace lum::render