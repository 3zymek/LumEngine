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

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rendering/Renderer.hpp"
#include "Rendering/RenderSystem.hpp"

namespace lum {

	namespace ev { class EventBus; }

	struct LUM_API RenderModuleCreateInfo {

		rhi::IRenderDevice& m_RenderDevice;
		ev::EventBus& m_EventBus;
		uint32 m_ViewportWidth = 1280;
		uint32 m_ViewportHeight = 720;

	};

	// Owns the renderer and render system.
	// Must be initialized after PlatformModule and ResourceModule.
	class RenderModule {
	public:

		render::Renderer m_Renderer{};
		render::RenderingSystem m_RenderingSystem{};

		void Initialize(const RenderModuleCreateInfo& info);

	};

} // namespace lum