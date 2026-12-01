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
#include "Core/Utils/HandlePool.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"

namespace lum::rhi {

	using ResourceSetID = uint32;
	using ResourceLayoutID = uint32;

	namespace detail {
		struct ResourceSetTag {};
		struct ResourceLayoutTag {};
	} // namespace detail
	
	using ResourceSetHandle = BaseHandle<detail::ResourceSetTag, ResourceSetID>;
	using ResourceLayoutHandle = BaseHandle<detail::ResourceLayoutTag, ResourceLayoutID>;

	// Resource categories that may be declared at a shader binding.
	enum class ResourceType : uint8 {
		Sampler = 0U,   // Sampler state used when reading an image.
		SampledImage,   // Image exposed for shader sampling.
		StorageImage,   // Image exposed for shader reads, writes or both.
		UniformBuffer,  // Read-only buffer data exposed as uniforms.
		StorageBuffer   // Buffer data exposed for shader reads or writes.
	};

	// One binding declaration in a resource layout.
	struct ResourceSetBinding {

		uint32 m_Binding{};
		uint32 m_ResourceCount{};
		ShaderStageFlags m_ShaderStages{};
		ResourceType m_Type{};

	};

	// Binding declarations used to create a resource layout.
	struct ResourceLayoutCreateInfo {

		std::vector<ResourceSetBinding> m_Bindings{};

	};

	// Layout required to allocate a resource set.
	struct ResourceSetCreateInfo {

		ResourceLayoutHandle m_Layout{};

	};


} // namespace lum::rhi
