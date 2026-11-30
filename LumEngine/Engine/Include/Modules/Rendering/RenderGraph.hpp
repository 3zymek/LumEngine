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

namespace lum::render {

	struct GraphResource {
		uint32 m_Id = 0;
	};

	struct GraphImage : public GraphResource {
		rhi::ImageHandle m_Image{};
	};

	struct GraphBuffer : public GraphResource {
		rhi::BufferHandle m_Buffer{};
	};

	class RenderPass {
	public:

		RenderPass( const String& name ) : m_Name( name ), m_HashedName( HashString( m_Name ) ) {}

		void AppendImage( GraphImage image ) {

		}

	private:

		friend class RenderGraph;

		String m_Name{};
		HashedString m_HashedName{};

	};

	class RenderGraph {
	public:

		GraphImage RegisterImage( rhi::ImageHandle image ) {

			uint32 id = UniqueID<GraphImage>::Get( );


		}

		void RegisterPass( const RenderPass& pass ) {



		}

	private:

		SparseSet<uint32, GraphImage> m_Images = SparseSet<uint32, GraphImage>( 1024 );
		std::deque<RenderPass> m_Passes{};

	};

} // namespace lum::render