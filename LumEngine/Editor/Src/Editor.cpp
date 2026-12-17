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

#include <qboxlayout.h>
#include <qlabel.h>
#include <qmainwindow.h>
#include <qnamespace.h>
#include <qobject.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qwidget.h>

#include "CreateInfo.hpp"
#include "Editor.hpp"
#include "Event/Events/WindowEvents.hpp"

namespace lum::editor {

	void Editor::Initialize( ) {

		m_QWindow = new QMainWindow( );
		m_QWindow->setWindowTitle( "LumEngine Editor" );
		m_QWindow->resize( 1280, 720 );

		//m_RenderContext = QtContextCreator::Create( QtContextCreator::Api::OpenGL );
		//m_RenderContext->Initialize( );

		lum::EngineCreateInfo info{};
		info.m_General.m_ApplicationName = "LumEngine";
#		if defined(WIN32)
		info.m_General.m_ProjectDir = "C:/Users/szymek/Desktop/lumen_assets";
#		elif defined(__APPLE__)
		info.m_General.m_ProjectDir = "/Users/br.eeziak/Desktop/lumen_assets";
#		endif

		info.m_Platform.m_WindowInfo.m_Width = 1280;
		info.m_Platform.m_WindowInfo.m_Height = 720;
		m_Engine.Initialize( info );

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

		auto* widget = new QWidget( );

		auto* layout = new QVBoxLayout( widget );
		layout->addWidget( new QPushButton( "First" ) );
		layout->addWidget( new QPushButton( "Second" ) );
		layout->addWidget( new QPushButton( "Third" ) );

		m_QLabel = new QLabel( );
		m_QLabel->setText( "LumEngine is peak" );
		m_QLabel->setAlignment( Qt::AlignCenter );

		m_QWindow->setCentralWidget( widget );
		//m_Window->setCentralWidget(&m_Viewport);
		m_QWindow->show( );

		//EWindowResized initialResizeEvent{};
		//initialResizeEvent.m_Width = 1280;
		//initialResizeEvent.m_Height = 720;
		//m_Engine.EventBus( ).Emit( initialResizeEvent );

		//m_Viewport.SetTexture( m_Engine.Render( ).m_Renderer.GetFrameTexture( ) );

		m_Engine.EventBus( ).SubscribePermanently<lum::EWindowResized>(
			[ & ]( const lum::EWindowResized& ev ) {
				lum::float64 ar = static_cast<lum::float64>(ev.m_Width) / static_cast<lum::float64>(ev.m_Height);
				m_EditorCamera.SetAspectRatio( ar );
			}
		);

		QTimer* timer = new QTimer( m_QWindow );
		QObject::connect(
			timer,
			&QTimer::timeout,
			[ & ]( ) {

				m_Engine.BeginFrame( );
				m_EditorCamera.Update( m_Engine.GetDeltaTime( ), m_Engine.Render( ).m_Renderer );

				m_Engine.Tick( );

				m_Engine.EndFrame( );

			}
		);
		timer->start( 0 );

	}

	void Editor::Run( ) {
		m_QApp.exec( );
	}

	void Editor::Finalize( ) {

		m_Engine.Finalize( );

	}

}