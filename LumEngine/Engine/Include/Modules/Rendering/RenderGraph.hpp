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

	struct GraphBuffer : public GraphResource {
		rhi::BufferHandle m_Buffer{};
	};

	class RenderGraph {
	public:

		GraphImage RegisterImage(rhi::ImageHandle image) {

			auto id = UniqueID<GraphImage, GraphID>::Get();

			GraphImage graphImg{};
			graphImg.m_Image = image;
			graphImg.m_Id = id;

			m_Images.Append(graphImg, id);

		}

		void Execute() {
			for (auto& pass : m_Passes) {
				
				//pass( ).Execute( );

			}
		}

	private:

		void generate_barrier( IRenderPass& pass ) {

		}

		SparseSet<uint32, GraphImage> m_Images = SparseSet<uint32, GraphImage>(1024);
		std::deque<SafePtr<IRenderPass>> m_Passes{};

	};

} // namespace lum::render