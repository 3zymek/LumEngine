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
#include "Rendering/RenderGraph.hpp"

#include "Rendering/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"

namespace lum::render {

	void RenderGraph::RegisterPass( RenderPassBuilder& builder, IRenderPass& pass ) noexcept {

		GraphPass graphPass{};
		graphPass.m_Pass = pass;

		graphPass.m_Images.reserve( builder.m_RegisteredImages.size( ) );

		for (auto& [graphImage, imageInfo] : builder.m_RegisteredImages) {

			graphImage.m_Image = m_Ctx( ).m_RenderDevice( ).CreateImage( imageInfo );
			m_Images.Append( graphImage, graphImage.m_Id );

			graphPass.m_Images.push_back( graphImage );

		}

		m_Passes.push_front( graphPass );

	}
	void RenderGraph::Execute( ) {

		for (auto& pass : m_Passes) {

			pass.m_Pass( ).Execute( );

		}

	}


} // namespace  lum::render 