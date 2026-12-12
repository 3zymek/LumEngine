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

#include "Core/Math/Vec2.hpp"
#include "Core/Utils/TypeID.hpp"
#include "Event/EventBus.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/DirectedAcyclicGraph.hpp"

namespace lum::render {

	void RenderGraph::Initialize( RendererContext& ctx ) {

		ctx.Assert( );
		m_Ctx = ctx;

		m_Ctx( ).m_EventBus( ).SubscribePermanently<EWindowResized>(
			[ & ]( const EWindowResized& ev ) {

				m_WindowResized = true;
				m_WindowSize = Vector2( ev.m_Width, ev.m_Height );

			}
		);

		GraphImage img{};
		img.m_Handle = m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( );
		m_Images.Append( img, static_cast<GraphID>(k_SwapchainImageId) );

	}

	void RenderGraph::RegisterPass( PassBuilder& builder, IRenderPass& pass ) noexcept {

		GraphPass graphPass{};
		graphPass.m_Pass = pass;
		graphPass.m_Declarations = builder.m_Declarations;

		auto passId = static_cast<GraphPassID>(UniqueID<GraphPassID, GraphID>::Get( ));

		// Create new images
		for (auto& [id, imageInfo] : builder.m_RegisteredImages) {

			if (imageInfo.m_AlignExtentToWindow) {

				auto extent = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
				imageInfo.m_RhiInfo.m_Extent = { extent.m_Width, extent.m_Height, 1 };
				m_ImagesToAlign.push_back( id );
			}

			GraphImage img{};
			img.m_Handle = m_Ctx( ).m_RenderDevice( ).CreateImage( imageInfo.m_RhiInfo );
			img.m_CreateInfo = imageInfo;
			m_Images.Append( img, static_cast<GraphID>(id) );

		}

		// Fill image dependencies
		for (auto& [imageId, decl] : graphPass.m_Declarations.m_Images) {
			if (decl.m_Access == ResourceAccess::Read) {
				m_Images[ imageId.m_Value ].m_Readers.push_back( passId );
			}
			else {
				m_Images[ imageId.m_Value ].m_Writers.push_back( passId );
			}
		}

		PassContext ctx{};
		ctx.m_Declarations = builder.m_Declarations;
		ctx.m_PassName = pass.GetName( );
		ctx.m_Images = m_Images;

		pass.OnResourcesCreated( ctx );

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( ctx.m_CommandBuffer );

		m_Passes.push_front( { passId, graphPass } );

	}

	void RenderGraph::SortAllPasses( ) {

		m_ExecutionOrder = detail::DAG::SortExecutionOrder( m_Images, m_Passes );

		for (auto& i : m_ExecutionOrder) {
			LUM_LOG_INFO( "{}", m_Passes[i ].second.m_Pass().GetName() );
		}

	}

	void RenderGraph::ExecuteAll( ) {

		update_swapchain_image_handle( );

		PassContext ctx{};
		ctx.m_Images = m_Images;

		if (m_WindowResized) {

			auto extent = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );

			for (auto& img : m_ImagesToAlign) {

				auto& slot = m_Images[ static_cast<GraphID>(img) ];
				m_Ctx( ).m_RenderDevice( ).DestroyImage( slot.m_Handle );
				slot.m_CreateInfo.m_RhiInfo.m_Extent = {
					extent.m_Width, extent.m_Height, 1
				};
				slot.m_Handle = m_Ctx( ).m_RenderDevice( ).CreateImage( slot.m_CreateInfo.m_RhiInfo );

			}

		}

		for (auto i : m_ExecutionOrder) {
			auto& pass = m_Passes[ i ].second;

			ctx.m_Declarations = pass.m_Declarations;
			ctx.m_PassName = pass.m_Pass( ).GetName( );

			if (m_WindowResized) {
				pass.m_Pass( ).OnResize( ctx, m_WindowSize.m_X, m_WindowSize.m_Y );
			}

			generate_barriers( ctx );
			pass.m_Pass( ).Execute( ctx );

		}

		/*
		for (auto& [id, pass] : m_Passes) {

			ctx.m_Declarations = pass.m_Declarations;
			ctx.m_PassName = pass.m_Pass( ).GetName( );

			if (m_WindowResized) {
				pass.m_Pass( ).OnResize( ctx, m_WindowSize.m_X, m_WindowSize.m_Y );
			}

			generate_barriers( ctx );
			pass.m_Pass( ).Execute( ctx );

		}*/

		m_WindowResized = false;

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( ctx.m_CommandBuffer );

	}

	void RenderGraph::generate_barriers( PassContext& ctx ) {

		auto& cmdBuff = ctx.m_CommandBuffer;

		for (const auto& [id, imgDecl] : ctx.m_Declarations.m_Images) {

			rhi::cmd::TransitionImage barrier{};
			barrier.m_Image = m_Images[ static_cast<GraphID>(id) ].m_Handle;
			barrier.m_NewUse = imgDecl.m_Use;
			barrier.m_ShaderStages = imgDecl.m_Stages;
			cmdBuff.Push( barrier );

		}

	}

	void RenderGraph::update_swapchain_image_handle( ) noexcept {
		GraphImage img{};
		img.m_Handle = m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( );
		m_Images[ static_cast<GraphID>(k_SwapchainImageId) ] = img;
	}


} // namespace  lum::render 