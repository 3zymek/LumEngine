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

#include <span>
#include <type_traits>
#include <vector>

#include "Core/Utils/Assert.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum::rhi {

	class IRenderDevice;

	// Base marker for command payloads serialized into a CommandBuffer.
	struct Command {};
	// Serialized command tags used by the backend to decode each command payload.
	enum class CommandType : uint8 {
		DrawIndexed = 0U,   // Issue an indexed draw.
		Draw,               // Issue a non-indexed draw.
		BindPipeline,       // Bind a graphics or compute pipeline.
		BindTexture,        // Bind a texture resource.
		BindVertexBuffers,  // Bind vertex buffers for subsequent draws.
		BindElementBuffer,  // Bind the index buffer for indexed draws.
		BindResourceSet,    // Bind a shader resource set.
		SetViewport,        // Set viewport coordinates and depth range.
		SetScissors,        // Set the framebuffer scissor region.
		UpdateResourceSet,  // Write resource handles into a resource set.
		TransferImage,      // Upload image data to a GPU image.
		PushConstants,      // Update shader push constant data.
		BeginRendering,     // Begin rendering with the declared attachments.
		EndRendering,       // End the active rendering operation.
		CopyImage,          // Copy image contents between image resources.
		UpdateBuffer,       // Write data into a GPU buffer.
		TransitionImage     // Request an image state transition for a declared use.
	};

	template<typename tType>
	concept cHasCmdType = requires(tType t) {
		t.s_Type;
	};

#	define LUM_RHI_CMD_TYPE( type ) \
		static inline constexpr CommandType s_Type = type
#	define LUM_RHI_CMD_RENDERING_INACTIVE( ) \
		static inline constexpr bool s_RenderingInactive = true

	// Stores typed RHI commands as a byte stream for backend decoding.
	class CommandBuffer {
	public:

		template<typename tCommand>
			requires ( std::is_convertible_v<tCommand, Command> && cHasCmdType<tCommand> )
		void Push( const tCommand& data ) {
			append_command( tCommand::s_Type, data );
		}

		// Exposes the serialized commands to the render backend.
		std::span<uint8> GetByteStream( ) {
			return m_Buffer;
		}

		void Clear( ) noexcept {
			m_Buffer.clear( );
		}

	protected:

		template<typename tCommand>
		void append_command( CommandType type, const tCommand& data ) {

			static_assert(
				std::is_trivially_copyable_v<tCommand> && 
			   "Command type is not trivially copyable"
			);

			append_bytes( &type, sizeof( CommandType ), m_Buffer );
			append_bytes( &data, sizeof( tCommand ), m_Buffer );
			
		}

		void append_bytes( const void* data, usize size, std::vector<uint8>& buffer ) {
			usize oldSize = buffer.size( );
			buffer.resize( oldSize + size );
			std::memcpy( buffer.data( ) + oldSize, data, size );
		}

		std::vector<uint8> m_Buffer{};

	};

} // namespace lum::rhi
