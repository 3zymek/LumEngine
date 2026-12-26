//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: Scene management — stores, loads and provides access to active scenes.
//
//=============================================================================//

// Header impl file
#include "Scene/SceneManager.hpp"

#include "Core/Utils/SafePtr.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Scene/Format/SceneDepManager.hpp"
#include "Scene/Format/Tokenizer.hpp"
#include "Ecs/EntityComponentSystem.hpp"
#include "Ecs/Components/Transform.hpp"
#include "Scene/Scene.hpp"
#include "Event/EventBus.hpp"

namespace lum {

	//---------------------------------------------------------
	// Public
	//---------------------------------------------------------

	SceneManager::SceneManager(ev::EventBus& bus) noexcept : m_EventBus(bus) {
		SceneManagerContext ctx{ .m_EventBus = m_EventBus };
		m_SceneDependencyMgr.Initialize(ctx);
	}

	void SceneManager::SetScene(const Path& scenePath) {

		uint64 hash = scenePath.Hash();

		if (!m_Scenes.contains(hash)) {

			LoadScene(scenePath);

		}

		m_CurrentScene = m_Scenes[hash];
		LUM_LOG_INFO("Set current scene: {}", scenePath.ToString());

	}

	void SceneManager::LoadScene(const Path& scenePath) {

		uint64 hash = scenePath.Hash();
		auto content = FileSystem::ReadAllText(scenePath);

		if (!content) {
			LUM_LOG_ERROR("Failed to load scene {}: {}", scenePath.ToString(), content.GetError());
			return;
		}
		if (!fmt::IsValidFormat(scenePath, fmt::FileFormat::Scene)) {
			String str = scenePath.ToString();
			LUM_LOG_ERROR("Invalid scene format: {}", str);
			return;
		}

		fmt::Tokenizer tokenizer;
		auto tokenizeResult = tokenizer.Tokenize(content.ValueRef(), scenePath);
		if (!tokenizeResult) {
			LUM_LOG_ERROR("Failed to tokenize scene '{}': {}", scenePath.ToString(), tokenizeResult.GetError());
			return;
		}

		Scene scene{};
		scene.Initialize(m_EventBus);

		m_SceneDependencyMgr.Deserialize(scene, tokenizer);
		m_Scenes.emplace(hash, std::move(scene));

		LUM_LOG_INFO("Loaded scene: {}", scenePath.ToString());

	}

	void SceneManager::SaveScene(Scene& scene) {

		m_SceneDependencyMgr.Serialize(scene);
		LUM_LOG_INFO("Saved scene: {}", scene.GetScenePath().ToString());

	}

	SafePtr<Scene> SceneManager::GetCurrentScene() {
		if (m_CurrentScene != nullptr)
			return m_CurrentScene;
		return nullptr;
	}

}
