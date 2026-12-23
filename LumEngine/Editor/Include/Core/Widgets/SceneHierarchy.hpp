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

#include <QWidget>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"

class QTreeWidget;

namespace lum {
    class SceneManager;
}

namespace lum::editor {

    class SceneHierarchyWidget : public QWidget {

        Q_OBJECT

    public:

        void Initialize(SceneManager& mgr);
        void Update();

    private:

        usize m_LastEntityCount = 0;

        QTreeWidget* m_Tree = nullptr;
        SafePtr<SceneManager> m_SceneManager = nullptr;

    };


} // namespace lum::editor
