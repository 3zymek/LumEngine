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

#include "Core/Utils/Optional.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "CreateInfo.hpp"
#include "Platform/Window.hpp"
#include "Platform/Input/InputProvider.hpp"

namespace lum {

	namespace rhi { class IRenderDevice; }
	namespace ev { class EventBus; }

	/* @brief Configuration parameters for initializing the platform lifecycle module.
	*
	* Defines external overrides and input bindings for windowing, render context
	* management, and OS event processing.
	*/
	struct PlatformModuleCreateInfo {

		/* @brief Optional external render context override.
		*
		* If provided (non-null), PlatformModule skips creating m_DefaultRenderContext
		* and binds m_ActiveRenderContext directly to this pointer. Leave nullptr to
		* allow the engine to instantiate its default context and create all essentials for rendering.
		*/
		//SafePtr<IRenderContext> m_CustomRenderContext = nullptr;

		/* @brief Optional custom input handling subsystem.
		*
		* Allows overriding the default OS window input polling provider with a
		* user-defined or mock input pipeline.
		*/
		SafePtr<input::IInputProvider> m_CustomInputProvider = nullptr;

	};

	// Owns the OS window and the RHI render device.
	// Must be initialized before any rendering or resource modules.
	class LUM_API PlatformModule {
	public:

		Optional<Window> m_Window = Optional<Window>::Empty();

		OwningPtr<rhi::IRenderDevice> m_RenderDevice = nullptr;
		OwningPtr<input::IInputProvider> m_InputProvider = nullptr;
		OwningPtr<ISurfaceProvider> m_SurfaceProvider = nullptr;

		void Initialize(EngineCreateInfo& info, ev::EventBus& bus);
		void Finalize();

	private:

		template<RenderingBackend tBackend>
		void setup_rendering_context( EngineCreateInfo::Platform& info, ev::EventBus& bus );

	};

} // namespace lum