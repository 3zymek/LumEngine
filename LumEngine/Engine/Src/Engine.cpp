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

#include "Core/CoreTypes.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "CreateInfo.hpp"
#include "Engine.hpp"
#include "Ecs/TransformSystem.hpp"
#include "RenderModule.hpp"
#include "SceneModule.hpp"
#include "Scene/Scene.hpp"

namespace lum {

	//=======================================================//
	// Public
	//=======================================================//

	Engine::Engine() : m_SceneModule(m_EventBus) {}

	void Engine::Initialize(EngineCreateInfo& info) {

		ResourceLoader::SetRoot(LUM_INTERNAL_ASSETS_DIR);
		ResourceLoader::SetEngineIncludeRoot(LUM_ENGINE_INCLUDE_DIR);
		ResourceLoader::SetProjectRoot(info.m_General.m_ProjectDir);

		m_AudioModule.Initialize(m_EventBus);
		m_Platform.Initialize(info, m_EventBus);

		{
			RenderModuleCreateInfo desc{
				.m_RenderDevice = m_Platform.m_RenderDevice.Ref(),
				.m_EventBus = m_EventBus
			};
			m_RenderModule.Initialize(desc);
		}

	}

	void Engine::SetScene(const Path& path) {
		m_SceneModule.m_SceneMgr.SetScene(path);
	}

	void Engine::BeginFrame() {

		m_FrameStart = Clock::now();

		if (m_Platform.m_Window.HasValue())
			m_Platform.m_Window.Value().Update();

		m_EventBus.FlushEvents();

		m_RenderModule.m_Renderer.BeginFrame();

	}

	void Engine::EndFrame() {

		m_RenderModule.m_RenderingSystem.Update(m_SceneModule.m_SceneMgr.GetCurrentScene());
		m_RenderModule.m_Renderer.EndFrame();

		if (m_MaxFps > 0) {

			const auto frameTime = Clock::now() - m_FrameStart;
			const auto targetFrameTime = std::chrono::duration<double>(1.0 / m_MaxFps);

			if (frameTime < targetFrameTime) {
				std::this_thread::sleep_until(m_FrameStart + targetFrameTime);
			}

		}

		m_DeltaTime = std::chrono::duration<float64>(Clock::now() - m_LastDelta).count();
		m_LastDelta = Clock::now();

	}

	void Engine::Tick() {

		auto scene = m_SceneModule.m_SceneMgr.GetCurrentScene();

		if (scene) {
			TransformSystem::Update(scene.Ref());
			m_AudioModule.m_AudioMgr.UpdateInstances(scene().GetECS());
		}

		m_AudioModule.m_AudioDevice().SubmitFrame();

	}

	void Engine::Finalize() {
		m_Platform.Finalize();
	}

	auto Engine::GetDeltaTime() const noexcept -> float64 {
		return m_DeltaTime;
	}

	auto Engine::GetEventBus() noexcept -> ev::EventBus& {
		return m_EventBus;
	}

	auto Engine::GetRenderer() noexcept -> render::Renderer& {
		return m_RenderModule.m_Renderer;
	}

	auto Engine::GetCurrentScene() noexcept -> SafePtr<Scene> {
		return m_SceneModule.m_SceneMgr.GetCurrentScene();
	}

} // namespace lum
