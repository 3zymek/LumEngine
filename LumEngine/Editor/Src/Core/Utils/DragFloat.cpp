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

#include <QWidget>
#include <QPaintEvent>
#include <QMouseEvent>

// Header file impl
#include "Core/Utils/DragFloat.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Utils/LogMacros.hpp"

namespace lum::editor {

	DragFloat::DragFloat( QWidget* parent ) : QWidget( parent ) {

	}

	void DragFloat::paintEvent( QPaintEvent* event ) {

		QPainter painter( this );

		painter.setBrush( Qt::white );
		painter.setPen( Qt::NoPen );

		QRect rect{};
		rect.setWidth(width( ));
		rect.setHeight( height( ) );
		
		painter.drawRect( rect );

	}

	void DragFloat::mousePressEvent( QMouseEvent* event ) {

		if (event->button( ) != Qt::LeftButton)
			return;

		m_Dragged = true;

		m_LastPos = static_cast<float32>(event->pos( ).x( ));

	}

	void DragFloat::mouseMoveEvent( QMouseEvent* event ) {

		if (!m_Dragged)
			return;

		update_value_from_mouse(
			static_cast<float32>(event->pos( ).x( ))
		);

		m_LastPos = static_cast<float32>(event->pos( ).x( ));

	}

	void DragFloat::mouseReleaseEvent( QMouseEvent* event ) {

		if (event->button( ) != Qt::LeftButton)
			return;

		m_Dragged = false;

	}

	void DragFloat::SetValue( const float32 value ) {

		if (m_Value == value)
			return;

		m_Value = value;

		update( );

		emit ValueChanged( value );

		LUM_LOG_INFO( "{}", m_Value );

	}

	void DragFloat::update_value_from_mouse( float32 x ) {

		float32 d = (m_LastPos - x) * m_DragSpeed;

		SetValue( 
			m_Value - d 
		);

	}

}