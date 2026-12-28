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

#include "Core/Utils/OwningPtr.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Platform/SurfaceProvider.hpp"

class QResizeEvent;
class QWindow;

namespace lum {

	namespace rhi { class IRenderDevice; }
	namespace ev { class EventBus; }
	class IRenderContext;
	class Engine;
	struct EngineCreateInfo;
	class ISurfaceProvider;

}

namespace lum::editor {

	class ViewportWidget final : public QWidget {

		Q_OBJECT

	protected:

		void resizeEvent(QResizeEvent* event) override;

	public:

		explicit ViewportWidget(ev::EventBus& bus) noexcept;

		void SetupSurface(EngineCreateInfo& info);
		auto GetWindowContainer() const noexcept -> SafePtr<QWidget>;
		auto GetWindow() const noexcept -> SafePtr<QWindow>;
		auto GetSurfaceProvider() -> SafePtr<ISurfaceProvider>;

	private:

		ev::EventBus& m_EventBus;
		SafePtr<QWidget> m_QWindowContainer = nullptr;
		SafePtr<QWindow> m_QWindow = nullptr;
		OwningPtr<ISurfaceProvider> m_SurfaceProvider = nullptr;

	};


} // namespace lum::editor
