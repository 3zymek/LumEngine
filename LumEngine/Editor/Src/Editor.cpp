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
#include <QLabel>
#include <QSplitter>
#include <QDockWidget>

#include "CreateInfo.hpp"
#include "Editor.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Platform/QtInputProvider.hpp"

#include "Event/Events/EntityEvents.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Ecs/Components/Mesh.hpp"
#include "Rendering/MeshBuilder.hpp"

namespace lum::editor {

	void Editor::Initialize() {

		m_QWindow = new QMainWindow();
		m_QWindow->setWindowTitle("LumEngine Editor");
		m_QWindow->resize(1280, 720);

		//m_RenderContext = QtContextCreator::Create( QtContextCreator::Api::OpenGL );
		//m_RenderContext->Initialize( );

		lum::EngineCreateInfo info{};
		info.m_General.m_ApplicationName = "LumEngine";
#		if defined(WIN32)
		info.m_General.m_ProjectDir = "C:/Users/szymek/Desktop/lumen_assets";
#		elif defined(__APPLE__)
		info.m_General.m_ProjectDir = "/Users/br.eeziak/Desktop/lumen_assets";
#		endif

		m_Engine.EventBus().SubscribePermanently<lum::EWindowResized>(
			[&](const lum::EWindowResized& ev) {
				lum::float64 ar = static_cast<lum::float64>(ev.m_Width) / static_cast<lum::float64>(ev.m_Height);
				m_EditorCamera.SetAspectRatio(ar);
			}
		);

		setup_viewport(info);

		m_Console.Initialize();
		m_SceneHierarchy.Initialize(m_Engine.Scene().m_SceneMgr);

		auto* compInspector = new QLabel("Component inspector");
		auto* fileSystem = new QLabel("File system");

		auto* hierarchyDock = new QDockWidget("Scene Hierarchy");
		auto* consoleDock = new QDockWidget("Console");
		auto* inspectorDock = new QDockWidget("Component Inspector");
		auto* fileSystemDock = new QDockWidget("File System");
		auto* viewportDock = new QDockWidget("Viewport");

		hierarchyDock->setFeatures(QDockWidget::DockWidgetMovable);
		consoleDock->setFeatures(QDockWidget::DockWidgetMovable);
		inspectorDock->setFeatures(QDockWidget::DockWidgetMovable);
		fileSystemDock->setFeatures(QDockWidget::DockWidgetMovable);
		viewportDock->setFeatures(QDockWidget::DockWidgetMovable);

		viewportDock->setMinimumSize({ 250, 250 });

		inspectorDock->setMinimumSize({ 250, 250 });
		inspectorDock->setMaximumSize({ 750, 750 });

		hierarchyDock->setWidget(&m_SceneHierarchy);
		consoleDock->setWidget(&m_Console);
		inspectorDock->setWidget(compInspector);
		fileSystemDock->setWidget(fileSystem);
		viewportDock->setWidget(&m_Viewport);

		m_QWindow->setDockNestingEnabled(true);

		// Left
		m_QWindow->addDockWidget(Qt::LeftDockWidgetArea, inspectorDock);
		m_QWindow->addDockWidget(Qt::LeftDockWidgetArea, consoleDock);

		// Middle
		m_QWindow->addDockWidget(Qt::RightDockWidgetArea, viewportDock);
		m_QWindow->addDockWidget(Qt::RightDockWidgetArea, hierarchyDock);
		m_QWindow->splitDockWidget(
			viewportDock,
			hierarchyDock,
			Qt::Horizontal
		);


		// Right
		m_QWindow->addDockWidget(Qt::RightDockWidgetArea, fileSystemDock);
		m_QWindow->splitDockWidget(
			viewportDock, fileSystemDock, Qt::Vertical
		);

		m_QWindow->resizeDocks(
			{ inspectorDock, viewportDock },
			{ 250, 1000 },
			Qt::Horizontal
		);

		m_QWindow->resizeDocks(
			{ inspectorDock, consoleDock },
			{ 700, 300 },
			Qt::Vertical
		);

		m_QWindow->resizeDocks(
			{ viewportDock, fileSystemDock },
			{ 800, 200 },
			Qt::Vertical
		);

		m_QWindow->resizeDocks(
			{ viewportDock, hierarchyDock },
			{ 1000, 250 },
			Qt::Horizontal
		);

		//m_QWindow->setCentralWidget(viewportDock);

		m_QWindow->show();

		QTimer::singleShot(0, m_QWindow, [=]() {
			m_QWindow->resizeDocks(
				{ inspectorDock, viewportDock },
				{ 250, 1000 },
				Qt::Horizontal
			);
			});

		info.m_Platform.m_SurfaceProvider = m_Viewport.GetSurfaceProvider();
		info.m_Platform.m_InputProvider = m_InputProvider;
		m_Engine.Initialize(info);

		static auto meshFn = [&](const CStaticMesh& mesh, EntityID entity) {

			if (mesh.m_Path == mesh.m_LastLoadedPath)
				return;

			if (mesh.m_Path == "")
				return;

			auto newMesh = ResourceRegistry::GetStatic().LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath(ResourceRoot::External, mesh.m_Path)
			);
			if (!ResourceRegistry::GetStatic().GetCachedMesh(newMesh))
				return;

			auto scene = m_Engine.Scene().m_SceneMgr.GetCurrentScene();
			if (!scene)
				return;

			//GetOrCreateMeshRenderResources(newMesh);

			scene().GetECS().ChangeComponentField(
				entity,
				&CStaticMesh::m_ResourceHandle,
				newMesh
			);

			};

		m_Engine.EventBus().SubscribePermanently<EComponentChanged<CStaticMesh>>(
			[&](const EComponentChanged<CStaticMesh>& ev) {
				meshFn(ev.m_Component.Ref(), ev.m_EntityId);
			}
		);

		m_Engine.EventBus().SubscribePermanently<EComponentAdded<CStaticMesh>>(
			[&](const EComponentAdded<CStaticMesh>& ev) {
				meshFn(ev.m_Component.Ref(), ev.m_EntityId);
			}
		);

		QTimer* timer = new QTimer(m_QWindow);
		QObject::connect(
			timer,
			&QTimer::timeout,
			[&]() {

				if (input::IsKeyPressed(input::Key::G)) {
					m_Engine.EventBus().Emit(EComponentChanged<CStaticMesh>{
						.m_Component = m_Engine.Scene().m_SceneMgr.GetCurrentScene()().GetECS().GetComponent<CStaticMesh>(0),
							.m_EntityId = 0
					});
					LUM_LOG_INFO("TEST");
				}

				m_Engine.BeginFrame();
				m_EditorCamera.Update(m_Engine.GetDeltaTime(), m_Engine.Render().m_Renderer);

				m_Engine.Tick();

				m_Engine.EndFrame();

				m_InputProvider().Update();

				m_Console.Update();
				m_SceneHierarchy.Update();

			}
		);
		timer->start(0);

		m_Engine.Scene().m_SceneMgr.SetScene(
			ResourceLoader::ResolveResourcePath(ResourceRoot::External, "test.lsc")
		);
		auto scene = m_Engine.Scene().m_SceneMgr.GetCurrentScene();
		scene().GetECS().CreateEntity();
		scene().GetECS().CreateEntity();
		scene().GetECS().CreateEntity();

	}

	void Editor::Run() {
		m_QApp.exec();
	}

	void Editor::Finalize() {

		m_Engine.Finalize();

	}

	void Editor::setup_viewport(EngineCreateInfo& info) {
		m_Viewport.Initialize(m_Engine.EventBus());
		m_Viewport.SetupSurface(info);
		//m_QWindow->show();
		m_InputProvider = OwningPtr<QtInputProvider>::Create();
		m_InputProvider().SetTargetObject(m_Viewport.GetWindow().Ptr());
		m_Viewport.GetWindow()().installEventFilter(m_InputProvider.Ptr());
	}

}
