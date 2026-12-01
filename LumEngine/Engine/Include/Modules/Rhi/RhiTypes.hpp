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

#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Math/Vec2.hpp"

namespace lum::rhi {

	// Maximum number of frames whose GPU work may be in flight at once.
	inline constexpr usize k_MaxFramesInFlight = 2;
	// Maximum number of vertex-buffer bindings supported by the RHI.
	inline constexpr usize k_MaxVertexBufferBindCount = 5;

	// Default vertex layout used by engine-side mesh data.
	struct Vertex {
		Vector3 m_Position = Vector3( 0.0f, 0.0f, 0.0f );
		Vector3 m_Normal = Vector3( 0.0f, 0.0f, 0.0f );
		Vector2 m_UV = Vector2( 0.0f, 0.0f );
		Vector3 m_Tangent = Vector3( 0.0f, 0.0f, 0.0f );
		Vector3 m_Bitangent = Vector3( 0.0f, 0.0f, 0.0f );
	};

} // namespace lum::rhi
