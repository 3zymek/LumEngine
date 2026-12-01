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

#include <source_location>

#include <vulkan/vulkan_core.h>

#include "Core/CoreDefines.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiImage_vulkan.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum::rhi::vk {

	namespace detail {

		// Provides the Vulkan feature chain required by this backend.
		class LogicalDeviceFeatures {
		public:

			LUM_NODISCARD static const LogicalDeviceFeatures& GetStatic() noexcept {
				static LogicalDeviceFeatures val{};
				return val;
			}

			LUM_NODISCARD const void* GetChainHead() const noexcept {
				return &m_11Features;
			}

		private:

			LogicalDeviceFeatures() { create_defaults(); }

			void create_defaults() {

				m_13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
				m_13Features.dynamicRendering = VK_TRUE;
				m_13Features.synchronization2 = VK_TRUE;
				m_13Features.pNext = nullptr;

				m_12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
				m_12Features.descriptorIndexing = VK_TRUE;
				m_12Features.pNext = &m_13Features;

				m_11Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
				m_11Features.shaderDrawParameters = VK_TRUE;
				m_11Features.pNext = &m_12Features;

			}

			VkPhysicalDeviceVulkan13Features m_13Features{};
			VkPhysicalDeviceVulkan12Features m_12Features{};
			VkPhysicalDeviceVulkan11Features m_11Features{};

		};

		// Transition request carrying the desired state and command buffer.
		struct TransitionImageInfo {

			SafePtr<VulkanImage> m_Image = nullptr;
			ImageLayout m_NewLayout = ImageLayout::Undefined;

			VkPipelineStageFlags2 m_NewStage = VK_PIPELINE_STAGE_2_NONE;
			VkAccessFlags2 m_NewAccess = VK_ACCESS_2_NONE;

			VkCommandBuffer m_VkCommandBuffer = VK_NULL_HANDLE;

		};

		// Logs a failed Vulkan result and reports whether the call succeeded.
		LUM_NODISCARD inline bool ResultValidation(const VkResult res, const char* fnName, const std::source_location loc = std::source_location::current()) noexcept {
			if (res != VK_SUCCESS) {
				LUM_LOG_ERROR(
					"Vulkan error: '{}' failed with VkResult: {}\n  -> At {}:{}",
					fnName,
					static_cast<int32>(res),
					loc.file_name(),
					loc.line()
				);
				return false;
			}
			return true;
		}

		// Asserts that a Vulkan call completed successfully.
		inline void ResultAssert(const VkResult res, const char* fnName, const std::source_location loc = std::source_location::current()) noexcept {
			LUM_ASSERT(
				res == VK_SUCCESS,
				"Vulkan error: '{}' failed with VkResult: {}\n  -> At {}:{}",
				fnName,
				static_cast<int32>(res),
				loc.file_name(),
				loc.line()
			);
		}

#		define LUM_VK_RESULT_CHECK(call) \
			lum::rhi::vk::detail::ResultValidation( call, #call )

#		define LUM_VK_RESULT_ASSERT(call) \
			lum::rhi::vk::detail::ResultAssert( call, #call );

	}


} // namespace lum::rhi::vk
