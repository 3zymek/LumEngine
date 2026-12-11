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
#include "Core/Utils/Flags.hpp"
#include "Core/Utils/StrongID.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"

namespace lum::render {

	using GraphID = uint32;

	enum class ResourceAccess : uint8 {
		Read = 0U,
		Write
	};

	using GraphImageID = StrongID<struct GraphImageTag, GraphID>;
	using GraphPassID = StrongID<struct GraphPassTag, GraphID>;

	struct GraphImageDeclaration {

		rhi::ImageUse m_Use{};
		rhi::ShaderStageFlags m_Stages{};
		ResourceAccess m_Access{};

	};

	struct GraphImageCreateInfo {

		rhi::ImageCreateInfo m_RhiInfo{};
		bool m_AlignExtentToWindow = false;

	};

	struct GraphImage {

		GraphImageCreateInfo m_CreateInfo{};
		rhi::ImageHandle m_Handle{};

		std::vector<GraphPassID> m_Writers{};
		std::vector<GraphPassID> m_Readers{};

	};

} // namespace lum::render