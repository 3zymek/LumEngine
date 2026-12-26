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

#include "Scene/SceneManager.hpp"
#include "Core/CoreDefines.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Ecs/TransformSystem.hpp"

namespace lum {

	class RenderModule;
	class AudioModule;
	namespace ev { class EventBus; }

	// Owns the scene manager and wires it up with all engine subsystems.
	class LUM_API SceneModule {
	public:

		explicit SceneModule(ev::EventBus& eventBus) noexcept;

		SceneManager m_SceneMgr;

	};

} // namespace lum