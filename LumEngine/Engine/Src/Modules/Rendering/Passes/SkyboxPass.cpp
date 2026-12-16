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
#include "Rendering/Passes/SkyboxPass.hpp"


#include "Core/CoreTypes.hpp"
#include "Core/Utils/Assert.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rendering/VertexLayoutConfig.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandDescriptors.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"
#include "Rhi/RhiTypes.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"

namespace lum::render {

	void SkyboxPass::Setup(const PassSetupInfo& info, PassBuilder& builder) {

		//LUM_ASSERT( m_Ctx( ).m_RenderDevice( ).IsValid( m_CubemapImage ), "Cubemap image must be created before Skybox Pass setup" );

		SetName("Skybox");

		info.m_RenderContext().Assert();
		m_Ctx = info.m_RenderContext;

		m_CameraUniform = info.m_CameraUniform;

		setup_cubemap_mesh();
		setup_resource_set();
		setup_sampler();
		setup_pipeline();

		{ // Output

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Write;
			decl.m_Stages = rhi::ShaderStageFlag::Fragment;
			decl.m_Use = rhi::ImageUse::ColorAttachment;
			builder.DeclareImageAccess(m_InputImage, decl);

		}

		{ // Depth

			GraphImageDeclaration decl{};
			decl.m_Access = ResourceAccess::Read;
			decl.m_Stages = rhi::ShaderStageFlag::Fragment;
			decl.m_Use = rhi::ImageUse::DepthStencilAttachment;
			builder.DeclareImageAccess(m_DepthImage, decl);

		}

	}

	void SkyboxPass::Execute( PassContext& ctx ) {

		auto& cmdBuff = ctx.GetCommandBuffer( );

		rhi::RenderingAttachment outputAttachment{};
		outputAttachment.m_Image = ctx.GetColorImage( m_InputImage, ResourceAccess::Write );
		outputAttachment.m_LoadOp = rhi::LoadOp::Load;
		outputAttachment.m_StoreOp = rhi::StoreOp::Store;

		rhi::RenderingAttachment depthAttachment{};
		depthAttachment.m_Image = ctx.GetDepthStencilImage(m_DepthImage, ResourceAccess::Read);
		depthAttachment.m_LoadOp = rhi::LoadOp::Load;
		depthAttachment.m_StoreOp = rhi::StoreOp::Store;

		rhi::cmd::BeginRendering beginRendering{};
		beginRendering.m_ColorAttachments.PushBack(outputAttachment);
		beginRendering.m_DepthAttachment = depthAttachment;
		beginRendering.m_LayerCount = 1;
		beginRendering.m_RenderArea = m_Ctx().m_RenderDevice().GetSwapchainExtent();

		cmdBuff.Push(beginRendering);

		rhi::cmd::BindGraphicsPipeline bindPip{
			.m_Handle = m_Pipeline
		};
		cmdBuff.Push(bindPip);

		rhi::cmd::BindVertexBuffers bindVbo{};
		bindVbo.m_BufferHandles.PushBack(m_VertexBuffer);
		cmdBuff.Push(bindVbo);

		rhi::cmd::BindElementBuffer bindEbo{
			.m_BufferHandle = m_ElementBuffer
		};
		cmdBuff.Push(bindEbo);

		rhi::cmd::SetScissors setScissors{};
		rhi::cmd::SetViewport setViewport{};
		cmdBuff.Push(setScissors);
		cmdBuff.Push(setViewport);

		rhi::cmd::BindResourceSet bindCameraSet = {
			.m_SetHandle = m_CameraUniform().m_ResourceSet,
			.m_SetIndex = 0
		};
		cmdBuff.Push(bindCameraSet);

		rhi::cmd::BindResourceSet bindSet{
			.m_SetHandle = m_ResourceSet,
			.m_SetIndex = 1
		};
		cmdBuff.Push(bindSet);

		rhi::cmd::DrawIndexed drawIndexed{
			.m_IndexCount = static_cast<uint32>(s_CubemapIndices.size()),
			.m_InstanceCount = 1,
			.m_FirstIndex = 0,
			.m_VertexOffset = 0
		};
		cmdBuff.Push(drawIndexed);

		cmdBuff.Push(rhi::cmd::EndRendering{});

	}

	void SkyboxPass::OnResourcesCreated(PassContext& ctx) {
		update_resource_set(ctx.GetCommandBuffer());
	}

	void SkyboxPass::SetInputs(GraphImageID input, GraphImageID depth) {

		m_InputImage = input;
		m_DepthImage = depth;

	}

	GraphImageID SkyboxPass::GetOutputImage() const noexcept {
		return m_InputImage;
	}


	void SkyboxPass::SetEquirectangularCubemapImage(std::array<ImageData, 6>& faces) {

		m_Ctx().m_RenderDevice().DestroyImage(m_CubemapImage);

		// Store sampled cubemap faces as float4, matching TextureCube<float4>.
		for (auto& face : faces) {
			const usize pixelCount = static_cast<usize>(face.m_Width) * face.m_Height;
			LUM_ASSERT(face.m_Channels >= 1 && face.m_Channels <= 4, "Cubemap face must have 1-4 channels");
			LUM_ASSERT(face.m_Pixels.size() >= pixelCount * face.m_Channels, "Cubemap face has invalid byte pixel data");

			std::vector<float32> rgbaPixels(pixelCount * 4, 1.0f);
			for (usize pixel = 0; pixel < pixelCount; ++pixel) {
				const usize src = pixel * static_cast<usize>(face.m_Channels);
				const usize dst = pixel * 4;
				const float32 r = face.m_Pixels[src] / 255.0f;
				rgbaPixels[dst + 0] = r;
				rgbaPixels[dst + 1] = face.m_Channels > 1 ? face.m_Pixels[src + 1] / 255.0f : r;
				rgbaPixels[dst + 2] = face.m_Channels > 2 ? face.m_Pixels[src + 2] / 255.0f : r;
				rgbaPixels[dst + 3] = face.m_Channels > 3 ? face.m_Pixels[src + 3] / 255.0f : 1.0f;
			}

			face.m_Pixels.clear();
			face.m_FloatPixels = std::move(rgbaPixels);
			face.m_Channels = 4;
			face.m_IsHdr = true;
		}

		create_cubemap_image({ faces[0].m_Width, faces[0].m_Height });

		rhi::CommandBuffer cmdBuff{};

		for (usize i = 0; i < faces.size(); i++) {

			auto& face = faces[i];

			LUM_ASSERT(face.m_Width == face.m_Height, "Invalid cubemap face size ({}x{})", face.m_Width, face.m_Height);

			LUM_LOG_INFO("Cubemap ({}x{}) at index {}", face.m_Width, face.m_Height, i);

			rhi::cmd::TransferImage transfer{};
			transfer.m_DataHandle = ResourceRegistry::GetStatic().CacheImage(face);
			transfer.m_Image = m_CubemapImage;
			transfer.m_ArrayLayer = i;
			cmdBuff.Push(transfer);

		}

		update_resource_set(cmdBuff);

		m_Ctx().m_RenderDevice().SendCommandBuffer(cmdBuff);

	}


	void SkyboxPass::setup_cubemap_mesh() {

		{ // VBO
			rhi::BufferCreateInfo info{};
			info.m_BufferSize = sizeof(rhi::Vertex) * s_CubemapVertices.size();
			info.m_Data = s_CubemapVertices.data();
			info.m_DataSize = sizeof(rhi::Vertex) * s_CubemapVertices.size();
			info.m_Usage = rhi::BufferUsageFlag::Vertex;
			m_VertexBuffer = m_Ctx().m_RenderDevice().CreateBuffer(info);
		}
		{ // EBO
			rhi::BufferCreateInfo info{};
			info.m_BufferSize = sizeof(uint32) * s_CubemapIndices.size();
			info.m_Data = s_CubemapIndices.data();
			info.m_DataSize = sizeof(uint32) * s_CubemapIndices.size();
			info.m_Usage = rhi::BufferUsageFlag::Element;
			m_ElementBuffer = m_Ctx().m_RenderDevice().CreateBuffer(info);
		}

	}

	void SkyboxPass::create_cubemap_image(const rhi::Extent2D imageExtent) {


		rhi::ImageCreateInfo info{};
		info.m_ArrayLayers = 6;
		info.m_MipmapLevels = 1;
		info.m_Extent = { imageExtent.m_Width, imageExtent.m_Height, 1 };
		info.m_Dimension = rhi::ImageDimension::Image2D;
		info.m_Format = rhi::ImageFormat::RGBA32_FLOAT;
		info.m_SampleCount = rhi::SampleCount::Sample1;
		info.m_ViewType = rhi::ImageViewType::ImageCube;
		info.m_UsageFlags = rhi::ImageUsageFlag::ShaderSampled | rhi::ImageUsageFlag::TransferDestination;

		m_CubemapImage = m_Ctx().m_RenderDevice().CreateImage(info);

	}

	void SkyboxPass::setup_resource_set() {

		rhi::ResourceLayoutCreateInfo layoutInfo{};

		rhi::ResourceSetBinding arrayBinding{};
		arrayBinding.m_Binding = LUMSB_SKYBOX_ARRAY;
		arrayBinding.m_ResourceCount = 1;
		arrayBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
		arrayBinding.m_Type = rhi::ResourceType::SampledImage;
		layoutInfo.m_Bindings.push_back(arrayBinding);

		rhi::ResourceSetBinding samplerBinding{};
		samplerBinding.m_Binding = LUMSB_SKYBOX_SAMPLER;
		samplerBinding.m_ResourceCount = 1;
		samplerBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
		samplerBinding.m_Type = rhi::ResourceType::Sampler;
		layoutInfo.m_Bindings.push_back(samplerBinding);

		m_ResourceLayout = m_Ctx().m_RenderDevice().CreateResourceLayout(layoutInfo);

		rhi::ResourceSetCreateInfo info{};
		info.m_Layout = m_ResourceLayout;
		m_ResourceSet = m_Ctx().m_RenderDevice().CreateResourceSet(info);

	}

	void SkyboxPass::update_resource_set(rhi::CommandBuffer& cmdBuff) {

		rhi::cmd::UpdateResourceSet updateCmd{};
		updateCmd.m_SetHandle = m_ResourceSet;

		rhi::UpdateImageInfo info{};
		info.m_ArrayIndex = 0;
		info.m_Binding = LUMSB_SKYBOX_ARRAY;
		info.m_ImageHandle = m_CubemapImage;
		updateCmd.m_ImageInfos.PushBack(info);

		rhi::UpdateSamplerInfo samplerInfo{};
		samplerInfo.m_ArrayIndex = 0;
		samplerInfo.m_Binding = LUMSB_SKYBOX_SAMPLER;
		samplerInfo.m_SamplerHandle = m_Sampler;
		updateCmd.m_SamplerInfos.PushBack(samplerInfo);

		cmdBuff.Push(updateCmd);

	}

	void SkyboxPass::setup_sampler() {

		rhi::SamplerCreateInfo info{};
		m_Sampler = m_Ctx().m_RenderDevice().CreateSampler(info);

	}

	void SkyboxPass::setup_pipeline( ) {

		rhi::PipelineCreateInfo info{};
		info.m_Layout.m_ResourceLayouts.push_back( m_CameraUniform( ).m_ResourceLayout );
		info.m_Layout.m_ResourceLayouts.push_back( m_ResourceLayout );

		rhi::ColorBlendAttachment attachment{};
		attachment.m_BlendEnabled = false;
		attachment.m_ColorMask = rhi::ColorComponentFlag::RGBA;
		info.m_ColorBlendPass.m_Attachments = { 
			attachment
		};
		info.m_ColorAttachmentFormats = { 
			rhi::ImageFormat::RGBA16_FLOAT 
		};

		info.m_VertexInputPass = VertexLayoutConfiguration::GetStatic().GetDefaultConfiguration();

		auto& depth = info.m_DepthStencilPass;
		depth.m_DepthTestEnabled = true;
		depth.m_CompareOp = rhi::CompareOp::LessOrEqual;
		depth.m_DepthWriteEnabled = false;

		auto& rast = info.m_RasterizationPass;
		rast.m_CullMode = rhi::CullMode::None;
		rast.m_DepthBiasEnabled = false;
		rast.m_PolygonMode = rhi::PolygonMode::Fill;
		rast.m_FrontFace = rhi::FrontFace::CounterClockwise;
		rast.m_RasterizerEnabled = true;

		rhi::ShaderInfo vert{};
		vert.m_EntryPoint = "VSMain";
		vert.m_Path = ResourceLoader::ResolveResourcePath(
			ResourceRoot::Internal, "Shaders/SkyboxPass.slang"
		);
		vert.m_Stage = rhi::ShaderStageFlag::Vertex;
		info.m_ShaderInfos.push_back(vert);

		rhi::ShaderInfo frag{};
		frag.m_EntryPoint = "FSMain";
		frag.m_Path = ResourceLoader::ResolveResourcePath(
			ResourceRoot::Internal, "Shaders/SkyboxPass.slang"
		);
		frag.m_Stage = rhi::ShaderStageFlag::Fragment;
		info.m_ShaderInfos.push_back(frag);

		info.m_AssemblyPass.m_Topology = rhi::PrimitiveTopology::TriangleList;

		m_Pipeline = m_Ctx().m_RenderDevice().CreatePipeline(info);

	}

} // namespace lum::render
