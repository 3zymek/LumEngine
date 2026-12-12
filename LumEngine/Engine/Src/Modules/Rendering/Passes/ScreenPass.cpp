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

#include "Core/Utils/ResourceLoader.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderGraph.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rendering/VertexLayoutConfig.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandDescriptors.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"
#include <Core/CoreTypes.hpp>

namespace lum::render {

	void ScreenPass::Setup( const PassSetupInfo& info, PassBuilder& builder ) {

		SetName( "Screen" );

		info.m_RenderContext( ).Assert( );
		m_Ctx = info.m_RenderContext;

		{ // Swapchain output

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Write;
			decl.m_Use = rhi::ImageUse::ColorAttachment;
			builder.DeclareImageAccess( k_SwapchainImageId, decl );

		}
		{ // Geometry input (DEBUG)

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Read;
			decl.m_Stages = rhi::ShaderStageFlag::Fragment;
			decl.m_Use = rhi::ImageUse::Sampled;
			builder.DeclareImageAccess( m_OutputImage, decl );

		}

		create_main_pipeline( );
		setup_resources( );

	}

	void ScreenPass::Execute( PassContext& ctx ) {

		auto& cmdBuff = ctx.GetCommandBuffer( );

		rhi::RenderingAttachment swapchainAttachment{};
		swapchainAttachment.m_Image = ctx.GetColorImage( k_SwapchainImageId );
		swapchainAttachment.m_StoreOp = rhi::StoreOp::Store;
		swapchainAttachment.m_LoadOp = rhi::LoadOp::Clear;
		swapchainAttachment.m_ClearValue = swapchainAttachment.m_ClearValue.Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

		rhi::cmd::BeginRendering beginRendering{};
		beginRendering.m_RenderArea = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		beginRendering.m_ColorAttachments.PushBack( swapchainAttachment );
		beginRendering.m_LayerCount = 1;

		cmdBuff.Push( beginRendering );

		rhi::cmd::BindGraphicsPipeline bindPip{
			.m_Handle = m_Pipeline
		};
		cmdBuff.Push( bindPip );

		rhi::cmd::BindVertexBuffers bindVbo{};
		bindVbo.m_BufferHandles.PushBack( m_VertexBuffer );
		cmdBuff.Push( bindVbo );

		rhi::cmd::BindElementBuffer bindEbo{
			.m_BufferHandle = m_ElementBuffer
		};
		cmdBuff.Push( bindEbo );

		rhi::cmd::SetScissors setScissors{};
		rhi::cmd::SetViewport setViewport{};
		cmdBuff.Push( setScissors );
		cmdBuff.Push( setViewport );

		rhi::cmd::BindResourceSet bindSet{
			.m_SetHandle = m_ResourceSet
		};
		cmdBuff.Push( bindSet );

		rhi::cmd::DrawIndexed drawIndexed{
			.m_IndexCount = 6,
			.m_InstanceCount = 1,
			.m_FirstIndex = 0,
			.m_VertexOffset = 0
		};
		cmdBuff.Push( drawIndexed );

		cmdBuff.Push( rhi::cmd::EndRendering{} );

	}

	void ScreenPass::OnResize( PassContext& ctx, uint32 width, uint32 height ) {

		update_resource_set( ctx );

	}

	void ScreenPass::OnResourcesCreated( PassContext& ctx ) {

		update_resource_set( ctx );

	}

	void ScreenPass::SetInputs( GraphImageID outputImage ) {

		m_OutputImage = outputImage;

	}



	void ScreenPass::setup_resources( ) {

		{ // Frame sampler

			rhi::SamplerCreateInfo info{};
			m_Sampler = m_Ctx( ).m_RenderDevice( ).CreateSampler( info );

		}
		{ // VBO
			rhi::BufferCreateInfo info{};
			info.m_Usage = rhi::BufferUsageFlag::Vertex;
			info.m_BufferSize = s_Vertices.size( ) * sizeof( rhi::Vertex );
			info.m_DataSize = s_Vertices.size( ) * sizeof( rhi::Vertex );
			info.m_Data = s_Vertices.data( );
			m_VertexBuffer = m_Ctx( ).m_RenderDevice( ).CreateBuffer( info );
		}
		{ // EBO
			rhi::BufferCreateInfo info{};
			info.m_Usage = rhi::BufferUsageFlag::Element;
			info.m_BufferSize = s_Indices.size( ) * sizeof( uint32 );
			info.m_DataSize = s_Indices.size( ) * sizeof( uint32 );
			info.m_Data = s_Indices.data( );
			m_ElementBuffer = m_Ctx( ).m_RenderDevice( ).CreateBuffer( info );
		}
		{ // Resource set

			rhi::ResourceSetCreateInfo info{};
			info.m_Layout = m_ResourceLayout;

			m_ResourceSet = m_Ctx( ).m_RenderDevice( ).CreateResourceSet( info );

		}

	}

	void ScreenPass::update_resource_set( PassContext& ctx ) {

		auto& cmdBuffer = ctx.GetCommandBuffer( );
		{ // Assign frame image and sampler to resource set

			rhi::UpdateImageInfo imageInfo{};
			imageInfo.m_ArrayIndex = 0;
			imageInfo.m_Binding = LUMSB_SCREEN_IMAGE;
			imageInfo.m_ImageHandle = ctx.GetSampledImage( m_OutputImage );

			rhi::UpdateSamplerInfo samplerInfo{};
			samplerInfo.m_ArrayIndex = 0;
			samplerInfo.m_Binding = LUMSB_SCREEN_SAMPLER;
			samplerInfo.m_SamplerHandle = m_Sampler;

			rhi::cmd::UpdateResourceSet setInfo{};
			setInfo.m_SetHandle = m_ResourceSet;
			setInfo.m_ImageInfos.PushBack( imageInfo );
			setInfo.m_SamplerInfos.PushBack( samplerInfo );

			cmdBuffer.Push( setInfo );

		}

	}

	void ScreenPass::create_main_pipeline( ) {

		{ // Resource layout

			// Binding for screen image
			rhi::ResourceSetBinding imageBinding{};
			imageBinding.m_Binding = LUMSB_SCREEN_IMAGE;
			imageBinding.m_ResourceCount = 1;
			imageBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			imageBinding.m_Type = rhi::ResourceType::SampledImage;

			rhi::ResourceSetBinding samplerBinding{};
			samplerBinding.m_Binding = LUMSB_SCREEN_SAMPLER;
			samplerBinding.m_ResourceCount = 1;
			samplerBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			samplerBinding.m_Type = rhi::ResourceType::Sampler;

			rhi::ResourceLayoutCreateInfo info{};
			info.m_Bindings.push_back( imageBinding );
			info.m_Bindings.push_back( samplerBinding );

			m_ResourceLayout = m_Ctx( ).m_RenderDevice( ).CreateResourceLayout( info );

		}

		{
			rhi::PipelineCreateInfo info{};

			info.m_Layout.m_ResourceLayouts.push_back( m_ResourceLayout );;

			auto& assembly = info.m_AssemblyPass;
			assembly.m_PrimitiveRestart = false;
			assembly.m_Topology = rhi::PrimitiveTopology::TriangleList;

			auto& rast = info.m_RasterizationPass;
			rast.m_CullMode = rhi::CullMode::Back;
			rast.m_DepthBiasEnabled = false;
			rast.m_PolygonMode = rhi::PolygonMode::Fill;
			rast.m_FrontFace = rhi::FrontFace::Clockwise;
			rast.m_RasterizerEnabled = true;

			auto& blend = info.m_ColorBlendPass;
			rhi::ColorBlendAttachment attachment{};
			attachment.m_BlendEnabled = false;
			attachment.m_ColorMask = rhi::ColorComponentFlag::RGBA;
			blend.m_Attachments.push_back( attachment );

			info.m_VertexInputPass = VertexLayoutConfiguration::GetStatic( ).GetDefaultConfiguration( );

			rhi::ShaderInfo vertexInfo{};
			vertexInfo.m_EntryPoint = "VertexMain";
			vertexInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/ScreenPass.slang"
			);
			vertexInfo.m_Stage = rhi::ShaderStageFlag::Vertex;
			info.m_ShaderInfos.push_back( vertexInfo );

			rhi::ShaderInfo fragmentInfo{};
			fragmentInfo.m_EntryPoint = "FragmentMain";
			fragmentInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/ScreenPass.slang"
			);
			fragmentInfo.m_Stage = rhi::ShaderStageFlag::Fragment;
			info.m_ShaderInfos.push_back( fragmentInfo );

			m_Pipeline = m_Ctx( ).m_RenderDevice( ).CreatePipeline( info );

		}

	}

} // namespace lum::render