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
#include "Event/EventBus.hpp"
#include "Event/Events/WindowEvents.hpp"

namespace lum::editor {

	void ViewportWidget::resizeEvent(QResizeEvent* event) {

		auto size = event->size();
		QWidget::resizeEvent(event);

		EWindowResized resized{};
		resized.m_Width = size.width();
		resized.m_Height = size.height();

		m_EventBus.Emit<EWindowResized>(resized);

	}

	ViewportWidget::ViewportWidget(ev::EventBus& bus) noexcept
		: QWidget(nullptr), m_EventBus(bus) {

	}

	void ViewportWidget::SetupSurface(EngineCreateInfo& info) {

		m_QWindow = new QWindow();
		m_QWindow().setSurfaceType(QSurface::VulkanSurface);

		m_QWindowContainer = QWidget::createWindowContainer(m_QWindow.Ptr(), this);
		m_QWindowContainer().setSizePolicy(
			QSizePolicy::Expanding,
			QSizePolicy::Expanding
		);
		m_QWindowContainer().setFocusPolicy(
			Qt::FocusPolicy::StrongFocus
		);

		auto* layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);
		layout->setSpacing(0);
		layout->addWidget(m_QWindowContainer.Ptr());

		if (info.m_Rendering.m_Backend == RenderingBackend::Vulkan) {

			m_SurfaceProvider = OwningPtr<QtVulkanSurfaceProvider>::Create(m_QWindow.Ptr());

		}

	}

	SafePtr<QWidget> ViewportWidget::GetWindowContainer() const noexcept {
		return m_QWindowContainer;
	}
	SafePtr<QWindow> ViewportWidget::GetWindow() const noexcept {
		return m_QWindow;
	};
	SafePtr<ISurfaceProvider> ViewportWidget::GetSurfaceProvider() {
		return m_SurfaceProvider.Ptr();
	}

} // namespace lum::editor
