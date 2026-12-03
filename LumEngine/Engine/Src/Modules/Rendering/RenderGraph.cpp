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

	void RenderGraph::Initialize( RendererContext& ctx ) {

		ctx.Assert( );

		m_Ctx = ctx;

	}

	void RenderGraph::RegisterPass( PassBuilder& builder, IRenderPass& pass ) noexcept {

		GraphPass graphPass{};
		graphPass.m_Pass = pass;

		for (auto& [id, imageInfo] : builder.m_RegisteredImages) {

			auto image = m_Ctx( ).m_RenderDevice( ).CreateImage( imageInfo );
			m_Images.Append( image, static_cast<GraphID>(id) );

		}

		m_Passes.push_front( graphPass );

	}
	void RenderGraph::ExecuteAll( ) {

		ExecutePassContext ctx{};
		ctx.m_Images = m_Images;

		for (auto& pass : m_Passes) {

			pass.m_Pass( ).Execute( ctx );

		}

	}


} // namespace  lum::render 