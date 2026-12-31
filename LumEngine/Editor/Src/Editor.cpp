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

#include <QApplication>
#include <QBoxLayout>
#include <QDockWidget>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QIcon>
#include <QLabel>
#include <QLabel>
#include <QMainWindow>
#include <QObject>
#include <QPalette>
#include <QPushButton>
#include <QSplitter>
#include <Qt>
#include <QTimer>
#include <QWidget>

#include "CreateInfo.hpp"
#include "Editor.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Platform/QtInputProvider.hpp"

#include "Core/Utils/BatterySlider.hpp"
#include "Core/Utils/DragFloat.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Ecs/Components/Mesh.hpp"
#include "Event/Events/EntityEvents.hpp"
#include "Rendering/MeshBuilder.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Utils/ResourceLoader.hpp"

namespace lum::editor {

	Editor::Editor( int argc, char* argv[ ] )
		: m_QApp( argc, argv ), m_Viewport( m_Engine.GetEventBus( ) ) {
	}

	void Editor::Initialize( ) {

		m_QApp.setStyle( "Fusion" );

		QPalette darkPalette;
		darkPalette.setColor( QPalette::Window, QColor( 30, 30, 30 ) );
		darkPalette.setColor( QPalette::WindowText, QColor( 220, 220, 220 ) );
		darkPalette.setColor( QPalette::Base, QColor( 20, 20, 20 ) );
		darkPalette.setColor( QPalette::AlternateBase, QColor( 35, 35, 35 ) );
		darkPalette.setColor( QPalette::ToolTipBase, QColor( 40, 40, 40 ) );
		darkPalette.setColor( QPalette::ToolTipText, QColor( 220, 220, 220 ) );
		darkPalette.setColor( QPalette::Text, QColor( 220, 220, 220 ) );
		darkPalette.setColor( QPalette::Button, QColor( 45, 45, 45 ) );
		darkPalette.setColor( QPalette::ButtonText, QColor( 220, 220, 220 ) );
		darkPalette.setColor( QPalette::BrightText, Qt::red );
		darkPalette.setColor( QPalette::Link, QColor( 42, 130, 218 ) );
		darkPalette.setColor( QPalette::Highlight, QColor( 42, 130, 218 ) );
		darkPalette.setColor( QPalette::HighlightedText, Qt::white );

		m_QApp.setPalette( darkPalette );
		m_QApp.setWindowIcon(
			QIcon( ResourceLoader::ResolveResourcePath( ResourceRoot::Internal, "Branding/lumengine-icon.png" ).ToString( ).c_str( ) )
		);

		m_QWindow = new QMainWindow( );
		m_QWindow->setWindowTitle( "LumEngine Editor" );
		m_QWindow->resize( 1280, 720 );

		lum::EngineCreateInfo info{};
		info.m_General.m_ApplicationName = "LumEngine";
#		if defined(WIN32)
		info.m_General.m_ProjectDir = "C:/Users/szymek/Desktop/lumen_assets";
#		elif defined(__APPLE__)
		info.m_General.m_ProjectDir = "/Users/br.eeziak/Desktop/lumen_assets";
#		endif

		m_Engine.GetEventBus( ).SubscribePermanently<lum::EWindowResized>(
			[ & ]( const lum::EWindowResized& ev ) {
				lum::float64 ar = static_cast<lum::float64>(ev.m_Width) / static_cast<lum::float64>(ev.m_Height);
				m_EditorCamera.SetAspectRatio( ar );
			}
		);

		setup_viewport( info );

		m_Console.Initialize( );
		m_SceneHierarchy.Initialize( );

		auto* compInspector = new QLabel( "Component inspector" );
		//auto* fileSystem = new QLabel( "File system" );




		auto* fileSystem = new QGroupBox( "Transform" );

		auto* layout = new QHBoxLayout( fileSystem );

		auto* positionLabel = new QLabel( "Position" );
		auto* positionX = new QDoubleSpinBox( );
		auto* positionY = new QDoubleSpinBox( );
		auto* positionZ = new QDoubleSpinBox( );

		auto* slider = new DragFloat( );
		slider->setFixedWidth( 500 );
		slider->setFixedHeight( 100 );

		layout->addWidget( positionLabel );
		layout->addWidget( slider );
		layout->addWidget( positionY );
		layout->addWidget( positionZ );




		auto* hierarchyDock = new QDockWidget( "Scene Hierarchy" );
		auto* consoleDock = new QDockWidget( "Console" );
		auto* inspectorDock = new QDockWidget( "Component Inspector" );
		auto* fileSystemDock = new QDockWidget( "File System" );
		auto* viewportDock = new QDockWidget( "Viewport" );

		hierarchyDock->setFeatures( QDockWidget::DockWidgetMovable );
		consoleDock->setFeatures( QDockWidget::DockWidgetMovable );
		inspectorDock->setFeatures( QDockWidget::DockWidgetMovable );
		fileSystemDock->setFeatures( QDockWidget::DockWidgetMovable );
		viewportDock->setFeatures( QDockWidget::DockWidgetMovable );

		viewportDock->setMinimumSize( { 250, 250 } );

		inspectorDock->setMinimumSize( { 250, 250 } );
		inspectorDock->setMaximumSize( { 750, 750 } );

		hierarchyDock->setWidget( &m_SceneHierarchy );
		consoleDock->setWidget( &m_Console );
		inspectorDock->setWidget( compInspector );
		fileSystemDock->setWidget( fileSystem );
		viewportDock->setWidget( &m_Viewport );

		m_QWindow->setDockNestingEnabled( true );

		// Left
		m_QWindow->addDockWidget( Qt::LeftDockWidgetArea, inspectorDock );
		m_QWindow->addDockWidget( Qt::LeftDockWidgetArea, consoleDock );

		// Middle
		m_QWindow->addDockWidget( Qt::RightDockWidgetArea, viewportDock );
		m_QWindow->addDockWidget( Qt::RightDockWidgetArea, hierarchyDock );
		m_QWindow->splitDockWidget(
			viewportDock,
			hierarchyDock,
			Qt::Horizontal
		);


		// Right
		m_QWindow->addDockWidget( Qt::RightDockWidgetArea, fileSystemDock );
		m_QWindow->splitDockWidget(
			viewportDock, fileSystemDock, Qt::Vertical
		);

		m_QWindow->show( );

		QTimer::singleShot( 0, m_QWindow, [ =, this ]( ) {
			// Horizontal columns Hierarchy | Viewport | Inspector
			m_QWindow->resizeDocks(
				{ hierarchyDock, viewportDock, inspectorDock },
				{ 260, 1020, 320 },
				Qt::Horizontal
			);

			// Viewport | FileSystem (middle)
			m_QWindow->resizeDocks(
				{ viewportDock, fileSystemDock },
				{ 680, 220 },
				Qt::Vertical
			);

			// Inspector | Console (left)
			m_QWindow->resizeDocks(
				{ inspectorDock, consoleDock },
				{ 660, 240 },
				Qt::Vertical
			);
			}
		);

		info.m_Platform.m_SurfaceProvider = m_Viewport.GetSurfaceProvider( );
		info.m_Platform.m_InputProvider = m_InputProvider;
		m_Engine.Initialize( info );



		//////////// FOR DEBUG PURPOSES \/
		static auto meshFn = [ & ]( const CStaticMesh& mesh, EntityID entity ) {

			if (mesh.m_Path == mesh.m_LastLoadedPath)
				return;

			if (mesh.m_Path == "")
				return;

			auto newMesh = ResourceRegistry::GetStatic( ).LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath( ResourceRoot::External, mesh.m_Path )
			);
			if (!ResourceRegistry::GetStatic( ).GetCachedMesh( newMesh ))
				return;

			auto scene = m_Engine.GetCurrentScene( );
			if (!scene)
				return;

			scene( ).GetECS( ).ChangeComponentField(
				entity,
				&CStaticMesh::m_ResourceHandle,
				newMesh
			);

			};
		m_Engine.GetEventBus( ).SubscribePermanently<EComponentChanged<CStaticMesh>>(
			[ & ]( const EComponentChanged<CStaticMesh>& ev ) {
				meshFn( ev.m_Component.Ref( ), ev.m_EntityId );
			}
		);
		m_Engine.GetEventBus( ).SubscribePermanently<EComponentAdded<CStaticMesh>>(
			[ & ]( const EComponentAdded<CStaticMesh>& ev ) {
				meshFn( ev.m_Component.Ref( ), ev.m_EntityId );
			}
		);
		//////////// FOR DEBUG PURPOSES /\





		QTimer* timer = new QTimer( m_QWindow );
		QObject::connect(
			timer,
			&QTimer::timeout,
			[ & ]( ) {

				m_Engine.BeginFrame( );
				m_EditorCamera.Update(
					m_Engine.GetDeltaTime( ),
					m_Engine.GetRenderer( )
				);

				m_Engine.Tick( );

				m_Engine.EndFrame( );

				m_InputProvider( ).Update( );

				m_Console.Update( );
				m_SceneHierarchy.Update( m_Engine.GetCurrentScene( ) );

			}
		);
		timer->start( 0 );

		m_Engine.SetScene(
			ResourceLoader::ResolveResourcePath( ResourceRoot::External, "test.lsc" )
		);
		auto scene = m_Engine.GetCurrentScene( );

	}

	void Editor::Run( ) {
		m_QApp.exec( );
	}

	void Editor::Finalize( ) {

		m_Engine.Finalize( );

	}

	void Editor::setup_viewport( EngineCreateInfo& info ) {
		m_Viewport.SetupSurface( info );
		m_InputProvider = OwningPtr<QtInputProvider>::Create( );
		m_InputProvider( ).SetTargetObject( m_Viewport.GetWindow( ).Ptr( ) );
		m_Viewport.GetWindow( )().installEventFilter( m_InputProvider.Ptr( ) );
	}

}
