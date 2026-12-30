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

namespace lum::editor {

	// Dragging behavior is implemented separately.
	class DragFloat : public QWidget {

		Q_OBJECT

	public:

		explicit DragFloat( QWidget* parent = nullptr );

	protected:

		void paintEvent( QPaintEvent* event ) override;

		void mousePressEvent( QMouseEvent* event ) override;
		void mouseMoveEvent( QMouseEvent* event ) override;
		void mouseReleaseEvent( QMouseEvent* event ) override;

		void SetValue( const float32 value );

	signals:

		void ValueChanged( const float32 value );

	private:

		float32 m_Value = 0.0f;
		float32 m_DragSpeed = 0.01f;
		bool m_Dragged = false;

		float32 m_ClickedPos = 0.0f;
		float32 m_LastPos = 0.0f;

		void update_value_from_mouse( float32 x );

	};

}
