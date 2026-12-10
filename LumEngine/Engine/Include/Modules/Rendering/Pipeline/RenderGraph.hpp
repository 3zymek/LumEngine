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

#include "Core/Utils/SparseSet.hpp"
#include "Core/Utils/StringUtils.hpp"
#include "Core/Utils/TypeID.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Core/Utils/StrongID.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Core/Math/Vec2.hpp"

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
		void ExecuteAll( );

	private:

		struct GraphPass {

			SafePtr<IRenderPass> m_Pass{};
			detail::ResourceDeclarations m_Declarations{};

		};

		SafePtr<RendererContext> m_Ctx = nullptr;
		SparseSet<GraphID, GraphImage> m_Images = SparseSet<GraphID, GraphImage>( k_MaxGraphImagesCount );
		std::vector<GraphImageID> m_ImagesToAlign{};
		std::deque<std::pair<GraphPassID, GraphPass>> m_Passes{};

		bool m_WindowResized = false;
		Vector2 m_WindowSize{};

		void generate_barriers( PassContext& ctx );
		void update_swapchain_image_handle( ) noexcept;

	};

} // namespace lum::render