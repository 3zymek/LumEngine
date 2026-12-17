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

#include "Rhi/Backends/Vulkan/VulkanPch.hpp"

#include <vulkan/vulkan_core.h>
#include <qwindow.h>

#include "Core/Utils/LogMacros.hpp"
#include "Platform/QtVulkanSurfaceProvider.hpp"

#if defined(_WIN32)

#	define VK_USE_PLATFORM_WIN32_KHR
#	include <qwindowdefs_win.h>
#	include <windows.h>
#	include <volk.h>
#	include <vulkan/vulkan_win32.h>

#elif defined(__APPLE__)

#	import <Cocoa/Cocoa.h>
#	import <QuartzCore/CAMetalLayer.h>
#	define VK_USE_PLATFORM_METAL_EXT
#	include <volk.h>

#endif

namespace lum::editor {

	QtVulkanSurfaceProvider::QtVulkanSurfaceProvider( QWindow* window ) : m_Window( window ) {
		if (m_Window) {
			m_Window( ).create( );
		}
	}

	VkSurfaceKHR QtVulkanSurfaceProvider::CreateSurface( VkInstance instance ) const {
		if (!m_Window || instance == VK_NULL_HANDLE) {
			return VK_NULL_HANDLE;
		}

		VkSurfaceKHR surface = VK_NULL_HANDLE;

#if defined(_WIN32)

		HWND hwnd = reinterpret_cast<HWND>(m_Window( ).winId( ));
		HMODULE exeModule = GetModuleHandleW( nullptr );

		VkWin32SurfaceCreateInfoKHR info{};
		info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
		info.hwnd = hwnd;
		info.hinstance = exeModule;

		if (vkCreateWin32SurfaceKHR( instance, &info, nullptr, &surface ) != VK_SUCCESS) {
			LUM_LOG_FATAL( "Failed to create Windows Qt Vulkan Surface" );
			return VK_NULL_HANDLE;
		}

#elif defined(_APPLE)


#endif

		return surface;

	}

} // namespace lum::editor