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

#include <vulkan/vulkan_core.h>

#include "Rhi/Interfaces/Core/RhiImage.hpp"

namespace lum::rhi::vk {

	// Vulkan image allocation with cached state for command synchronization.
	struct VulkanImage {

		// API-independent image properties and currently tracked layout.
		ImageInfo m_RuntimeInfo{};

		// Pipeline stages and access types associated with the tracked image state.
		VkPipelineStageFlags2 m_VkStageMask = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT;
		VkAccessFlags2 m_VkAccessMask = VK_ACCESS_2_NONE;

		// Native image, view used for access, and backing device-memory allocation.
		VkImage m_VkImage = VK_NULL_HANDLE;
		VkImageView m_VkView = VK_NULL_HANDLE;
		VkDeviceMemory m_VkMemory = VK_NULL_HANDLE;

		// False for images owned by an external object such as the swapchain.
		bool m_OwnsImage = true;

	};

} // namespace lum::rhi::vk
