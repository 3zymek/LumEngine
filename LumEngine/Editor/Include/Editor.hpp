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

#include "EditorPch.hpp"
#include "CreateInfo.hpp"
#include "Engine.hpp"
#include "Core/Utils/Logger.hpp"
#include "Core/EditorCamera.hpp"
#include "Core/ViewportWidget.hpp"

namespace lum::editor {

    class Editor {
    public:

        Editor(int argc, char* argv[]) : m_QtApp(argc, argv) {}

        void Initialize();
        void Run();
        void Finalize();

    private:

        QApplication m_QtApp;
        Engine m_Engine{};
        EditorCamera m_EditorCamera{};

        //ViewportWidget m_Viewport{};

        QMainWindow* m_Window = nullptr;
        QLabel* m_Label = nullptr;

    };

}