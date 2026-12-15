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

// Header impl file
#include "Rendering/Passes/LightPass.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Math/MathUtils.hpp"
#include "Core/Math/MatrixOperations.hpp"
#include "Core/Math/Vec4.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandDescriptors.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include <Rhi/Interfaces/Core/RhiShader.hpp>

namespace lum::render {

	void LightPass::Setup( const PassSetupInfo& info, PassBuilder& builder ) {

		SetName( "Light" );

		info.m_RenderContext( ).Assert( );
		m_Ctx = info.m_RenderContext;

		{ // Lit image

			GraphImageCreateInfo info{};
			auto& rhiInfo = info.m_RhiInfo;
			rhiInfo.m_Dimension = rhi::ImageDimension::Image2D;
			rhiInfo.m_Format = rhi::ImageFormat::RGBA16_FLOAT;
			rhiInfo.m_MipmapLevels = 1;
			rhiInfo.m_ViewType = rhi::ImageViewType::Default;
			rhiInfo.m_UsageFlags = rhi::ImageUsageFlag::ColorAttachment | rhi::ImageUsageFlag::ShaderSampled;
			rhiInfo.m_SampleCount = rhi::SampleCount::Sample1;
			info.m_AlignExtentToWindow = true;
			m_Lit = builder.CreateImage( info );

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Write;
			decl.m_Use = rhi::ImageUse::ColorAttachment;
			builder.DeclareImageAccess( m_Lit, decl );

		}

		{ // Declare image use

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Read;
			decl.m_Stages = rhi::ShaderStageFlag::Fragment;
			decl.m_Use = rhi::ImageUse::Sampled;

			builder.DeclareImageAccess( m_Albedo, decl );
			builder.DeclareImageAccess( m_Depth, decl );
			builder.DeclareImageAccess( m_Normal, decl );

		}

		{ // Resource layout

			rhi::ResourceLayoutCreateInfo info{};

			rhi::ResourceSetBinding albedoBinding{};
			albedoBinding.m_Binding = LUMSB_LIGHT_ALBEDO;
			albedoBinding.m_ResourceCount = 1;
			albedoBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			albedoBinding.m_Type = rhi::ResourceType::SampledImage;
			info.m_Bindings.push_back( albedoBinding );

			rhi::ResourceSetBinding depthBinding{};
			depthBinding.m_Binding = LUMSB_LIGHT_DEPTH;
			depthBinding.m_ResourceCount = 1;
			depthBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			depthBinding.m_Type = rhi::ResourceType::SampledImage;
			info.m_Bindings.push_back( depthBinding );

			rhi::ResourceSetBinding normalBinding{};
			normalBinding.m_Binding = LUMSB_LIGHT_NORMAL;
			normalBinding.m_ResourceCount = 1;
			normalBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			normalBinding.m_Type = rhi::ResourceType::SampledImage;
			info.m_Bindings.push_back( normalBinding );

			rhi::ResourceSetBinding samplerBinding{};
			samplerBinding.m_Binding = LUMSB_LIGHT_SAMPLER;
			samplerBinding.m_ResourceCount = 1;
			samplerBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			samplerBinding.m_Type = rhi::ResourceType::Sampler;
			info.m_Bindings.push_back( samplerBinding );

			rhi::ResourceSetBinding dirLightBinding{};
			dirLightBinding.m_Binding = LUMSB_LIGHT_DIRECTIONAL;
			dirLightBinding.m_ResourceCount = 1;
			dirLightBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			dirLightBinding.m_Type = rhi::ResourceType::UniformBuffer;
			info.m_Bindings.push_back( dirLightBinding );

			m_ResourceLayout = m_Ctx( ).m_RenderDevice( ).CreateResourceLayout( info );

		}
		{ // Lights pipeline

			rhi::PipelineLayout layout{};
			layout.m_ResourceLayouts.push_back( m_ResourceLayout );

			rhi::PipelineCreateInfo info{};
			info.m_Layout = layout;

			rhi::ShaderInfo vertexInfo{};
			vertexInfo.m_EntryPoint = "VertexMain";
			vertexInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/LightPass.slang"
			);
			vertexInfo.m_Stage = rhi::ShaderStageFlag::Vertex;
			info.m_ShaderInfos.push_back( vertexInfo );

			rhi::ShaderInfo fragmentInfo{};
			fragmentInfo.m_EntryPoint = "FragmentMain";
			fragmentInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/LightPass.slang"
			);
			fragmentInfo.m_Stage = rhi::ShaderStageFlag::Fragment;
			info.m_ShaderInfos.push_back( fragmentInfo );

			info.m_ColorAttachmentFormats = { rhi::ImageFormat::RGBA16_FLOAT };
			rhi::ColorBlendAttachment litBlend{};
			litBlend.m_BlendEnabled = false;
			litBlend.m_ColorMask = rhi::ColorComponentFlag::RGBA;
			info.m_ColorBlendPass.m_Attachments = { litBlend };
			info.m_VertexInputPass = {};
			info.m_RasterizationPass.m_CullMode = rhi::CullMode::None;
			info.m_DepthStencilPass.m_DepthTestEnabled = false;
			info.m_DepthStencilPass.m_DepthWriteEnabled = false;

			m_LightsPipeline = m_Ctx( ).m_RenderDevice( ).CreatePipeline( info );

		}

		{ // Resource set

			rhi::ResourceSetCreateInfo info{};
			info.m_Layout = m_ResourceLayout;
			m_ResourceSet = m_Ctx( ).m_RenderDevice( ).CreateResourceSet( info );

		}

		{ // Directional light buffer

			rhi::BufferCreateInfo info{};
			info.m_BufferSize = sizeof( DirectionalLight );
			info.m_Usage = rhi::BufferUsageFlag::Uniform | rhi::BufferUsageFlag::TransferDestination;
			m_DirLightUbo = m_Ctx( ).m_RenderDevice( ).CreateBuffer( info );

		}
		{
			rhi::BufferCreateInfo info{};
			info.m_BufferSize = sizeof( m_Camera );
			info.m_Usage = rhi::BufferUsageFlag::Uniform | rhi::BufferUsageFlag::TransferDestination;
			m_CameraUbo = m_Ctx( ).m_RenderDevice( ).CreateBuffer( info );
		}
		{
			rhi::SamplerCreateInfo info{};
			info.m_MagFilter = rhi::SamplerFilter::Nearest;
			info.m_MinFilter = rhi::SamplerFilter::Nearest;
			info.m_MipmapFilter = rhi::SamplerFilter::Nearest;
			info.m_WrapU = rhi::SamplerWrap::ClampEdge;
			info.m_WrapV = rhi::SamplerWrap::ClampEdge;
			info.m_WrapW = rhi::SamplerWrap::ClampEdge;
			info.m_MaxLod = 0.0f;
			m_FrameSampler = m_Ctx( ).m_RenderDevice( ).CreateSampler( info );
		}

	}

	void LightPass::Execute( PassContext& ctx ) {

		auto& cmdBuffer = ctx.GetCommandBuffer( );

		rhi::cmd::UpdateBuffer cameraUpdate{};
		cameraUpdate.m_Buffer = m_CameraUbo;
		cameraUpdate.m_NewData = &m_Camera;
		cameraUpdate.m_DataSize = sizeof( m_Camera );
		cmdBuffer.Push( cameraUpdate );

		rhi::cmd::UpdateBuffer lightUpdate{};
		lightUpdate.m_Buffer = m_DirLightUbo;
		lightUpdate.m_NewData = &m_DirLight;
		lightUpdate.m_DataSize = sizeof( m_DirLight );
		cmdBuffer.Push( lightUpdate );


		rhi::RenderingAttachment litAttachment{};
		litAttachment.m_Image = ctx.GetColorImage( m_Lit, ResourceAccess::Write );
		litAttachment.m_StoreOp = rhi::StoreOp::Store;
		litAttachment.m_LoadOp = rhi::LoadOp::Clear;
		litAttachment.m_ClearValue = litAttachment.m_ClearValue.Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

		rhi::cmd::BeginRendering beginRendering{};
		beginRendering.m_LayerCount = 1;
		beginRendering.m_ColorAttachments.PushBack( litAttachment );
		beginRendering.m_RenderArea = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );

		cmdBuffer.Push( beginRendering );

		rhi::cmd::BindGraphicsPipeline bindPip{
			.m_Handle = m_LightsPipeline
		};
		cmdBuffer.Push( bindPip );

		rhi::cmd::BindResourceSet bindSet{
			.m_SetHandle = m_ResourceSet
		};

		cmdBuffer.Push( bindSet );
		cmdBuffer.Push( rhi::cmd::SetScissors{} );
		cmdBuffer.Push( rhi::cmd::SetViewport{} );

		rhi::cmd::Draw draw{
			.m_VertexCount = 3,
			.m_InstanceCount = 1,
			.m_FirstVertex = 0,
			.m_FirstInstance = 0
		};
		cmdBuffer.Push( draw );

		cmdBuffer.Push( rhi::cmd::EndRendering{} );

	}

	void LightPass::OnResourcesCreated( PassContext& ctx ) {
		update_resource_set( ctx );
	}

	void LightPass::OnResize( PassContext& ctx, uint32 width, uint32 height ) {
		update_resource_set( ctx );
	}

	void LightPass::SetInputs( GeometryOutputs out ) noexcept {
		m_Albedo = out.m_Albedo;
		m_Depth = out.m_Depth;
		m_Normal = out.m_Normal;
	}

	GraphImageID LightPass::GetOutputs( ) noexcept {
		return m_Lit;
	}

	void LightPass::SetDirectionalLight( const DirectionalLight& light ) noexcept {
		m_DirLight = light;
	}

	void LightPass::SubmitCameraData( const CameraData& data ) {
		m_Camera.m_View = LookAt( data.m_Position, data.m_Position + data.m_Front, data.m_Up );
		const auto extent = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		m_Camera.m_Projection = Perspective( Radians( data.m_Fov ), static_cast<float64>(extent.m_Width) / static_cast<float64>(extent.m_Height), 0.01f, 10000.0f );
		m_Camera.m_InvertedProjection = Inverse( m_Camera.m_Projection * m_Camera.m_View );
		m_Camera.m_Position = Vector4( data.m_Position.m_X, data.m_Position.m_Y, data.m_Position.m_Z, 0.0f );
	}

	void LightPass::update_resource_set( PassContext& ctx ) noexcept {

		auto& cmdBuff = ctx.GetCommandBuffer( );

		rhi::cmd::UpdateResourceSet update{};
		update.m_SetHandle = m_ResourceSet;

		auto addUpdateInfo = [ & ]( GraphImageID id, uint32 binding ) {
			rhi::UpdateImageInfo image{};
			image.m_ArrayIndex = 0;
			image.m_ImageHandle = ctx.GetSampledImage( id );
			image.m_Binding = binding;
			update.m_ImageInfos.PushBack( image );
			};

		addUpdateInfo( m_Albedo, LUMSB_LIGHT_ALBEDO );
		addUpdateInfo( m_Depth, LUMSB_LIGHT_DEPTH );
		addUpdateInfo( m_Normal, LUMSB_LIGHT_NORMAL );

		rhi::UpdateBufferInfo camera{};
		camera.m_BufferHandle = m_CameraUbo;
		camera.m_Range = sizeof( m_Camera );
		camera.m_Binding = LUMSB_CAMERA_DATA;
		update.m_BufferInfos.PushBack( camera );

		rhi::UpdateBufferInfo light{};
		light.m_BufferHandle = m_DirLightUbo;
		light.m_Range = sizeof( m_DirLight );
		light.m_Binding = LUMSB_LIGHT_DIRECTIONAL;
		update.m_BufferInfos.PushBack( light );

		rhi::UpdateSamplerInfo sampler{};
		sampler.m_ArrayIndex = 0;
		sampler.m_Binding = LUMSB_LIGHT_SAMPLER;
		sampler.m_SamplerHandle = m_FrameSampler;
		update.m_SamplerInfos.PushBack( sampler );

		cmdBuff.Push( update );

	}

}
