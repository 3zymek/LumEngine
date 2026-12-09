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

	rhi::ImageHandle PassContext::GetImageForColorAttachment( const GraphImageID id ) const {

		return get_image( id );

	}
	rhi::ImageHandle PassContext::GetImageForSampling( const GraphImageID id ) const {

		m_Declarations.ValidateImage( id, m_PassName );

		auto imageSlot = m_Images( )[ static_cast<GraphID>(id) ];

		auto& createInfo = imageSlot.m_CreateInfo.m_RhiInfo;
		// ADD ASSERT FOR m_Use AND m_Access



		return imageSlot.m_Handle;

	}

	rhi::ImageHandle PassContext::get_image( const GraphImageID id ) const {

		m_Declarations.ValidateImage( id, m_PassName );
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