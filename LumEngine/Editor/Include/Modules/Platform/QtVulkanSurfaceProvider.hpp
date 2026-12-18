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

class QWindow;

namespace lum::editor {

	class QtVulkanSurfaceProvider : public IVulkanSurfaceProvider {
	public:

		explicit QtVulkanSurfaceProvider( QWindow* window );
		VkSurfaceKHR CreateSurface( VkInstance instance ) const override;

	private:

		SafePtr<QWindow> m_Window = nullptr;

	};

} // namespace lum::editor