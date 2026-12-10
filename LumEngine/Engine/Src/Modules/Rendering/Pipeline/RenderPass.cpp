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
#include "Core/CoreTypes.hpp"
#include "Core/Utils/Flags.hpp"
#include "Core/Utils/TypeID.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"

namespace lum::render {

	rhi::ImageHandle PassContext::GetColorImage(const GraphImageID id) const {

		m_Declarations.ValidateImage(id, m_PassName, rhi::ImageUse::ColorAttachment, ResourceAccess::Write);
		return m_Images()[static_cast<GraphID>(id)].m_Handle;

	}
	rhi::ImageHandle PassContext::GetDepthStencilImage( const GraphImageID id ) const {

		m_Declarations.ValidateImage( id, m_PassName, rhi::ImageUse::DepthStencilAttachment, ResourceAccess::Write );
		return m_Images( )[ static_cast<GraphID>(id) ].m_Handle;

	}
	rhi::ImageHandle PassContext::GetSampledImage(const GraphImageID id) const {

		m_Declarations.ValidateImage(id, m_PassName, rhi::ImageUse::Sampled, ResourceAccess::Read);
		return m_Images( )[ static_cast<GraphID>(id) ].m_Handle;

	}

	GraphImageID PassBuilder::CreateImage(const GraphImageCreateInfo& info) {

		GraphImageID id(UniqueID<GraphImageID>::Get());

		m_RegisteredImages.push_back({ id, info });

		return id;

	}

	void PassBuilder::DeclareImageAccess(const GraphImageID id, const GraphImageDeclaration& decl) noexcept {

		m_Declarations.DeclareImage(id, decl);

	}

} // namespace lum::render