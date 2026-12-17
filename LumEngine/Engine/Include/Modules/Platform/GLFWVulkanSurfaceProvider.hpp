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

#include "Core/Utils/SafePtr.hpp"
#include "Platform/VulkanSurfaceProvider.hpp"

class GLFWwindow;

namespace lum {

	class GLFWVulkanSurfaceProvider : public IVulkanSurfaceProvider {
	public:

		explicit GLFWVulkanSurfaceProvider( GLFWwindow* window ) : m_Window( window ) {}
		VkSurfaceKHR CreateSurface( VkInstance instance ) const override;

	private:

		SafePtr<GLFWwindow> m_Window = nullptr;

	};

} // namespace lum