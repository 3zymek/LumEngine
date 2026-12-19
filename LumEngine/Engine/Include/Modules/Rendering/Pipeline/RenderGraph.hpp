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

#include <deque>
#include <utility>
#include <vector>

#include "Core/Math/Vec2.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Core/Utils/SparseSet.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Core/CoreTypes.hpp"

namespace lum::render {

	class IRenderPass;
	class PassBuilder;
	class RendererContext;
	class PassContext;

	inline constexpr usize k_MaxGraphImagesCount = 512;

	inline constexpr GraphImageID k_SwapchainImageId{
		k_MaxGraphImagesCount - 1
	};

	class RenderGraph {
	public:

		void Initialize( RendererContext& ctx );
		void RegisterPass( PassBuilder& builder, IRenderPass& pass ) noexcept;
		void SortAllPasses( );
		void ExecuteAll( );

	private:

		SafePtr<RendererContext> m_Ctx = nullptr;
		SparseSet<GraphID, GraphImage> m_Images = SparseSet<GraphID, GraphImage>( k_MaxGraphImagesCount );
		std::vector<GraphImageID> m_ImagesToAlign{};
		std::deque<std::pair<GraphPassID, GraphPass>> m_Passes{};
		std::vector<GraphID> m_ExecutionOrder{};

		bool m_WindowResized = false;
		bool m_FirstFrame = true;
		Vector2 m_WindowSize{};

		void generate_barriers( PassContext& ctx );
		void update_swapchain_image_handle( ) noexcept;

	};

} // namespace lum::render