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
#include <QKeyEvent>

// Header file impl
#include "Core/Utils/DragFloat.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Utils/LogMacros.hpp"


namespace lum::editor {

    DragFloat::DragFloat( QWidget* parent, const DragFloatConfig& config )
        : QWidget( parent ) {

        setFocusPolicy( Qt::StrongFocus );
        m_Config = config;

    }

    void DragFloat::paintEvent( QPaintEvent* event ) {

        QPainter painter( this );

        painter.setRenderHint( QPainter::Antialiasing );

        painter.setBrush( palette( ).base( ) );
        painter.setPen( palette( ).color( hasFocus( ) ? QPalette::Highlight : QPalette::Midlight ) );
        painter.drawRoundedRect( QRectF( rect( ) ).adjusted( 0.5, 0.5, -0.5, -0.5 ), 3.0, 3.0 );

        painter.setPen( palette( ).color( QPalette::Text ) );
        painter.drawText(
            rect( ),
            Qt::AlignCenter,
            QString::number( m_Value, 'f', 3 )
        );

    }

    void DragFloat::mousePressEvent( QMouseEvent* event ) {

        if (event->button( ) != Qt::LeftButton) {
            QWidget::mousePressEvent( event );
            return;
        }

        setFocus( );

        m_Dragged = true;
        m_LastMouseX = static_cast<float32>(event->position( ).x( ));

        event->accept( );

    }

    void DragFloat::mouseMoveEvent( QMouseEvent* event ) {

        if (!m_Dragged) {
            QWidget::mouseMoveEvent( event );
            return;
        }

        const float32 mouseX = static_cast<float32>(event->position( ).x( ));

        update_value_from_mouse( mouseX );

        m_LastMouseX = mouseX;

        event->accept( );

    }

    void DragFloat::mouseReleaseEvent( QMouseEvent* event ) {

        if (event->button( ) != Qt::LeftButton) {
            QWidget::mouseReleaseEvent( event );
            return;
        }

        m_Dragged = false;
        m_PrecisionMode = false;

        event->accept( );

    }

    void DragFloat::wheelEvent( QWheelEvent* event ) {

        const float32 wheelDelta = static_cast<float32>(event->angleDelta( ).y( )) / 120.0f;

        m_DragSpeed += wheelDelta * 0.1f;
        m_DragSpeed = std::clamp( m_DragSpeed, 0.01f, 10.0f );

        event->accept( );

    }

    void DragFloat::keyPressEvent( QKeyEvent* event ) {

        if (m_Dragged && event->key( ) == Qt::Key_Control) {
            m_PrecisionMode = true;
            event->accept( );
            return;
        }

        QWidget::keyPressEvent( event );

    }

    void DragFloat::keyReleaseEvent( QKeyEvent* event ) {

        if (event->key( ) == Qt::Key_Control) {
            m_PrecisionMode = false;
            event->accept( );
            return;
        }

        QWidget::keyReleaseEvent( event );

    }

    void DragFloat::SetValue( const float32 value ) {
        
        if (m_Value == value)
            return;

        m_Value = value;

        update( );

        emit ValueChanged( value );

    }

    float32 DragFloat::GetValue( ) const noexcept {
        return float32( m_Value );
    }

    void DragFloat::SetConfig( const DragFloatConfig& config ) {
        m_Config = config;
    }

    const DragFloatConfig& DragFloat::GetConfig( ) const noexcept {
        return m_Config;
    }

    void DragFloat::update_value_from_mouse( float32 x ) {

        const float32 deltaX = x - m_LastMouseX;

        const float32 precisionMultiplier = m_PrecisionMode ? 0.1f : 1.0f;

        const float32 sensitivity = m_DragSpeed * precisionMultiplier;

        SetValue( m_Value + deltaX * sensitivity );

    }
}
