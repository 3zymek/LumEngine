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
#include <QColor>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QKeyEvent>

#include "Core/CoreTypes.hpp"

namespace lum::editor {

	enum class DragFloatStyle {
		Square,
		Rounded,
		Pill
	};

	struct DragFloatConfig {
		DragFloatStyle m_Style = DragFloatStyle::Rounded;
		QColor m_BackgroundColor = QColor( 45, 45, 45 );
		QColor m_TextColor = QColor( 230, 230, 230 );
		QColor m_ActiveColor = QColor( 120, 80, 200 );
		float32 m_CornerRadius = 4.0f;
	};

	class DragFloat : public QWidget {

		Q_OBJECT

	public:

		explicit DragFloat( QWidget* parent = nullptr, const DragFloatConfig& config = {} );

		void SetValue( const float32 value );
		float32 GetValue( ) const noexcept;
		void SetConfig( const DragFloatConfig& config );
		const DragFloatConfig& GetConfig( ) const noexcept;

	protected:

		void paintEvent( QPaintEvent* event ) override;

		void mousePressEvent( QMouseEvent* event ) override;
		void mouseMoveEvent( QMouseEvent* event ) override;
		void mouseReleaseEvent( QMouseEvent* event ) override;
		void wheelEvent( QWheelEvent* event ) override;
		void keyPressEvent( QKeyEvent* event ) override;
		void keyReleaseEvent( QKeyEvent* event ) override;

	signals:

		void ValueChanged( const float32 value );

	private:

		float32 m_Value = 0.0f;
		DragFloatConfig m_Config;
		float32 m_DragSpeed = 0.01f;
		bool m_Dragged = false;

		float32 m_LastMouseX = 0.0f;

		bool m_PrecisionMode = false;

		void update_value_from_mouse( float32 x );

	};

}
