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

#include <chrono>

#include "AudioModule.hpp"
#include "CreateInfo.hpp"
#include "PlatformModule.hpp"
#include "RenderModule.hpp"
#include "SceneModule.hpp"

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Event/EventBus.hpp"
#include "Core/Utils/SafePtr.hpp"

namespace lum {

	class Path;
	class Scene;

	class LUM_API Engine final {
	public:

		Engine();

		void Initialize(EngineCreateInfo& info);
		void SetScene(const Path& path);
		void BeginFrame();
		void EndFrame();
		void Tick();
		void Finalize();

		auto GetDeltaTime() const noexcept -> float64;
		auto GetEventBus() noexcept -> ev::EventBus&;
		auto GetRenderer() noexcept -> render::Renderer&;
		auto GetCurrentScene() noexcept -> SafePtr<Scene>;

	private:

		using Clock = std::chrono::steady_clock;

		Clock::time_point m_FrameStart{};
		Clock::time_point m_LastDelta = Clock::now();

		float64 m_DeltaTime = 0.0;
		uint32 m_MaxFps = 300;

		// Initialization order
		ev::EventBus	m_EventBus{};
		AudioModule		m_AudioModule{};
		PlatformModule	m_Platform{};
		RenderModule	m_RenderModule{};
		SceneModule		m_SceneModule;

	};

} // namespace lum