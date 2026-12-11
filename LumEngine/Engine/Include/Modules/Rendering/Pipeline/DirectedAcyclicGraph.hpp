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

#include <vector>

#include "Core/CoreTypes.hpp"

namespace lum::render::detail {

	struct PassNode {
		uint32 m_InDegree = 0;
		std::vector<uint32> m_Dependents{};
	};

	class DAG {

		static void AddDependency( std::vector<PassNode>& nodes, uint32 from, uint32 to ) noexcept {

			if (from == to) {
				return;
			}

			nodes[ from ].m_Dependents.push_back( to );
			nodes[ to ].m_InDegree++;

		}

		static std::vector<uint32> SortExecutionOrder( ) {

		}

	};

} // namespace lum::render::detail