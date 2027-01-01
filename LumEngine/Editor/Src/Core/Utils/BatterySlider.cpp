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

#include <QPainter>
#include <QWidget>

// Header impl file
#include "Core/Utils/BatterySlider.hpp"

#include "Core/Math/MathUtils.hpp"

namespace lum::editor {

	BatterySlider::BatterySlider(
		QWidget* parent,
		float32 min,
		float32 max,
		float32 value,
		const BatterySliderConfig& config
	) : QWidget( parent ), m_Min( min ), m_Max( max ), m_Value( value ), m_Config( config ) {



	}

	void BatterySlider::paintEvent( QPaintEvent* event ) {

		QPainter painter( this );

		painter.setRenderHint( QPainter::Antialiasing );

		const float32 t = m_Max > m_Min
			? std::clamp( (m_Value - m_Min) / (m_Max - m_Min), 0.0f, 1.0f )
			: 0.0f;

		const int sliderWidth = width( );
		const int sliderHeight = height( );

		// Background
		const float32 radius = m_Config.m_Style == BatterySliderStyle::Square ? 0.0f :
			m_Config.m_Style == BatterySliderStyle::Pill ? sliderHeight * 0.5f :
			std::max( 0.0f, m_Config.m_CornerRadius );

		painter.setBrush( m_Config.m_BackgroundColor.isValid( ) ? m_Config.m_BackgroundColor : palette( ).color( QPalette::Button ) );
		painter.setPen( Qt::NoPen );

		painter.drawRoundedRect(
			0, 0,
			sliderWidth, sliderHeight,
			radius, radius
		);

		// Filled area
		painter.setBrush( m_Config.m_FillColor.isValid( ) ? m_Config.m_FillColor : palette( ).color( QPalette::Highlight ) );

		painter.drawRoundedRect(
			0, 0,
			static_cast<int>(t * sliderWidth),
			sliderHeight,
			radius, radius
		);
	}

	void BatterySlider::mousePressEvent( QMouseEvent* event ) {

		if (event->button( ) != Qt::LeftButton)
			return;

		m_Dragged = true;

		update_value_from_mouse( event->pos( ).x( ) );

	}

	void BatterySlider::mouseMoveEvent( QMouseEvent* event ) {

		if (m_Dragged)
			update_value_from_mouse( 
				static_cast<float32>(event->position( ).x( )) 
			);

	}

	void BatterySlider::mouseReleaseEvent( QMouseEvent* event ) {

		if (event->button( ) != Qt::LeftButton)
			return;

		m_Dragged = false;

	}

	void BatterySlider::SetValue( float32 value ) {

		value = Clamp( value, m_Min, m_Max );

		if (m_Value == value)
			return;

		m_Value = value;

		update( );

		emit ValueChanged( m_Value ); 
	
	}

	float32 BatterySlider::GetValue( ) const noexcept { return m_Value; }

	void BatterySlider::SetConfig( const BatterySliderConfig& config ) {
		m_Config = config;
		update( );
	}

	const BatterySliderConfig& BatterySlider::GetConfig( ) const noexcept { return m_Config; }

	void BatterySlider::update_value_from_mouse( float32 x ) {

		const float32 t = Clamp(
			x / static_cast<float32>(width( )),
			0.0f,
			1.0f
		);

		SetValue( m_Min + t * (m_Max - m_Min) );

	}

}
