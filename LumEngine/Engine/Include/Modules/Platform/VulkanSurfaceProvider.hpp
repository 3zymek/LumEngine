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

#include "Platform/SurfaceProvider.hpp"
#include "Core/CoreDefines.hpp"

namespace lum {

	class LUM_API IVulkanSurfaceProvider : public ISurfaceProvider {
	public:

		virtual ~IVulkanSurfaceProvider( ) = default;
		virtual VkSurfaceKHR CreateSurface( VkInstance instance ) const = 0;

	};

} // namespace lum