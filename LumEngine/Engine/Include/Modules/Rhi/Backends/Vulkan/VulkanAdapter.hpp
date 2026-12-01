#pragma once

#include <vector>

#include <Vulkan/vulkan_core.h>

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Utils/TypeUtils.hpp"
#include "Rhi/Interfaces/RhiAdapter.hpp"

namespace lum::rhi::vk {

	// Surface capabilities and presentation modes queried for a Vulkan adapter.
	class VulkanSurfaceSupport {
	public:

		VkSurfaceCapabilitiesKHR		m_Capabilities{};
		std::vector<VkSurfaceFormatKHR> m_Formats{};
		std::vector<VkPresentModeKHR>	m_PresentModes{};

		// Selects a supported format for swapchain images.
		LUM_NODISCARD VkSurfaceFormatKHR SelectSurfaceFormat( ) const noexcept;
		// Selects a presentation mode from those supported by the surface.
		LUM_NODISCARD VkPresentModeKHR SelectPresentMode( ) const noexcept;

	};

	// Queue-family indices selected for graphics, presentation and compute work.
	class VulkanQueueFamilies {
	public:

		uint32 m_GraphicsQueueIndex = MaxValue<uint32>( );
		uint32 m_PresentQueueIndex = MaxValue<uint32>( ); // IMPLEMENT PRESENT QUEUE INDEX
		uint32 m_ComputeQueueIndex = MaxValue<uint32>( );

		LUM_NODISCARD constexpr bool HasQueue( uint32 index ) const noexcept {
			return index != MaxValue<uint32>( );
		}

		LUM_NODISCARD constexpr bool IsValid( ) const noexcept {
			return HasQueue( m_GraphicsQueueIndex ) && HasQueue( m_PresentQueueIndex );
		}

	};

	// Physical-device properties retained after Vulkan adapter evaluation.
	class VulkanAdapter {
	public:

		VkPhysicalDevice m_Device = VK_NULL_HANDLE;
		VkPhysicalDeviceFeatures m_Features{};
		VkPhysicalDeviceMemoryProperties m_MemoryProperties{};
		VkPhysicalDeviceProperties m_Properties{};
		VulkanSurfaceSupport m_SurfaceSupport{};
		VulkanQueueFamilies	m_Queues{};
		AdapterDescription m_Desc{};
		uint32 m_Score = 0;

		void QuerySurfaceCapabilities( VkSurfaceKHR surface ) noexcept;

		uint32 FindMemoryType( uint32 typeBits, VkMemoryPropertyFlags properties ) const noexcept;

	};

} // namespace lum::rhi::vk
