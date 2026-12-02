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

	GraphImage RenderPassBuilder::CreateImage(const rhi::ImageCreateInfo& info, Flags<ResourceAccess> access) {

		auto id = UniqueID<GraphID>::Get( );

		GraphImage image{};
		image.m_Access = access;
		image.m_Id = id;

		m_RegisteredImages.push_back( { image, info } );

		return image;

	}

	void RenderPassBuilder::SetPassName( const String& name ) {
		m_Name = name;
	}

} // namespace lum::render