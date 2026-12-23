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

#include <QApplication>
#include <QMainWindow>

#include "Core/Utils/EditorCamera.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Widgets/Viewport.hpp"
#include "CreateInfo.hpp"
#include "EditorPch.hpp"
#include "Engine.hpp"
#include "Platform/QtInputProvider.hpp"
#include "Core/Widgets/Console.hpp"
#include "Core/Widgets/SceneHierarchy.hpp"

namespace lum::editor {

	class Editor {
	public:

		Editor(int argc, char* argv[]) : m_QApp(argc, argv) {}

		void Initialize();
		void Run();
		void Finalize();

	private:

		QApplication m_QApp;
		Engine m_Engine{};
		EditorCamera m_EditorCamera{};

		QMainWindow* m_QWindow = nullptr;
		QLabel* m_QLabel = nullptr;

		ViewportWidget m_Viewport{};
		ConsoleWidget m_Console{};
		SceneHierarchyWidget m_SceneHierarchy{};

		OwningPtr<QtInputProvider> m_InputProvider = nullptr;

		void setup_viewport(EngineCreateInfo& info);

	};

}