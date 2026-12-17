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

#include <QTimer>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPushButton>

#include "Editor.hpp"
#include "Platform/QtContextCreator.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Rendering/Renderer.hpp"

namespace lum::editor {

	void Editor::Initialize() {

		m_Window = new QMainWindow();
		m_Window->setWindowTitle("LumEngine Editor");
		m_Window->resize(1280, 720);

		//m_RenderContext = QtContextCreator::Create( QtContextCreator::Api::OpenGL );
		//m_RenderContext->Initialize( );

		lum::EngineCreateInfo info{};
		info.m_ApplicationName = "LumEngine";
#		if defined(WIN32)
		info.m_ProjectDir = "C:/Users/szymek/Desktop/lumen_assets";
#		elif defined(__APPLE__)
		info.m_ProjectDir = "/Users/br.eeziak/Desktop/lumen_assets";
#		endif

		info.m_Window.m_Width = 1280;
		info.m_Window.m_Height = 720;
		m_Engine.Initialize(info);

		//m_Engine.Scene().m_SceneMgr.LoadScene("scene.lsc");
		//m_Engine.Scene().m_SceneMgr.SetScene("scene.lsc");

		{
			//ViewportCreateInfo info{};
			//info.m_RenderDevice = m_Engine.Platform().m_RenderDevice();
			//info.m_RenderContext = m_RenderContext.get( );
			//info.m_EventBus = m_Engine.EventBus();
			//info.m_Engine = m_Engine;
			//m_Viewport.Initialize( info );
		}

		static auto* layout = new QVBoxLayout();
		layout->addWidget(new QPushButton("Pierwszy"));
		layout->addWidget(new QPushButton("Drugi"));
		layout->addWidget(new QPushButton("Trzeci"));

		m_Label = new QLabel();
		m_Label->setText("LumEngine is peak");
		m_Label->setAlignment(Qt::AlignCenter);

		m_Window->setCentralWidget(&layout);
		//m_Window->setCentralWidget(&m_Viewport);
		m_Window->show();

		//EWindowResized initialResizeEvent{};
		//initialResizeEvent.m_Width = 1280;
		//initialResizeEvent.m_Height = 720;
		//m_Engine.EventBus( ).Emit( initialResizeEvent );

		//m_Viewport.SetTexture( m_Engine.Render( ).m_Renderer.GetFrameTexture( ) );

		m_Engine.EventBus().SubscribePermanently<lum::EWindowResized>(
			[&](const lum::EWindowResized& ev) {
				lum::float64 ar = static_cast<lum::float64>(ev.m_Width) / static_cast<lum::float64>(ev.m_Height);
				m_EditorCamera.SetAspectRatio(ar);
			}
		);

		QTimer* timer = new QTimer(m_Window);
		QObject::connect(
			timer,
			&QTimer::timeout,
			[&]() {

				m_Engine.BeginFrame();
				m_EditorCamera.Update(m_Engine.GetDeltaTime(), m_Engine.Render().m_Renderer);

				m_Engine.Tick();

				m_Engine.EndFrame();

			}
		);
		timer->start(0);

	}

	void Editor::Run() {
		m_QtApp.exec();
	}

	void Editor::Finalize() {

		m_Engine.Finalize();

	}

}