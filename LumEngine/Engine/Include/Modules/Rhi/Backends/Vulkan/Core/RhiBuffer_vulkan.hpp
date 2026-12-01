#pragma once

#include <Vulkan/vulkan_core.h>

#include "Rhi/Interfaces/Core/RhiBuffer.hpp"

namespace lum::rhi::vk {

	// Vulkan allocation paired with the RHI properties needed for resource management.
	struct VulkanBuffer {

		// Usage flags and logical byte size provided when the buffer was created.
		BufferInfo m_RuntimeInfo{};

		// Native buffer object and the memory allocation bound to it.
		VkBuffer m_VkBuffer{};
		VkDeviceMemory m_VkMemory{};

		// Requirements reported by Vulkan and used to select compatible device memory.
		VkMemoryRequirements m_VkMemoryRequirements{};

	};

} // namespace lum::rhi::vk
