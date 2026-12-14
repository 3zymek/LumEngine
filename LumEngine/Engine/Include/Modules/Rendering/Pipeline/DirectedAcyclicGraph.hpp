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

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SparseSet.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Core/Utils/Assert.hpp"

namespace lum::render::detail {

	struct PassNode {
		uint32 m_InDegree = 0;
		std::vector<GraphID> m_Dependents{};
	};

	class DAG {
	public:

		static std::vector<GraphID> SortExecutionOrder( SparseSet<GraphID, GraphImage>& images, std::deque<std::pair<GraphPassID, GraphPass>>& passes ) {

			const usize passCount = passes.size( );

			std::vector<PassNode> passNodes( passCount );

			for (const auto& image : images) {

				GraphPassID prevWrite = GraphPassID::Null( );

				if (!image.m_Accesses.empty( ) && image.m_Accesses[ 0 ].second == ResourceAccess::Write) {
					prevWrite = image.m_Accesses[ 0 ].first;
				}

				for (usize i = 1; i < image.m_Accesses.size( ); i++) {

					auto [currPass, currAccess] = image.m_Accesses[ i ];

					if (currAccess == ResourceAccess::Read) {
						if (prevWrite != GraphPassID::Null( )) {
							AddDependency( passNodes, prevWrite, currPass );
						}
					}
					else {
						if (prevWrite != GraphPassID::Null( )) {
							AddDependency( passNodes, prevWrite, currPass );
						}
						
						prevWrite = currPass;

					}

				}
			}

			std::deque<GraphID> ready{};
			for (uint32 i = 0; i < passCount; i++) {
				if (passNodes[ i ].m_InDegree == 0) {
					ready.push_front( i );
				}
			}

			std::vector<GraphID> sorted{};
			sorted.reserve( passCount );
			while (!ready.empty( )) {

				auto back = ready.back( );
				sorted.push_back( back );

				for (auto dep : passNodes[ back ].m_Dependents) {
					passNodes[ dep ].m_InDegree--;
					if (passNodes[ dep ].m_InDegree == 0) {
						ready.push_front( dep );
					}
				}

				ready.pop_back( );

			}

			LUM_ASSERT( sorted.size( ) == passCount, "DAG sorting failed: render passes cycle occured" );

			return sorted;

		}

	private:

		static void AddDependency( std::vector<PassNode>& nodes, GraphPassID from, GraphPassID to ) noexcept {

			if (from == to) {
				return;
			}

			nodes[ from.m_Value ].m_Dependents.push_back( to.m_Value );
			nodes[ to.m_Value ].m_InDegree++;

		}

	};

} // namespace lum::render::detail