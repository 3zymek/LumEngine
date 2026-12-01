#pragma once
#include <vulkan/vulkan_core.h>

namespace lum::rhi::vk {

	// Native graphics pipeline and its compatible Vulkan pipeline layout.
	struct VulkanPipeline {

		VkPipeline m_VkPipeline = VK_NULL_HANDLE;
		VkPipelineLayout m_VkLayout = VK_NULL_HANDLE;

	};

} // namespace lum::rhi::vk
