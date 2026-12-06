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
#include "Rendering/Pipeline/RenderGraph.hpp"

#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Event/EventBus.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"

namespace lum::render {

	void RenderGraph::Initialize( RendererContext& ctx ) {

		ctx.Assert( );

		m_Ctx = ctx;

		m_Ctx( ).m_EventBus( ).SubscribePermanently<EWindowResized>(
			[ & ]( const EWindowResized& ev ) {

				for (auto& pass : m_Passes) {
					pass.m_Pass( ).OnResize( ev.m_Width, ev.m_Height );
				}

			}
		);

		m_Images.Append( m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( ), static_cast<GraphID>(k_SwapchainImageId) );

	}

	void RenderGraph::RegisterPass( PassBuilder& builder, IRenderPass& pass ) noexcept {

		GraphPass graphPass{};
		graphPass.m_Pass = pass;
		graphPass.m_Declarations = builder.m_Declarations;

		for (auto& [id, imageInfo] : builder.m_RegisteredImages) {

			auto image = m_Ctx( ).m_RenderDevice( ).CreateImage( imageInfo );
			m_Images.Append( image, static_cast<GraphID>(id) );

		}

		m_Passes.push_front( graphPass );

	}
	void RenderGraph::ExecuteAll( ) {

		update_swapchain_image_handle( );

		ExecutePassContext ctx{};
		ctx.m_Images = m_Images;

		for (auto& pass : m_Passes) {

			ctx.m_Declarations = pass.m_Declarations;
			ctx.m_PassName = pass.m_Pass( ).GetName( );

			generate_barriers( ctx );
			pass.m_Pass( ).Execute( ctx );

		}

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( ctx.m_CommandBuffer );

	}

	void RenderGraph::generate_barriers( ExecutePassContext& ctx ) {

		auto& cmdBuff = ctx.m_CommandBuffer;

		for (const auto& [id, imgDecl] : ctx.m_Declarations.m_Images) {

			rhi::cmd::TransitionImage barrier{};
			barrier.m_Image = m_Images[ static_cast<GraphID>(id) ];
			barrier.m_NewUse = imgDecl.m_Use;
			barrier.m_ShaderStages = imgDecl.m_Stages;
			cmdBuff.Push( barrier );

		}

	}

	void RenderGraph::update_swapchain_image_handle( ) noexcept {
		m_Images[ static_cast<GraphID>(k_SwapchainImageId) ] = m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( );
	}


} // namespace  lum::render 