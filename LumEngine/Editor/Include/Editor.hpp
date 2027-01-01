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

#include "Core/Utils/EditorCamera.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Widgets/Console.hpp"
#include "Core/Widgets/SceneHierarchy.hpp"
#include "Core/Widgets/Viewport.hpp"
#include "Engine.hpp"
#include "Platform/QtInputProvider.hpp"
#include "Core/CoreTypes.hpp"

class QLabel;
class QMainWindow;

namespace lum { struct EngineCreateInfo; }

namespace lum::editor {

	class Editor {
	public:

		Editor( int argc, char* argv[ ] );

		bool Initialize( );
		void Run( );
		void Finalize( );

	private:

		QApplication m_QApp;
		Engine m_Engine{};
		EditorCamera m_EditorCamera{};

		QMainWindow* m_QWindow = nullptr;
		QLabel* m_QLabel = nullptr;

		ViewportWidget m_Viewport = ViewportWidget( m_Engine.GetEventBus( ) );
		ConsoleWidget m_Console{};
		SceneHierarchyWidget m_SceneHierarchy{};

		OwningPtr<QtInputProvider> m_InputProvider = nullptr;

		void set_main_loop( );
		void setup_viewport( EngineCreateInfo& info );
		void create_window( const char* title, uint32 width, uint32 height );
		void setup_window_layout( );

	};

}
