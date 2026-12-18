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

#include "Core/Widgets/Viewport.hpp"

#include <QSurface>
#include <QWindow>

#include "Core/Utils/OwningPtr.hpp"
#include "CreateInfo.hpp"
#include "Engine.hpp"
#include "Platform/QtVulkanSurfaceProvider.hpp"

namespace lum::editor {

	void ViewportWidget::SetupSurface( EngineCreateInfo& info ) {

		m_QWindow = OwningPtr<QWindow>::Create( );
		m_QWindow( ).setSurfaceType( QSurface::VulkanSurface );
		m_QWindow( ).create( );

		m_QWindowContainer = OwningPtr<QWidget>::Create( QWidget::createWindowContainer( m_QWindow.Ptr( ), this ) );
		m_QWindowContainer( ).setFocusPolicy( Qt::StrongFocus );

		if (auto* layout = this->layout( )) {
			layout->addWidget( m_QWindowContainer.Ptr( ) );
		}

		if (info.m_Rendering.m_Backend == RenderingBackend::Vulkan) {

			m_SurfaceProvider = OwningPtr<QtVulkanSurfaceProvider>::Create( m_QWindow.Ptr() );


		}

	}

	/*
		ViewportWidget::ViewportWidget(QWidget* parent) : QWidget(parent) {

			m_Window = new ViewportWindow();
			m_Container = QWidget::createWindowContainer(m_Window, this);

			auto* layout = new QVBoxLayout();
			layout->setContentsMargins(0, 0, 0, 0);
			layout->addWidget(m_Container);
			setLayout(layout); //

			m_Container->setFocusPolicy(Qt::StrongFocus); //

		}

		void ViewportWidget::Initialize(const ViewportCreateInfo& info) {

			m_Ctx = info;

			void* nativeHandle = GetNativeHandle();

			if (m_Ctx.m_RenderDevice) {
				qreal pixelRatio = devicePixelRatioF();
				const uint32 width = SafeCast<uint32>(this->width() * pixelRatio);
				const uint32 height = SafeCast<uint32>(this->height() * pixelRatio);
				//m_Ctx.m_RenderDevice().createSwa
			}

		}*/

} // namespace lum::editor