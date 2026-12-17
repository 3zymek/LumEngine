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

int main(int argc, char* argv[]) {

	/*
	// ResourceLoader resolves engine assets relative to the working directory.
	// Anchor it to the executable so launching from Terminal's home directory works.
	if (argc > 0 && argv[0] && std::filesystem::path(argv[0]).has_parent_path()) {
		std::error_code error{};
		auto executablePath = std::filesystem::absolute(argv[0], error);
		if (!error)
			std::filesystem::current_path(executablePath.parent_path(), error);
	}
	// Refresh roots initialized before main() after anchoring the working directory.
	lum::ResourceLoader::SetRoot(std::filesystem::current_path().parent_path() / "LumEngine");
	*/

	lum::editor::Editor editor(argc, argv);
	editor.Initialize();
	editor.Run();
	editor.Finalize();

}