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

#include "Core/Utils/Flags.hpp"
#include "Core/Utils/HandlePool.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum::rhi {

	// Shader stages that can consume pipeline resources or execute shader code.
	enum class ShaderStageFlag : bitfield {
		Vertex = 1 << 0,   // Transforms input vertices and emits primitive data.
		Fragment = 1 << 1, // Computes per-fragment outputs such as color and depth.
		Compute = 1 << 2,  // Runs general-purpose work groups outside the graphics stages.
		Geometry = 1 << 3  // Processes assembled primitives between vertex and rasterization stages.
	};
	LUM_ENABLE_ENUM_BITFLAG_OPERATIONS( rhi::ShaderStageFlag );

	using ShaderStageFlags = Flags<ShaderStageFlag>;

	// Source and entry point used to compile one pipeline shader stage.
	struct ShaderInfo {

		Path m_Path{}; // Path to shader from project's root
		ShaderStageFlag m_Stage{};
		String m_EntryPoint{};

	};

} // namespace lum::rhi
