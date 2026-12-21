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

// Header implementation file
#include "Rhi/Backends/Vulkan/Utils/PipelineFactory.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Assert.hpp"
#include "Core/Utils/LogMacros.hpp"
#include "Core/Utils/Result.hpp"
#include "Core/Utils/SafeCast.hpp"
#include "Core/Utils/StringUtils.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Platform/FileSystem/FileSystem.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiDevice_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiPipeline_vulkan.hpp"
#include "Rhi/Backends/Vulkan/RhiEnumCast_vulkan.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"
#include "Rhi/Interfaces/Utils/ShaderCompiler.hpp"
#include <Rhi/Interfaces/Core/RhiImage.hpp>

namespace lum::rhi::vk {

	//=======================================================//
	// Public
	//=======================================================//

	void PipelineFactory::Initialize( VulkanDevice& device ) noexcept {

		m_RenderDevice = device;
		m_ShaderCompiler.Initialize( );

		CompileContextCreateInfo info{};
		info.m_TargetFormat = ShaderTarget::SPIRV;
		auto res = m_ShaderCompiler.CreateCompileContext( info );
		LUM_ASSERT( res, "PipelineFactory: Failed to initialize compile context" );

		m_CompileContext = res.ValueRef( );

	}

	Result<VulkanPipeline> PipelineFactory::CreatePipeline( const PipelineCreateInfo& info ) noexcept {

		LUM_ASSERT( m_RenderDevice, "CreatePipeline: PipelineFactory not initialized." );

		VulkanPipeline pipeline{};

		static constexpr std::array<VkDynamicState, 2> s_DynamicStates = {
			VK_DYNAMIC_STATE_VIEWPORT,
			VK_DYNAMIC_STATE_SCISSOR
		};

		VkPipelineDynamicStateCreateInfo dynamicState{};
		dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
		dynamicState.dynamicStateCount = SafeCast<uint32>( s_DynamicStates.size( ) );
		dynamicState.pDynamicStates = s_DynamicStates.data( );

		VkPipelineViewportStateCreateInfo viewportState{};
		viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
		viewportState.viewportCount = 1;
		viewportState.pViewports = nullptr;
		viewportState.scissorCount = 1;
		viewportState.pScissors = nullptr;

		VkGraphicsPipelineCreateInfo pipInfo{};
		pipInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
		pipInfo.pDynamicState = &dynamicState;

		VkSurfaceFormatKHR surfaceFormat = m_RenderDevice( ).m_Adapter.m_SurfaceSupport.SelectSurfaceFormat( );
		std::vector<VkFormat> colorAttachmentFormats{};
		if (info.m_ColorAttachmentFormats.empty( )) {
			colorAttachmentFormats.assign( info.m_ColorBlendPass.m_Attachments.size( ), surfaceFormat.format );
		}
		else {
			if (info.m_ColorAttachmentFormats.size( ) != info.m_ColorBlendPass.m_Attachments.size( )) {
				return Result<VulkanPipeline>::Failure(
					FormatString( "Color attachment format count ({}) does not match color blend attachment count ({}).", info.m_ColorAttachmentFormats.size( ), info.m_ColorBlendPass.m_Attachments.size( ) )
				);
			}

			colorAttachmentFormats.reserve( info.m_ColorAttachmentFormats.size( ) );
			for (const ImageFormat format : info.m_ColorAttachmentFormats)
				colorAttachmentFormats.push_back( ToVk( format ) );
		}

		VkPipelineRenderingCreateInfo renderingInfo{};
		renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
		renderingInfo.colorAttachmentCount = SafeCast<uint32>( colorAttachmentFormats.size( ) );
		renderingInfo.pColorAttachmentFormats = colorAttachmentFormats.empty( ) ? nullptr : colorAttachmentFormats.data( );
		renderingInfo.depthAttachmentFormat = VK_FORMAT_D32_SFLOAT;
		renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;

		auto vkLayout = setup_pipeline_layout( info.m_Layout );

		if (vkLayout == VK_NULL_HANDLE) {
			return Result<VulkanPipeline>::Failure(
				FormatString( "vkCreatePipelineLayout failure" )
			);
		}
		pipeline.m_VkLayout = vkLayout;

		auto assemblyState = setup_assembly_info( info.m_AssemblyPass );
		pipInfo.pInputAssemblyState = &assemblyState;

		auto rasterizationState = setup_rasterizer_info( info.m_RasterizationPass );
		pipInfo.pRasterizationState = &rasterizationState;

		auto colorBlendState = setup_color_blend_info( info.m_ColorBlendPass );
		pipInfo.pColorBlendState = &colorBlendState;

		auto msState = setup_multisample_info( info.m_MultisamplePass );
		pipInfo.pMultisampleState = &msState;

		auto vertexInputState = setup_vertex_input_info( info.m_VertexInputPass );
		pipInfo.pVertexInputState = &vertexInputState;

		auto depthState = setup_depth_stencil_info( info.m_DepthStencilPass );
		pipInfo.pDepthStencilState = &depthState;

		auto shaderStages = setup_shader_modules( info );
		if (shaderStages.empty()) {
			vkDestroyPipelineLayout(m_RenderDevice().m_LogicalDevice, pipeline.m_VkLayout, nullptr);
			pipeline.m_VkLayout = VK_NULL_HANDLE;
			return Result<VulkanPipeline>::Failure("No pipeline shaders could be loaded.");
		}
		const bool hasInvalidShader = std::any_of(
			shaderStages.begin( ), shaderStages.end( ),
			[]( const VkPipelineShaderStageCreateInfo& stage ) { return stage.module == VK_NULL_HANDLE; }
		);
		if (hasInvalidShader) {
			for (const auto& stage : shaderStages) {
				if (stage.module != VK_NULL_HANDLE)
					vkDestroyShaderModule( m_RenderDevice( ).m_LogicalDevice, stage.module, nullptr );
			}
			vkDestroyPipelineLayout( m_RenderDevice( ).m_LogicalDevice, pipeline.m_VkLayout, nullptr );
			pipeline.m_VkLayout = VK_NULL_HANDLE;
			return Result<VulkanPipeline>::Failure( "Failed to load one or more pipeline shaders." );
		}
		pipInfo.stageCount = shaderStages.size( );
		pipInfo.pStages = shaderStages.data( );

		pipInfo.pNext = &renderingInfo;
		pipInfo.pViewportState = &viewportState;
		pipInfo.layout = pipeline.m_VkLayout;

		const VkResult pipResult =
			vkCreateGraphicsPipelines(
				m_RenderDevice( ).m_LogicalDevice,
				VK_NULL_HANDLE,
				1,
				&pipInfo,
				nullptr,
				&pipeline.m_VkPipeline
			);

		if (pipResult != VK_SUCCESS) {
			return Result<VulkanPipeline>::Failure(
				FormatString( "vkCreateGraphicsPipeline failure (VkResult: {})", static_cast<int32>(pipResult) )
			);
		}

		for (auto& shader : shaderStages) {
			vkDestroyShaderModule( m_RenderDevice( ).m_LogicalDevice, shader.module, nullptr );
		}

		return pipeline;

	}




	//=======================================================//
	// Private
	//=======================================================//

	auto PipelineFactory::setup_rasterizer_info( const RasterizationPass& info ) const noexcept -> VkPipelineRasterizationStateCreateInfo {

		VkPipelineRasterizationStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
		vkInfo.rasterizerDiscardEnable = VK_FALSE;
		vkInfo.cullMode = ToVk( info.m_CullMode );
		vkInfo.frontFace = ToVk( info.m_FrontFace );
		vkInfo.polygonMode = ToVk( info.m_PolygonMode );
		vkInfo.lineWidth = info.m_WireframeWidth;
		vkInfo.depthClampEnable = VK_FALSE;

		if (info.m_DepthBiasEnabled) {
			vkInfo.depthClampEnable = VK_TRUE;
			vkInfo.depthBiasConstantFactor = info.m_DepthBiasConstant;
			vkInfo.depthBiasSlopeFactor = info.m_DepthBiasSlope;
			vkInfo.depthBiasClamp = info.m_DepthBiasClamp;
		}

		return vkInfo;

	}
	auto PipelineFactory::setup_color_blend_info( const ColorBlendPass& info ) const noexcept -> VkPipelineColorBlendStateCreateInfo {

		const uint32 numColorAttachments = SafeCast<uint32>( info.m_Attachments.size( ) );
		static std::vector<VkPipelineColorBlendAttachmentState> colorAttachments{};
		colorAttachments.clear( );
		colorAttachments.resize( numColorAttachments );

		for (uint32 i = 0; i < numColorAttachments; i++) {

			auto& attachment = colorAttachments[ i ];
			const auto& attachmentInfo = info.m_Attachments[ i ];
			attachment.blendEnable = attachmentInfo.m_BlendEnabled ? VK_TRUE : VK_FALSE;
			attachment.srcColorBlendFactor = ToVk( attachmentInfo.m_SrcColorBlendFactor );
			attachment.dstColorBlendFactor = ToVk( attachmentInfo.m_DstColorBlendFactor );
			attachment.srcAlphaBlendFactor = ToVk( attachmentInfo.m_SrcAlphaBlendFactor );
			attachment.dstAlphaBlendFactor = ToVk( attachmentInfo.m_DstAlphaBlendFactor );
			attachment.colorBlendOp = ToVk( attachmentInfo.m_ColorBlendOp );
			attachment.alphaBlendOp = ToVk( attachmentInfo.m_AlphaBlendOp );
			attachment.colorWriteMask = ToVk( attachmentInfo.m_ColorMask );

		}

		VkPipelineColorBlendStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
		vkInfo.attachmentCount = numColorAttachments;
		vkInfo.pAttachments = numColorAttachments <= 0 ? nullptr : colorAttachments.data( );
		vkInfo.blendConstants[ 0 ] = info.m_BlendConstants.m_R;
		vkInfo.blendConstants[ 1 ] = info.m_BlendConstants.m_G;
		vkInfo.blendConstants[ 2 ] = info.m_BlendConstants.m_B;
		vkInfo.blendConstants[ 3 ] = info.m_BlendConstants.m_A;
		vkInfo.logicOpEnable = VK_FALSE;

		return vkInfo;

	}
	auto PipelineFactory::setup_multisample_info( const MultisamplePass& info ) const noexcept -> VkPipelineMultisampleStateCreateInfo {

		VkPipelineMultisampleStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
		vkInfo.alphaToOneEnable = info.m_AlphaToOne ? VK_TRUE : VK_FALSE;
		vkInfo.alphaToCoverageEnable = info.m_AlphaToCoverage ? VK_TRUE : VK_FALSE;
		vkInfo.rasterizationSamples = ToVk( info.m_SampleCount );

		return vkInfo;

	}
	auto PipelineFactory::setup_assembly_info( const AssemblyPass& info ) const noexcept -> VkPipelineInputAssemblyStateCreateInfo {

		VkPipelineInputAssemblyStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
		vkInfo.topology = ToVk( info.m_Topology );
		vkInfo.primitiveRestartEnable = info.m_PrimitiveRestart;

		return vkInfo;

	}
	auto PipelineFactory::setup_vertex_input_info( const VertexInputPass& info ) const noexcept -> VkPipelineVertexInputStateCreateInfo {

		usize numAttributes = info.m_Attributes.size( );
		static std::vector<VkVertexInputAttributeDescription> attributes{};
		attributes.clear( );
		attributes.resize( numAttributes );

		for (uint32 i = 0; i < numAttributes; i++) {

			auto& vkAttr = attributes[ i ];
			const auto& attrInfo = info.m_Attributes[ i ];

			vkAttr.binding = attrInfo.m_Binding;
			vkAttr.format = ToVk( attrInfo.m_Format );
			vkAttr.location = attrInfo.m_Location;
			vkAttr.offset = attrInfo.m_Offset;

		}

		usize numBindings = info.m_Bindings.size( );
		static std::vector<VkVertexInputBindingDescription> bindings{};
		bindings.clear( );
		bindings.resize( numBindings );

		for (uint32 i = 0; i < numBindings; i++) {

			auto& vkBinding = bindings[ i ];
			const auto& bindingInfo = info.m_Bindings[ i ];

			vkBinding.binding = bindingInfo.m_Binding;
			vkBinding.inputRate = bindingInfo.m_Instanced ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX;
			vkBinding.stride = bindingInfo.m_Stride;

		}


		VkPipelineVertexInputStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
		vkInfo.vertexAttributeDescriptionCount = numAttributes;
		vkInfo.pVertexAttributeDescriptions = attributes.data( );
		vkInfo.vertexBindingDescriptionCount = numBindings;
		vkInfo.pVertexBindingDescriptions = bindings.data( );

		return vkInfo;

	}
	auto PipelineFactory::setup_depth_stencil_info( const DepthStencilPass& info ) const noexcept -> VkPipelineDepthStencilStateCreateInfo {

		VkPipelineDepthStencilStateCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;

		vkInfo.depthTestEnable = info.m_DepthTestEnabled ? VK_TRUE : VK_FALSE;
		vkInfo.depthWriteEnable = info.m_DepthWriteEnabled ? VK_TRUE : VK_FALSE;
		vkInfo.depthCompareOp = ToVk( info.m_CompareOp );

		vkInfo.stencilTestEnable = info.m_StencilTestEnabled ? VK_TRUE : VK_FALSE;

		const auto setupStencilOpState = []( const StencilOpState& state ) noexcept -> VkStencilOpState {

			VkStencilOpState vkState{};
			vkState.failOp = ToVk( state.m_FailOp );
			vkState.passOp = ToVk( state.m_PassOp );
			vkState.depthFailOp = ToVk( state.m_DepthFailOp );
			vkState.compareOp = ToVk( state.m_CompareOp );
			vkState.compareMask = state.m_CompareMask;
			vkState.writeMask = state.m_WriteMask;
			vkState.reference = state.m_Reference;

			return vkState;

			};

		vkInfo.front = setupStencilOpState( info.m_FrontStencil );
		vkInfo.back = setupStencilOpState( info.m_BackStencil );

		vkInfo.depthBoundsTestEnable = info.m_DepthBoundsTestEnabled ? VK_TRUE : VK_FALSE;
		vkInfo.minDepthBounds = info.m_MinDepthBounds;
		vkInfo.maxDepthBounds = info.m_MaxDepthBounds;

		return vkInfo;

	}
	auto PipelineFactory::setup_pipeline_layout( const PipelineLayout& info ) const noexcept -> VkPipelineLayout {

		std::vector<VkDescriptorSetLayout> vkSets{};
		if (!info.m_ResourceLayouts.empty( )) {

			vkSets.reserve( info.m_ResourceLayouts.size( ) );

			for (const auto set : info.m_ResourceLayouts) {
				LUM_ASSERT(
					m_RenderDevice( ).m_ResourceLayouts.Contains( set ),
					"Invalid ResourceLayout given while creating pipeline layout"
				);
				vkSets.push_back( m_RenderDevice( ).m_ResourceLayouts[ set ].m_VkLayout );
			}
		}

		usize pushConstantsCount = info.m_PushConstantRanges.size( );
		std::vector<VkPushConstantRange> vkRanges{};
		vkRanges.resize( pushConstantsCount );

		usize maxSize = 0;
		for (usize i = 0; i < pushConstantsCount; i++) {

			auto& vkInfo = vkRanges[ i ];
			const auto& nativeInfo = info.m_PushConstantRanges[ i ];

			LUM_ASSERT( nativeInfo.m_Size > 0, "Invalid push constant range size" );
			LUM_ASSERT( nativeInfo.m_Offset % 4 == 0, "Invalid push constant offset alignment" );
			LUM_ASSERT( nativeInfo.m_Size % 4 == 0, "Invalid push constant size alignment" );
			LUM_ASSERT( nativeInfo.m_ShaderStageFlags != 0, "Invalid shader stage flag" );

			vkInfo.stageFlags = ToVk( nativeInfo.m_ShaderStageFlags );
			vkInfo.size = nativeInfo.m_Size;
			vkInfo.offset = nativeInfo.m_Offset;

			maxSize = std::max( maxSize, nativeInfo.m_Offset + nativeInfo.m_Size );

		}

		LUM_ASSERT(
			maxSize <= m_RenderDevice( ).m_Adapter.m_Properties.limits.maxPushConstantsSize,
			"Push constants buffer overflow"
		);



		VkPipelineLayoutCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		vkInfo.pushConstantRangeCount = pushConstantsCount;
		vkInfo.pPushConstantRanges = pushConstantsCount > 0 ? vkRanges.data( ) : nullptr;
		vkInfo.setLayoutCount = vkSets.size( );
		vkInfo.pSetLayouts = vkSets.size( ) > 0 ? vkSets.data( ) : nullptr;

		VkPipelineLayout layout = VK_NULL_HANDLE;

		const VkResult result = vkCreatePipelineLayout(
			m_RenderDevice( ).m_LogicalDevice,
			&vkInfo,
			nullptr,
			&layout
		);

		if (result != VK_SUCCESS) {
			LUM_LOG_ERROR( "Failed to create Vulkan Pipeline Layout: {}", static_cast<int32>(result) );
			return VK_NULL_HANDLE;
		}

		return layout;

	}

	auto PipelineFactory::setup_shader_modules( const PipelineCreateInfo& info ) noexcept -> std::vector<VkPipelineShaderStageCreateInfo> {

		usize numShaderInfos = info.m_ShaderInfos.size( );
		LUM_ASSERT( numShaderInfos <= t_EnumCount<ShaderStageFlag>, "Too much shader create infos in PipelineCreateInfo (MAX IS 5)" );

		if (numShaderInfos == 0) {
			LUM_LOG_WARN( "Couldn't create shader modules: There are 0 shader infos in pipeline." );
			return {};
		}

		std::vector<VkPipelineShaderStageCreateInfo> shaderStages{};

		m_EntryPointNames.Clear( );

		std::array<bool, t_EnumCount<ShaderStageFlag>> shaderSlots{};
		for (auto& shaderInfo : info.m_ShaderInfos) {

			auto shaderIndex = ToUnderlyingEnum( shaderInfo.m_Stage );
			auto isOccupied = shaderSlots[ shaderIndex ];

			if (isOccupied) {
				LUM_LOG_WARN( "Shader stage slot {} is already occupied, skipping shader '{}'", shaderIndex, shaderInfo.m_Path.ToString( ) );
				continue;
			}

			VkShaderModule vkModule = VK_NULL_HANDLE;
			String entryPointName{};

			if (ToLower( shaderInfo.m_Path.Extension( ) ).ends_with( ".spv" )) {

				auto binary = FileSystem::ReadBinaryFile( shaderInfo.m_Path );
				if (!binary) {
					LUM_LOG_WARN( "Failed to read SPIR-V file: {}", binary.GetError( ) );
					continue;
				}

				auto res = create_shader_module( binary.ValueRef( ) );
				if (!res) {
					LUM_LOG_WARN( "Shader creation failed: {}, skipping shader.", res.GetError( ) );
					continue;
				}

				vkModule = res.ValueRef( );
				entryPointName = shaderInfo.m_EntryPoint;
			}
			else {

				// Compile shader if it isn't SPIR-V binary
				CompileShaderFileInfo compileInfo{};
				compileInfo.m_Context = m_CompileContext;
				compileInfo.m_EntryPoint = shaderInfo.m_EntryPoint;
				compileInfo.m_ShaderPath = shaderInfo.m_Path;

				auto compiledShader = m_ShaderCompiler.CompileShader( compileInfo );
				if (compiledShader.m_Bytecode.empty( )) {
					continue;
				}

				auto res = create_shader_module( compiledShader.m_Bytecode );
				if (!res) {
					LUM_LOG_WARN( "Shader creation failed: {}, skipping shader.", res.GetError( ) );
					continue;
				}

				vkModule = res.ValueRef( );
				entryPointName = std::move( compiledShader.m_EntryPoint );
			}

			m_EntryPointNames.PushBack( std::move( entryPointName ) );

			VkPipelineShaderStageCreateInfo vkInfo{};
			vkInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
			vkInfo.pName = m_EntryPointNames.Back( ).c_str( );
			vkInfo.module = vkModule;
			vkInfo.stage = ToVk( shaderInfo.m_Stage );

			shaderStages.push_back( vkInfo );
			shaderSlots[ shaderIndex ] = true;

		}

		return shaderStages;

	}

	auto PipelineFactory::create_shader_module( const std::vector<uint8>& bytecode ) const noexcept -> Result<VkShaderModule> {

		if (bytecode.empty( )) {
			return Result<VkShaderModule>::Failure( "Bytecode is empty" );
		}

		VkShaderModuleCreateInfo vkInfo{};
		vkInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
		vkInfo.pCode = reinterpret_cast<const uint32*>(bytecode.data( ));
		vkInfo.codeSize = bytecode.size( );

		VkShaderModule module = VK_NULL_HANDLE;

		auto result = vkCreateShaderModule( m_RenderDevice( ).m_LogicalDevice, &vkInfo, nullptr, &module );

		if (result != VK_SUCCESS) {
			return Result<VkShaderModule>::Failure(
				FormatString( "VkResult: {}", static_cast<int32>(result) )
			);
		}

		return module;
	}

} // namespace lum::rhi::vk
