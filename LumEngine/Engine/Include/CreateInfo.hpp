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
#include "Platform/FileSystem/Path.hpp"
#include "Platform/SurfaceProvider.hpp"
#include "Platform/Window.hpp"

namespace lum {

	namespace input { class IInputProvider; }

	enum class RenderingBackend : uint8 {
		Vulkan = 0U,
		DirectX12
	};

	struct EngineCreateInfo {

		struct General {

			Path m_ProjectDir{};
			String m_ProjectName = "MyLumenProject";
			String m_ApplicationName = "MyLumenApp";

		} m_General;

		struct Platform {

			WindowCreateInfo m_WindowInfo{};
			SafePtr<ISurfaceProvider> m_SurfaceProvider = nullptr; // Override if you want engine to not create it's native window
			SafePtr<input::IInputProvider> m_InputProvider = nullptr;

		} m_Platform;

		struct Rendering {

			RenderingBackend m_Backend = RenderingBackend::Vulkan;
			uint32 m_MaxFps = 60;
			//bool m_Vsync = false;

		} m_Rendering;


	};

}