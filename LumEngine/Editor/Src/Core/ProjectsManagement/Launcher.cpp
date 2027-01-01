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

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>
#include <QPushButton>
#include <QPlainTextEdit>

// Header file impl
#include "Core/ProjectsManagement/Launcher.hpp"

#include "Core/Utils/ResourceLoader.hpp"

namespace lum::editor {

	ProjectLauncher::ProjectLauncher( ) {

		setup_layout( );

		setMinimumSize( { 800, 500 } );
		resize( { 800, 500 } );
		setWindowTitle( "Project Manager" );

	}

	const Path& ProjectLauncher::GetProjectDir( ) const noexcept {
		return m_ProjectDir;
	}

	void ProjectLauncher::SetProjectDir( const Path& path ) {
		m_ProjectDir = path;
	}

	void ProjectLauncher::setup_layout( ) {

		auto* rootLayout = new QVBoxLayout( this );
		rootLayout->setContentsMargins( 0, 0, 0, 0 );
		rootLayout->setSpacing( 0 );

		auto* headerFrame = new QFrame( this );
		headerFrame->setObjectName( "launcherHeader" );
		headerFrame->setMinimumHeight( 56 );
		auto* headerLayout = new QHBoxLayout( headerFrame );
		headerLayout->setContentsMargins( 12, 0, 16, 0 );
		headerLayout->setSpacing( 8 );

		const auto logoPath = ResourceLoader::ResolveResourcePath(
			ResourceRoot::Internal, "Branding/lumengine_medium2.png"
		);
		QPixmap logo( logoPath.ToString( ).c_str( ) );
		auto* logoLabel = new QLabel( headerFrame );
		logoLabel->setPixmap( logo.scaledToHeight( 50, Qt::SmoothTransformation ) );
		logoLabel->setAlignment( Qt::AlignLeft | Qt::AlignVCenter );
		headerLayout->addWidget( logoLabel );
		headerLayout->addStretch( );
		headerLayout->addWidget( new QPushButton( "Import", headerFrame ) );

		auto* createButton = new QPushButton( "Create", headerFrame );
		createButton->setObjectName( "launcherCreate" );
		headerLayout->addWidget( createButton );
		rootLayout->addWidget( headerFrame );

		auto* mainLayout = new QHBoxLayout( );
		mainLayout->setSpacing( 0 );
		rootLayout->addLayout( mainLayout, 1 );

		auto* inspectionWidget = new QFrame( this );
		inspectionWidget->setObjectName( "launcherInspector" );
		inspectionWidget->setFixedWidth( 300 );
		auto* inspectionPanel = new QVBoxLayout( inspectionWidget );
		inspectionPanel->setContentsMargins( 16, 8, 16, 16 );
		inspectionPanel->setSpacing( 10 );
		mainLayout->addWidget( inspectionWidget );

		auto* descriptionTitle = new QLabel( "Project Description", inspectionWidget );
		descriptionTitle->setObjectName( "launcherSectionTitle" );
		inspectionPanel->addWidget( descriptionTitle );

		auto* descriptionWidget = new QPlainTextEdit( inspectionWidget );
		descriptionWidget->setObjectName( "launcherDescription" );
		descriptionWidget->setAccessibleName( descriptionTitle->text( ) );
		descriptionWidget->setPlaceholderText( "Add a project description..." );
		descriptionTitle->setBuddy( descriptionWidget );
		inspectionPanel->addWidget( descriptionWidget, 1 );

		auto* separator = new QFrame( inspectionWidget );
		separator->setObjectName( "launcherActionSeparator" );
		separator->setFixedHeight( 1 );
		inspectionPanel->addWidget( separator );

		auto* actionsLayout = new QHBoxLayout( );
		actionsLayout->setSpacing( 8 );
		actionsLayout->addWidget( new QPushButton( "Rename", inspectionWidget ) );
		actionsLayout->addWidget( new QPushButton( "Delete", inspectionWidget ) );
		inspectionPanel->addLayout( actionsLayout );

		auto* projSelectPanel = new QVBoxLayout( );
		projSelectPanel->setContentsMargins( 18, 18, 18, 16 );
		auto* projectsTitle = new QLabel( "Recent Projects", this );
		projectsTitle->setObjectName( "launcherSectionTitle" );
		projSelectPanel->addWidget( projectsTitle );
		projSelectPanel->addStretch( );
		mainLayout->addLayout( projSelectPanel, 1 );
	}

} // namespace lum::editor
