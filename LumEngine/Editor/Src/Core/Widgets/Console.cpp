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

#include <QScrollBar>
#include <QPlainTextEdit>

// Header impl file
#include "Core/Widgets/Console.hpp"

#include "Core/Utils/Logger.hpp"

namespace lum::editor {

    void ConsoleWidget::Initialize() {

        m_QTextEdit = new QPlainTextEdit(this);
        m_QTextEdit->setReadOnly(true);
        auto font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        font.setPointSize(15);
        m_QTextEdit->setFont(font);

        auto* layout = new QVBoxLayout(this);

        m_QTextEdit->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        layout->addWidget(m_QTextEdit);

    }

    void ConsoleWidget::Update() {

        auto& logs = Logger::Get().GetLogs();
        usize currentSize = logs.size();

        if (currentSize > m_PreviousLogsCount) {
            for (usize i = m_PreviousLogsCount; i < currentSize; i++) {
                auto& entry = logs[i];
                String result = "";
                result += "[" + entry.m_Time + "]";
                result += " ";
                result += entry.m_Message;

                auto cursor = m_QTextEdit->textCursor();
                cursor.movePosition(QTextCursor::End);

                QTextCharFormat format{};
                switch (entry.m_Severity) {
                case LogSeverityLevel::Debug: {
                    format.setForeground(Qt::darkCyan);
                    break;
                }
                case LogSeverityLevel::Info: {
                    format.setForeground(Qt::darkGray);
                    break;
                }
                case LogSeverityLevel::Warn: {
                    format.setForeground(Qt::yellow);
                    break;
                }
                case LogSeverityLevel::Error: {
                    format.setForeground(Qt::red);
                    break;
                }
                case LogSeverityLevel::Fatal: {
                    format.setForeground(Qt::darkMagenta);
                    break;
                }
                default: {
                    format.setForeground(Qt::darkGray);
                    break;
                }
                }
                cursor.insertText(QString(result.c_str()), format);
                cursor.insertText(QString("\n"));

            }
        }

        QTimer::singleShot(0, [this]() {
            auto scrollBar = m_QTextEdit->verticalScrollBar();
            scrollBar->setValue(scrollBar->maximum());
            }
        );

        m_PreviousLogsCount = currentSize;

    }

} // namespace lum::editor
