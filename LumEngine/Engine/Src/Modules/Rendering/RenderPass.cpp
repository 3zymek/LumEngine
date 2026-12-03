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
#include "Rendering/RenderPass.hpp"

#include "Rendering/RenderGraph.hpp"
#include "Core/Utils/Flags.hpp"
#include "Core/CoreTypes.hpp"

namespace lum::render {

	rhi::ImageHandle ExecutePassContext::GetImage( const GraphImageID id ) const {

		// Add assert for declared used images

		return m_Images()[ static_cast<GraphID>(id) ];

	}

	GraphImageID PassBuilder::CreateImage( const rhi::ImageCreateInfo& info, Flags<ResourceAccess> access ) {

		GraphImageID id( UniqueID<GraphImageID>::Get( ) );

		m_RegisteredImages.push_back( { id, info } );

		return id;

	}

	void PassBuilder::SetPassName( const String& name ) {
		m_Name = name;
	}

} // namespace lum::render