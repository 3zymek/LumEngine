#include "Core/EditorCamera.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Event/EventBus.hpp"
#include "Platform/GLFWVulkanSurfaceProvider.hpp"
#include "Platform/Window.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiDevice_vulkan.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Core/CoreTypes.hpp"
#include "Rhi/RhiTypes.hpp"
#include "Core/Math/Mat4.hpp"
#include "Rendering/VertexLayoutConfig.hpp"
#include "Engine.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Editor.hpp"

#include <vector>
#include <filesystem>
#include <glfw3.h>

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