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
#include <QPlainTextEdit>

#include "Core/CoreTypes.hpp"

namespace lum::editor {

    class ConsoleWidget final : public QWidget {

        Q_OBJECT

    public:

        void Initialize();
        void Update();

    private:

        usize m_PreviousLogsCount = 0;
        QPlainTextEdit* m_Content = nullptr;

    };

} // namespace lum::editor