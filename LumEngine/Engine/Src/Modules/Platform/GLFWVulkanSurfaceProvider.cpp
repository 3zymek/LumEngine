//========= Copyright (C) 2025-present 3zymek, MIT License  ============//
//
// Purpose: GLFW-based OpenGL rendering context implementation.
//
//=============================================================================//

#include <volk.h>
#include <vulkan/vulkan_core.h>
#include <glfw3.h>

#include "Core/Utils/LogMacros.hpp"
#include "Platform/GLFWVulkanSurfaceProvider.hpp"

namespace lum {

	VkSurfaceKHR GLFWVulkanSurfaceProvider::CreateSurface(VkInstance instance) const {

		VkSurfaceKHR surface = VK_NULL_HANDLE;
		const char* glfwError = nullptr;
		const int glfwCode = glfwGetError(&glfwError);

		const VkResult vkResult = glfwCreateWindowSurface(instance, &m_Window(), nullptr, &surface);

		LUM_ASSERT(
			vkResult == VK_SUCCESS,
			"Failed to create VkSurfaceKHR (VkResult={}, glfwCode={}, glfwError={})",
			static_cast<int>(vkResult),
			glfwCode,
			glfwError ? glfwError : "none"
		);
		return surface;

	}

}