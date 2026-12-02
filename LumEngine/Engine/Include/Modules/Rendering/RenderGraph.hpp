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

namespace lum::render {

	class IRenderPass;
	class RenderPassBuilder;
	class RendererContext;


	using GraphID = uint32;

	enum class ResourceAccess : bitfield {
		Read = 0U,
		Write
	};
	using ResourceAccessFlags = Flags<ResourceAccess>;

	struct GraphResource {
		GraphID m_Id = 0;
		ResourceAccessFlags m_Access{};
	};

	struct GraphImage : public GraphResource {
		rhi::ImageHandle m_Image{};
	};

	class RenderGraph {
	public:

		void RegisterPass( RenderPassBuilder& builder, IRenderPass& pass ) noexcept;
		void Execute( );

	private:

		struct GraphPass {

			SafePtr<IRenderPass> m_Pass{};
			std::vector<GraphImage> m_Images{};
		};

		SparseSet<uint32, GraphImage> m_Images = SparseSet<uint32, GraphImage>( 1024 );
		std::deque<GraphPass> m_Passes{};
		SafePtr<RendererContext> m_Ctx = nullptr;

		void generate_barrier( IRenderPass& pass );

	};

} // namespace lum::render