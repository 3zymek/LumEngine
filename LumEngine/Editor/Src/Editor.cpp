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

#include <QBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <Qt>
#include <QObject>
#include <QPushButton>
#include <QTimer>
#include <QWidget>

#include "CreateInfo.hpp"
#include "Editor.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Platform/QtInputProvider.hpp"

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

		m_Engine.EventBus( ).SubscribePermanently<lum::EWindowResized>(
			[ & ]( const lum::EWindowResized& ev ) {
				lum::float64 ar = static_cast<lum::float64>(ev.m_Width) / static_cast<lum::float64>(ev.m_Height);
				m_EditorCamera.SetAspectRatio( ar );
			}
		);

		m_Viewport.Initialize( m_Engine.EventBus( ) );
		m_Viewport.SetupSurface( info );
		m_QWindow->setCentralWidget( &m_Viewport );
		m_QWindow->show( );

		m_QApp.processEvents( );
		m_InputProvider = OwningPtr<QtInputProvider>::Create( );
		m_InputProvider( ).SetTargetObject( m_Viewport.GetWindow( ).Ptr( ) );
		m_Viewport.GetWindow( )().installEventFilter( m_InputProvider.Ptr( ) );

		info.m_Platform.m_SurfaceProvider = m_Viewport.GetSurfaceProvider( );
		info.m_Platform.m_InputProvider = m_InputProvider;
		m_Engine.Initialize( info );

		QTimer* timer = new QTimer( m_QWindow );
		QObject::connect(
			timer,
			&QTimer::timeout,
			[ & ]( ) {


				m_Engine.BeginFrame( );
				m_EditorCamera.Update( m_Engine.GetDeltaTime( ), m_Engine.Render( ).m_Renderer );

				m_Engine.Tick( );

				m_Engine.EndFrame( );

				m_InputProvider( ).Update( );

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
