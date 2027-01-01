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

#include <QDialog>

#include "Platform/FileSystem/Path.hpp"

namespace lum::editor {

	class ProjectLauncher : public QDialog {

		Q_OBJECT

	public:

		ProjectLauncher( );

		const Path& GetProjectDir( ) const noexcept;
		void SetProjectDir( const Path& path );

	private:

		Path m_ProjectDir{};

		void setup_layout( );

	};

} // namespace lum::editor