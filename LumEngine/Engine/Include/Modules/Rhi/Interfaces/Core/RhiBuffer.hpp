#pragma once

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Flags.hpp"
#include "Core/Utils/HandlePool.hpp"

namespace lum::rhi {

	using BufferID = uint32;
	namespace detail {
		struct BufferTag {};
	} // namespace detail

	using BufferHandle = BaseHandle<detail::BufferTag, BufferID>;

	// GPU operations for which a buffer allocation may be used. Combine flags for shared roles.
	enum class BufferUsageFlag : bitfield {
		Vertex = 1 << 0,          // Vertex attributes read by draw commands.
		Element = 1 << 1,         // Indices read by indexed draw commands.
		Uniform = 1 << 2,         // Uniform data read through shader resource bindings.
		ShaderStorage = 1 << 3,   // Readable or writable shader storage data.

		TransferSource = 1 << 4,      // Source data for buffer or image transfer operations.
		TransferDestination = 1 << 5 // Destination data for buffer or image transfer operations.
	};
	LUM_ENABLE_ENUM_BITFLAG_OPERATIONS( rhi::BufferUsageFlag );

	using BufferUsageFlags = Flags<BufferUsageFlag>;

	// Parameters used to allocate and optionally initialize a GPU buffer.
	struct BufferCreateInfo {

		BufferUsageFlags m_Usage{};

		// Allocated capacity and initial data length, in bytes.
		usize m_BufferSize = 0;
		usize m_DataSize = 0;
		const void* m_Data = nullptr; // Can be null

	};

	// Runtime properties retained for a created buffer.
	struct BufferInfo {

		BufferUsageFlags m_Usage{};
		usize m_Size = 0;

	};

} // namespace lum::rhi
