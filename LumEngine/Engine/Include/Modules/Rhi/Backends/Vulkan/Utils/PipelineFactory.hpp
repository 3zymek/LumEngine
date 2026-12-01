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
#pragma once

#include <vector>

#include <vulkan/vulkan_core.h>

#include "Core/Utils/FixedVector.hpp"
#include "Core/Utils/Result.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiPipeline_vulkan.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"
#include "Rhi/Interfaces/Utils/ShaderCompiler.hpp"

namespace lum {

	class Path;

} // namespace lum

namespace lum::rhi {

	struct PipelineCreateInfo;
	class RasterizationPass;
	class ColorBlendPass;
	class MultisamplePass;
	class AssemblyPass;
	class VertexInputPass;
	class PipelineLayout;
	class DepthStencilPass;

} // namespace lum::rhi

namespace lum::rhi::vk {

	class VulkanAdapter;
	class VulkanDevice;

	// Compiles shader stages and creates Vulkan pipelines from RHI descriptions.
	class PipelineFactory {
	public:

		void Initialize( VulkanDevice& device ) noexcept;
		Result<VulkanPipeline> CreatePipeline( const PipelineCreateInfo& info ) noexcept;

	private:

		SafePtr<VulkanDevice> m_RenderDevice = nullptr;
		ShaderCompiler m_ShaderCompiler{};
		CompileContext m_CompileContext{};

		FixedVector<String, t_EnumCount<ShaderStageFlag>> m_EntryPointNames{};

		// Internal PipelineCreator helpers
		auto setup_rasterizer_info( const RasterizationPass& info ) const noexcept -> VkPipelineRasterizationStateCreateInfo;
		auto setup_color_blend_info( const ColorBlendPass& info ) const noexcept -> VkPipelineColorBlendStateCreateInfo;
		auto setup_multisample_info( const MultisamplePass& info ) const noexcept -> VkPipelineMultisampleStateCreateInfo;
		auto setup_assembly_info( const AssemblyPass& info ) const noexcept -> VkPipelineInputAssemblyStateCreateInfo;
		auto setup_vertex_input_info( const VertexInputPass& info ) const noexcept -> VkPipelineVertexInputStateCreateInfo;
		auto setup_depth_stencil_info( const DepthStencilPass& info ) const noexcept -> VkPipelineDepthStencilStateCreateInfo;
		auto setup_pipeline_layout( const PipelineLayout& info ) const noexcept -> VkPipelineLayout;
		auto setup_shader_modules( const PipelineCreateInfo& info ) noexcept -> std::vector<VkPipelineShaderStageCreateInfo>;
		auto create_shader_module( const std::vector<uint8>& bytecode ) const noexcept -> Result<VkShaderModule>;

	};

} // namespace lum::rhi::vk
