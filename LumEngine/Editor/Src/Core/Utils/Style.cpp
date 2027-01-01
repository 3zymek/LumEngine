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

// Header impl file
#include "Core/Utils/Style.hpp"

#include <QApplication>
#include <QColor>
#include <QPalette>
#include <QStyle>

namespace lum::editor {

	void Style::SetAppStyle( QApplication& qapp ) {

		qapp.setStyle( "Fusion" );
		QPalette palette = qapp.style( )->standardPalette( );

		const QColor graphite( "#1C1C1C" );
		const QColor canvas( "#151515" );
		const QColor surface( "#302F2B" );
		const QColor text( "#EAE7DE" );
		const QColor muted( "#AAA69A" );
		const QColor gold( "#D8C58B" );
		const QColor disabledText( "#89867C" );

		palette.setColor( QPalette::Window, graphite );
		palette.setColor( QPalette::WindowText, text );
		palette.setColor( QPalette::Base, canvas );
		palette.setColor( QPalette::AlternateBase, QColor( "#242320" ) );
		palette.setColor( QPalette::Text, text );
		palette.setColor( QPalette::PlaceholderText, muted );
		palette.setColor( QPalette::Button, surface );
		palette.setColor( QPalette::ButtonText, text );
		palette.setColor( QPalette::Light, QColor( "#504E47" ) );
		palette.setColor( QPalette::Midlight, QColor( "#403F39" ) );
		palette.setColor( QPalette::Mid, QColor( "#383730" ) );
		palette.setColor( QPalette::Dark, graphite );
		palette.setColor( QPalette::Shadow, QColor( "#101010" ) );
		palette.setColor( QPalette::Highlight, gold );
		palette.setColor( QPalette::HighlightedText, canvas );
		palette.setColor( QPalette::Accent, gold );
		palette.setColor( QPalette::Link, gold );
		palette.setColor( QPalette::LinkVisited, QColor( "#C5A997" ) );
		palette.setColor( QPalette::ToolTipBase, surface );
		palette.setColor( QPalette::ToolTipText, text );
		palette.setColor( QPalette::BrightText, Qt::white );

		palette.setColor( QPalette::Inactive, QPalette::Highlight, QColor( "#AF9F78" ) );
		palette.setColor( QPalette::Disabled, QPalette::WindowText, disabledText );
		palette.setColor( QPalette::Disabled, QPalette::Text, disabledText );
		palette.setColor( QPalette::Disabled, QPalette::ButtonText, disabledText );
		palette.setColor( QPalette::Disabled, QPalette::PlaceholderText, disabledText );
		palette.setColor( QPalette::Disabled, QPalette::Highlight, surface );
		palette.setColor( QPalette::Disabled, QPalette::HighlightedText, disabledText );
		palette.setColor( QPalette::Disabled, QPalette::Accent, disabledText );
		qapp.setPalette( palette );

		qapp.setStyleSheet( QStringLiteral( R"(
			QDockWidget::title {
				background-color: palette(button);
				border-bottom: 1px solid palette(midlight);
				padding: 6px 10px;
			}
			QMainWindow::separator {
				background-color: palette(window);
				width: 5px;
				height: 5px;
			}
			QMainWindow::separator:hover {
				background-color: palette(highlight);
			}
			QFrame#launcherHeader {
				background-color: palette(button);
				border-bottom: 1px solid palette(highlight);
			}
			QFrame#launcherHeader QPushButton {
				padding: 5px 16px;
			}
			QPushButton#launcherCreate {
				background-color: palette(highlight);
				color: palette(highlighted-text);
				border: 1px solid palette(highlight);
				border-radius: 4px;
			}
			QPushButton#launcherCreate:hover, QPushButton#launcherCreate:focus {
				border-color: palette(window-text);
			}
			QPushButton#launcherCreate:pressed {
				background-color: palette(window-text);
			}
			QFrame#launcherInspector {
				border-right: 1px solid palette(midlight);
			}
			QFrame#launcherActionSeparator {
				background-color: palette(midlight);
			}
			QLabel#launcherSectionTitle {
				font-weight: bold;
			}
			QPlainTextEdit#launcherDescription {
				background-color: palette(base);
				border: 1px solid palette(midlight);
				border-radius: 4px;
				padding: 6px;
			}
			QPlainTextEdit#launcherDescription:focus {
				border-color: palette(highlight);
			}
		)" ) );

	}

} // namespace lum::editor
