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

namespace lum::render {

	class IRenderPass;
	class PassBuilder;
	class RendererContext;
	class ExecutePassContext;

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
		SparseSet<GraphID, rhi::ImageHandle> m_Images = SparseSet<GraphID, rhi::ImageHandle>( k_MaxGraphImagesCount );
		std::deque<GraphPass> m_Passes{};

		void generate_barriers( ExecutePassContext& ctx );
		void update_swapchain_image_handle( ) noexcept;

	};

} // namespace lum::render