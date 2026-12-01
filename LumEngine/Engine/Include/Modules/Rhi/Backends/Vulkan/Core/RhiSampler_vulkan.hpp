#pragma once

#include <vulkan/vulkan.hpp>

namespace lum::rhi::vk {

    // Native Vulkan sampler stored behind an RHI sampler handle.
    struct VulkanSampler {

        // Vulkan object that defines filtering and address behavior.
        VkSampler m_VkSampler = VK_NULL_HANDLE;

    };

}
