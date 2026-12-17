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

#include <glfw3.h>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Assert.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "CreateInfo.hpp"
#include "Platform/GLFWVulkanSurfaceProvider.hpp"
#include "Platform/Input/Backends/GLFWInputProvider.hpp"
#include "Platform/Input/Input.hpp"
#include "Platform/SurfaceProvider.hpp"
#include "Platform/Window.hpp"
#include "PlatformModule.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiDevice_vulkan.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"

namespace lum {

	//---------------------------------------------------------
	// Private
	//---------------------------------------------------------

	template<>
	void PlatformModule::setup_rendering_context<RenderingBackend::Vulkan>( EngineCreateInfo::Platform& info, ev::EventBus& bus ) {

		m_RenderDevice = OwningPtr<rhi::vk::VulkanDevice>::Create( );
		std::vector<const char*> extensions{};


		rhi::RenderDeviceCreateInfo deviceInfo{};
		deviceInfo.m_InstanceExtensions = extensions;
		deviceInfo.m_EnableValidation = true;
		deviceInfo.m_EventBus = bus;

		// If surface provider isn't set: create native window
		if (!info.m_SurfaceProvider) {

			m_Window = Window{};
			m_Window.Value( ).Initialize( info.m_WindowInfo, bus );

			uint32 count{};
			const char** glfwExtensions = glfwGetRequiredInstanceExtensions( &count );
			extensions = std::vector<const char*>( glfwExtensions, glfwExtensions + count );

			m_SurfaceProvider = OwningPtr<GLFWVulkanSurfaceProvider>::Create( reinterpret_cast<GLFWwindow*>(m_Window.Value( ).GetNativeWindow( )) );
			deviceInfo.m_SurfaceProvider = m_SurfaceProvider;

		}
		else {

			deviceInfo.m_SurfaceProvider = info.m_SurfaceProvider;

		}

		m_RenderDevice( ).Initialize( deviceInfo );

	}

	template<>
	void PlatformModule::setup_rendering_context<RenderingBackend::DirectX12>( EngineCreateInfo::Platform& info, ev::EventBus& bus ) {

	}



	//---------------------------------------------------------
	// Public
	//---------------------------------------------------------

	void PlatformModule::Initialize( EngineCreateInfo& info, ev::EventBus& bus ) {

		auto& platform = info.m_Platform;

		platform.m_WindowInfo.m_Title = info.m_General.m_ApplicationName;

		switch (info.m_Rendering.m_Backend) {
			case RenderingBackend::Vulkan:
			{
				setup_rendering_context<RenderingBackend::Vulkan>( info.m_Platform, bus );
				break;
			}
			case RenderingBackend::DirectX12:
			{
				setup_rendering_context<RenderingBackend::DirectX12>( info.m_Platform, bus );
				break;
			}
		}

		if (info.m_Platform.m_InputProvider) {
			input::detail::SetInputProvider( info.m_Platform.m_InputProvider.Ref( ) );
		}
		else {
			if (!info.m_Platform.m_SurfaceProvider) {
				m_InputProvider = OwningPtr<input::GLFWInputProvider>::Create(
					*static_cast<GLFWwindow*>(m_Window.Value( ).GetNativeWindow( ))
				);
				input::detail::SetInputProvider( m_InputProvider.Ref( ) );
			}
			else {
				LUM_ASSERT( false, "Custom SurfaceProvider requires an explicit InputProvider!" );
			}
		}

	}

	void PlatformModule::Finalize( ) {
		m_RenderDevice( ).Finalize( );
	}

} // namespace lum
