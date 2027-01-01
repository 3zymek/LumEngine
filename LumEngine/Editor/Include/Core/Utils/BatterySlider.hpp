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

	enum class BatterySliderStyle {
		Square,
		Rounded,
		Pill
	};

	struct BatterySliderConfig {
		BatterySliderStyle m_Style = BatterySliderStyle::Rounded;
		// An unset color follows the widget palette.
		QColor m_BackgroundColor;
		QColor m_FillColor;
		float32 m_CornerRadius = 4.0f;
	};

	class BatterySlider : public QWidget {

		Q_OBJECT

	public:

		explicit BatterySlider( 
			QWidget* parent = nullptr, 
			float32 min = 0.0f,
			float32 max = 1.0f,
			float32 value = 0.0f,
			const BatterySliderConfig& config = {}
		);

		void paintEvent( QPaintEvent* event ) override;

		void mousePressEvent( QMouseEvent* event ) override;
		void mouseMoveEvent( QMouseEvent* event ) override;
		void mouseReleaseEvent( QMouseEvent* event ) override;

		void SetValue( float32 value );

		float32 GetValue( ) const noexcept;
		void SetConfig( const BatterySliderConfig& config );
		const BatterySliderConfig& GetConfig( ) const noexcept;

	signals:

		void ValueChanged( float32 value );

	private:
		
		float32 m_Min{};
		float32 m_Max{};
		float32 m_Value{};
		BatterySliderConfig m_Config;

		bool m_Dragged = false;

		void update_value_from_mouse( float32 x );

	};

}
