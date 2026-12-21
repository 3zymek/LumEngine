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

#include <QWindow>
#include <vulkan/vulkan_core.h>

#include "Core/Utils/Assert.hpp"
#include "Core/Utils/LogMacros.hpp"
#include "Platform/QtVulkanSurfaceProvider.hpp"

#if defined(_WIN32)

#	include <qwindowdefs_win.h>
#	include <volk.h>
#	include <vulkan/vulkan_win32.h>
#	include <windows.h>

#elif defined(__APPLE__)

#	import <AppKit/AppKit.h>
#	import <QuartzCore/CAMetalLayer.h>
#	define VK_USE_PLATFORM_METAL_EXT
#	include <volk.h>
#	include <vulkan/vulkan_metal.h>

#endif

namespace lum::editor {

	QtVulkanSurfaceProvider::QtVulkanSurfaceProvider(QWindow* window) : m_Window(window) {}

	VkSurfaceKHR QtVulkanSurfaceProvider::CreateSurface(VkInstance instance) const {
		if (!m_Window || instance == VK_NULL_HANDLE) {
			return VK_NULL_HANDLE;
		}

		VkSurfaceKHR surface = VK_NULL_HANDLE;

#if defined(_WIN32)

		HWND hwnd = reinterpret_cast<HWND>(m_Window().winId());
		HMODULE exeModule = GetModuleHandleW(nullptr);

		VkWin32SurfaceCreateInfoKHR info{};
		info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
		info.hwnd = hwnd;
		info.hinstance = exeModule;

		auto vkCreateWin32SurfaceKHR_fn = reinterpret_cast<PFN_vkCreateWin32SurfaceKHR>(
			vkGetInstanceProcAddr(instance, "vkCreateWin32SurfaceKHR"));

		LUM_ASSERT(vkCreateWin32SurfaceKHR_fn, "vkCreateWin32SurfaceKHR function pointer not found");

		if (vkCreateWin32SurfaceKHR_fn(instance, &info, nullptr, &surface) != VK_SUCCESS) {
			LUM_LOG_FATAL("Failed to create Windows Qt Vulkan Surface");
			return VK_NULL_HANDLE;
		}

#elif defined(__APPLE__)

		// QWindow::winId() is the native NSView on macOS, not a CAMetalLayer.
		NSView* view = reinterpret_cast<NSView*>(m_Window().winId());
		if (!view) {
			LUM_LOG_ERROR("Qt did not provide a native NSView for the Vulkan surface");
			return VK_NULL_HANDLE;
		}

		[view setWantsLayer:YES];
		CALayer* viewLayer = [view layer];
		CAMetalLayer* metalLayer = nil;
		if ([viewLayer isKindOfClass:[CAMetalLayer class]]) {
			metalLayer = (CAMetalLayer*)viewLayer;
		}
		else {
			metalLayer = [CAMetalLayer layer];
			[view setLayer:metalLayer];
		}
		metalLayer.frame = [view bounds];
		metalLayer.autoresizingMask = kCALayerWidthSizable | kCALayerHeightSizable;
		metalLayer.contentsScale = [view.window backingScaleFactor];

		VkMetalSurfaceCreateInfoEXT info{};
		info.sType = VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT;
		info.pLayer = metalLayer;

		auto vkCreateMetalSurfaceEXT_fn = reinterpret_cast<PFN_vkCreateMetalSurfaceEXT>(
			vkGetInstanceProcAddr(instance, "vkCreateMetalSurfaceEXT")
			);

		if (!vkCreateMetalSurfaceEXT_fn) {
			LUM_LOG_ERROR("vkCreateMetalSurfaceEXT function pointer not found");
			return VK_NULL_HANDLE;
		}

		if (vkCreateMetalSurfaceEXT_fn(instance, &info, nullptr, &surface) != VK_SUCCESS) {
			LUM_LOG_FATAL("Failed to create macOS Qt Vulkan Surface");
			return VK_NULL_HANDLE;
		}


#endif

		return surface;

	}

} // namespace lum::editor
