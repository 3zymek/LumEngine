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
#include <QWindow>
#include <QResizeEvent>

#include "Core/Utils/OwningPtr.hpp"
#include "CreateInfo.hpp"
#include "Platform/SurfaceProvider.hpp"

namespace lum {

	namespace rhi { class IRenderDevice; }
	namespace ev { class EventBus; }
	class IRenderContext;
	class Engine;

}

namespace lum::editor {

	class ViewportWidget : public QWidget {

		Q_OBJECT

	protected:

		void resizeEvent( QResizeEvent* event ) override;

	public:

		void Initialize( ev::EventBus& bus );
		void SetupSurface( EngineCreateInfo& info );
		SafePtr<QWidget> GetWindowContainer( ) const noexcept { return m_QWindowContainer; }
		SafePtr<QWindow> GetWindow( ) const noexcept { return m_QWindow; };
		SafePtr<ISurfaceProvider> GetSurfaceProvider( ) { return m_SurfaceProvider.Ptr(); }

	private:

		SafePtr<ev::EventBus> m_EventBus = nullptr;
		// Qt owns both objects after they are parented/embedded.
		SafePtr<QWidget> m_QWindowContainer = nullptr;
		SafePtr<QWindow> m_QWindow = nullptr;
		OwningPtr<ISurfaceProvider> m_SurfaceProvider = nullptr;

	};

	/*
	struct ViewportCreateInfo {
		SafePtr<rhi::IRenderDevice> m_RenderDevice = nullptr;
		SafePtr<IRenderContext> m_RenderContext = nullptr;
		SafePtr<ev::EventBus> m_EventBus = nullptr;
		SafePtr<Engine> m_Engine = nullptr;
	};

	class ViewportWindow : public QWindow {

		Q_OBJECT

	public:

		ViewportWindow() {
			setSurfaceType(QSurface::RasterSurface);
		}
		~ViewportWindow() override = default;

	protected:

		bool event(QEvent* event) override {
			if (event->type() == QEvent::UpdateRequest) {
				return true;
			}
			return QWindow::event(event);
		}

	};

	class ViewportWidget : public QWidget {

		Q_OBJECT

	public:

		explicit ViewportWidget(QWidget* parent = nullptr);
		~ViewportWidget() override = default;

		void Initialize(const ViewportCreateInfo& info);

		LUM_NODISCARD void* GetNativeHandle() const;

	protected:

		void resizeEvent(QResizeEvent* event) override;
		void mousePressEvent(QMouseEvent* event) override;
		void mouseReleaseEvent(QMouseEvent* event) override;
		void mouseMoveEvent(QMouseEvent* event) override;
		void keyPressEvent(QKeyEvent* event) override;

	private:

		ViewportWindow* m_Window = nullptr;
		QWidget* m_Container = nullptr; //

		EditorCamera m_Camera{};

		QTimer m_ResizeTimer{};
		QSize m_PendingSize{};
		const uint32 m_ResizeFreshrate = 1; // in ms
		bool m_ControlsUnlocked = false;

		ViewportCreateInfo m_Ctx{};
		rhi::TextureHandle m_FrameTextureId{};

	};*/

} // namespace lum::editor
