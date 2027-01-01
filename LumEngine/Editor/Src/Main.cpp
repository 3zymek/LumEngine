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

#include "Editor.hpp"
#include "Ecs/EntityHierarchy.hpp"
#include "Ecs/EntityRegistry.hpp"
#include "Ecs/ComponentRegistry.hpp"
#include "Event/EventBus.hpp"
#include "Ecs/Components/Transform.hpp"

int main(int argc, char* argv[]) {

	lum::editor::Editor editor(argc, argv);
	
	if (!editor.Initialize( ))
		return 0;

	editor.Run();
	editor.Finalize();

	return 0;

}