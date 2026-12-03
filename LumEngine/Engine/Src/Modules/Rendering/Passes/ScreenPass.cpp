#include "Core/CorePch.hpp"

#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rendering/DeferredBuffer.hpp"
#include "Rendering/VertexLayoutConfig.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/RenderGraph.hpp"
#include "Rendering/RenderPass.hpp"

namespace lum::render {

	void NScreenPass::Setup( const PassSetupInfo& info, PassBuilder& builder ) {

		info.m_RenderContext( ).Assert( );

		m_Ctx = info.m_RenderContext;

		rhi::Extent2D swapchainExtent = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		{
			rhi::ImageCreateInfo info{};
			info.m_ArrayLayers = 1;
			info.m_MipmapLevels = 1;
			info.m_Extent = { swapchainExtent.m_Width, swapchainExtent.m_Height, 1 };
			info.m_Dimension = rhi::ImageDimension::Image2D;
			info.m_Format = rhi::ImageFormat::RGBA8_SRGB;
			info.m_ViewType = rhi::ImageViewType::Default;
			info.m_UsageFlags = rhi::ImageUsageFlag::ShaderSampled | rhi::ImageUsageFlag::TransferDestination;

			m_ScreenImage = builder.CreateImage( info, ResourceAccess::Write );
		}

		create_main_pipeline( );
		setup_resources( );

	}
	void NScreenPass::Execute( ExecutePassContext& ctx ) {

		if (m_UpdateResourceSet) {
			update_resource_set( ctx );
			m_UpdateResourceSet = false;
		}

		rhi::CommandBuffer cmdBuffer{};

		rhi::RenderingAttachment swapchainAttachment{};
		swapchainAttachment.m_Image = m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( );
		swapchainAttachment.m_StoreOp = rhi::StoreOp::Store;
		swapchainAttachment.m_LoadOp = rhi::LoadOp::Clear;
		swapchainAttachment.m_ClearValue = rhi::RenderingAttachment::ClearValue::Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

		rhi::cmd::BeginRendering beginRendering{};
		beginRendering.m_RenderArea = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		beginRendering.m_ColorAttachments.PushBack( swapchainAttachment );
		beginRendering.m_LayerCount = 1;

		rhi::cmd::TransitionImage swapchainAsAttachment{};
		swapchainAsAttachment.m_Image = swapchainAttachment.m_Image;
		swapchainAsAttachment.m_NewUse = rhi::ImageUse::ColorAttachment;
		cmdBuffer.Push( swapchainAsAttachment );

		rhi::cmd::TransitionImage sampledAlbedo{};
		sampledAlbedo.m_Image = ctx.GetImage( m_AlbedoImage );
		sampledAlbedo.m_NewUse = rhi::ImageUse::Sampled;
		sampledAlbedo.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
		cmdBuffer.Push( sampledAlbedo );

		cmdBuffer.Push( beginRendering );

		rhi::cmd::BindGraphicsPipeline bindPip{
			.m_Handle = m_Pipeline
		};
		cmdBuffer.Push( bindPip );

		rhi::cmd::BindVertexBuffers bindVbo{};
		bindVbo.m_BufferHandles.PushBack( m_VertexBuffer );
		cmdBuffer.Push( bindVbo );

		rhi::cmd::BindElementBuffer bindEbo{
			.m_BufferHandle = m_ElementBuffer
		};
		cmdBuffer.Push( bindEbo );

		rhi::cmd::SetScissors setScissors{};
		rhi::cmd::SetViewport setViewport{};
		cmdBuffer.Push( setScissors );
		cmdBuffer.Push( setViewport );

		rhi::cmd::BindResourceSet bindSet{
			.m_SetHandle = m_ResourceSet
		};
		cmdBuffer.Push( bindSet );

		rhi::cmd::DrawIndexed drawIndexed{
			.m_IndexCount = 6,
			.m_InstanceCount = 1,
			.m_FirstIndex = 0,
			.m_VertexOffset = 0
		};
		cmdBuffer.Push( drawIndexed );

		cmdBuffer.Push( rhi::cmd::EndRendering{} );

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuffer );

	}
	void NScreenPass::SetInputs( GeometryOutputs outputs ) {

		m_AlbedoImage = outputs.m_Albedo;

	}



	void NScreenPass::setup_resources( ) {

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

	void NScreenPass::update_resource_set( ExecutePassContext& ctx ) {

		rhi::CommandBuffer cmdBuffer{};
		{ // Assign frame image and sampler to resource set

			rhi::UpdateImageInfo imageInfo{};
			imageInfo.m_ArrayIndex = 0;
			imageInfo.m_Binding = 0;
			imageInfo.m_ImageHandle = ctx.GetImage( m_AlbedoImage );

			rhi::UpdateSamplerInfo samplerInfo{};
			samplerInfo.m_ArrayIndex = 0;
			samplerInfo.m_Binding = 1;
			samplerInfo.m_SamplerHandle = m_Sampler;

			rhi::cmd::UpdateResourceSet setInfo{};
			setInfo.m_SetHandle = m_ResourceSet;
			setInfo.m_ImageInfos.PushBack( imageInfo );
			setInfo.m_SamplerInfos.PushBack( samplerInfo );

			cmdBuffer.Push( setInfo );

		}

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuffer );

	}

	void NScreenPass::create_main_pipeline( ) {

		{ // Resource layout

			// Binding for screen image
			rhi::ResourceSetBinding imageBinding{};
			imageBinding.m_Binding = 0;
			imageBinding.m_ResourceCount = 1;
			imageBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			imageBinding.m_Type = rhi::ResourceType::SampledImage;

			rhi::ResourceSetBinding samplerBinding{};
			samplerBinding.m_Binding = 1;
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
				ResourceRoot::Internal, "Shaders/ScreenQuad.slang"
			);
			vertexInfo.m_Stage = rhi::ShaderStageFlag::Vertex;
			info.m_ShaderInfos.push_back( vertexInfo );

			rhi::ShaderInfo fragmentInfo{};
			fragmentInfo.m_EntryPoint = "FragmentMain";
			fragmentInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/ScreenQuad.slang"
			);
			fragmentInfo.m_Stage = rhi::ShaderStageFlag::Fragment;
			info.m_ShaderInfos.push_back( fragmentInfo );

			m_Pipeline = m_Ctx( ).m_RenderDevice( ).CreatePipeline( info );

		}

	}












	void ScreenPass::Initialize( RendererContext& ctx ) {

		ctx.Assert( );

		m_Ctx = ctx;

		create_screen_quad_primitives( );
		create_main_pipeline( );
		setup_resources( );

	}

	void ScreenPass::RefreshResources( ) {

		create_screen_quad_primitives( );
		update_resource_set( );

	}

	void ScreenPass::Execute( ) {

		rhi::CommandBuffer cmdBuffer{};

		rhi::RenderingAttachment swapchainAttachment{};
		swapchainAttachment.m_Image = m_Ctx( ).m_RenderDevice( ).GetCurrentSwapchainImage( );
		swapchainAttachment.m_StoreOp = rhi::StoreOp::Store;
		swapchainAttachment.m_LoadOp = rhi::LoadOp::Clear;
		swapchainAttachment.m_ClearValue = rhi::RenderingAttachment::ClearValue::Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

		rhi::cmd::BeginRendering beginRendering{};
		beginRendering.m_RenderArea = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		beginRendering.m_ColorAttachments.PushBack( swapchainAttachment );
		beginRendering.m_LayerCount = 1;

		rhi::cmd::TransitionImage swapchainAsAttachment{};
		swapchainAsAttachment.m_Image = swapchainAttachment.m_Image;
		swapchainAsAttachment.m_NewUse = rhi::ImageUse::ColorAttachment;
		cmdBuffer.Push( swapchainAsAttachment );

		rhi::cmd::TransitionImage sampledAlbedo{};
		sampledAlbedo.m_Image = m_Ctx( ).m_DeferredBuffer( ).GetAttachment( DeferredAttachment::Lit );
		sampledAlbedo.m_NewUse = rhi::ImageUse::Sampled;
		sampledAlbedo.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
		cmdBuffer.Push( sampledAlbedo );

		cmdBuffer.Push( beginRendering );

		rhi::cmd::BindGraphicsPipeline bindPip{
			.m_Handle = m_Pipeline
		};
		cmdBuffer.Push( bindPip );

		rhi::cmd::BindVertexBuffers bindVbo{};
		bindVbo.m_BufferHandles.PushBack( m_VertexBuffer );
		cmdBuffer.Push( bindVbo );

		rhi::cmd::BindElementBuffer bindEbo{
			.m_BufferHandle = m_ElementBuffer
		};
		cmdBuffer.Push( bindEbo );

		rhi::cmd::SetScissors setScissors{};
		rhi::cmd::SetViewport setViewport{};
		cmdBuffer.Push( setScissors );
		cmdBuffer.Push( setViewport );

		rhi::cmd::BindResourceSet bindSet{
			.m_SetHandle = m_ResourceSet
		};
		cmdBuffer.Push( bindSet );

		rhi::cmd::DrawIndexed drawIndexed{
			.m_IndexCount = 6,
			.m_InstanceCount = 1,
			.m_FirstIndex = 0,
			.m_VertexOffset = 0
		};
		cmdBuffer.Push( drawIndexed );

		cmdBuffer.Push( rhi::cmd::EndRendering{} );

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuffer );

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

		update_resource_set( );

	}

	void ScreenPass::update_resource_set( ) {

		rhi::CommandBuffer cmdBuffer{};
		{ // Assign frame image and sampler to resource set

			rhi::UpdateImageInfo imageInfo{};
			imageInfo.m_ArrayIndex = 0;
			imageInfo.m_Binding = 0;
			imageInfo.m_ImageHandle = m_Ctx( ).m_DeferredBuffer( ).GetAttachment( DeferredAttachment::Lit );

			rhi::UpdateSamplerInfo samplerInfo{};
			samplerInfo.m_ArrayIndex = 0;
			samplerInfo.m_Binding = 1;
			samplerInfo.m_SamplerHandle = m_Sampler;

			rhi::cmd::UpdateResourceSet setInfo{};
			setInfo.m_SetHandle = m_ResourceSet;
			setInfo.m_ImageInfos.PushBack( imageInfo );
			setInfo.m_SamplerInfos.PushBack( samplerInfo );

			cmdBuffer.Push( setInfo );

		}

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuffer );

	}

	void ScreenPass::create_screen_quad_primitives( ) {

		m_Ctx( ).m_RenderDevice( ).DestroyImage( m_Image );

		rhi::Extent2D swapchainExtent = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );
		{
			rhi::ImageCreateInfo info{};
			info.m_ArrayLayers = 1;
			info.m_MipmapLevels = 1;
			info.m_Extent = { swapchainExtent.m_Width, swapchainExtent.m_Height, 1 };
			info.m_Dimension = rhi::ImageDimension::Image2D;
			info.m_Format = rhi::ImageFormat::RGBA8_SRGB;
			info.m_ViewType = rhi::ImageViewType::Default;
			info.m_UsageFlags = rhi::ImageUsageFlag::ShaderSampled | rhi::ImageUsageFlag::TransferDestination;

			m_Image = m_Ctx( ).m_RenderDevice( ).CreateImage( info );
		}

	}

	void ScreenPass::create_main_pipeline( ) {

		{ // Resource layout

			// Binding for screen image
			rhi::ResourceSetBinding imageBinding{};
			imageBinding.m_Binding = 0;
			imageBinding.m_ResourceCount = 1;
			imageBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
			imageBinding.m_Type = rhi::ResourceType::SampledImage;

			rhi::ResourceSetBinding samplerBinding{};
			samplerBinding.m_Binding = 1;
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
				ResourceRoot::Internal, "Shaders/ScreenQuad.slang"
			);
			vertexInfo.m_Stage = rhi::ShaderStageFlag::Vertex;
			info.m_ShaderInfos.push_back( vertexInfo );

			rhi::ShaderInfo fragmentInfo{};
			fragmentInfo.m_EntryPoint = "FragmentMain";
			fragmentInfo.m_Path = ResourceLoader::ResolveResourcePath(
				ResourceRoot::Internal, "Shaders/ScreenQuad.slang"
			);
			fragmentInfo.m_Stage = rhi::ShaderStageFlag::Fragment;
			info.m_ShaderInfos.push_back( fragmentInfo );

			m_Pipeline = m_Ctx( ).m_RenderDevice( ).CreatePipeline( info );

		}

	}

} // namespace lum::render