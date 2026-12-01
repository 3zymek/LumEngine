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
#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"

namespace lum::rhi {

    /* @brief Describes a buffer resource update within a resource set.
    * Specifies the buffer and the range of data associated with a descriptor binding.
    */
    struct LUM_API UpdateBufferInfo {

        // Handle of the buffer to bind.
        BufferHandle m_BufferHandle{};

        // Byte offset into the buffer.
        uint64 m_Offset = 0;

        // Size of the buffer range in bytes.
        uint64 m_Range = 0;

        // Array element index within the descriptor binding.
        uint32 m_ArrayIndex = 0;

        // Descriptor binding index.
        uint32 m_Binding = 0;

    };

    /* @brief Describes an image resource update within a resource set.
    * Specifies the image and sampler associated with a descriptor binding.
    */
    struct LUM_API UpdateImageInfo {

        // Handle of the image to bind.
        ImageHandle m_ImageHandle{};

        // Array element index within the descriptor binding.
        uint32 m_ArrayIndex = 0;

        // Descriptor binding index.
        uint32 m_Binding = 0;

    };

    struct LUM_API UpdateSamplerInfo {

        SamplerHandle m_SamplerHandle{};

        uint32 m_ArrayIndex = 0;

        uint32 m_Binding = 0;

    };


    /* @brief Specifies how an attachment's existing contents are handled
    * at the beginning of a rendering operation.
    */
    enum class LUM_API LoadOp : uint8 {
        Load = 0U, // Preserve the existing attachment contents.
        Clear, // Clear the attachment using the specified clear value.
        DontCare, // Discard the existing attachment contents.
    };

    /* @brief Specifies whether attachment contents are preserved
    * after a rendering operation finishes.
    */
    enum class LUM_API StoreOp : uint8 {
        Store = 0U, // Preserve the rendered attachment contents.

        DontCare // Discard the attachment contents after rendering.
    };

    /* @brief Describes an image attachment used during a rendering operation.
    * Contains the image resource, load/store operations and optional clear values.
    */
    struct LUM_API RenderingAttachment {

        // Handle of the image used as the rendering attachment.
        ImageHandle m_Image{};

        // Operation performed on the attachment before rendering begins.
        LoadOp m_LoadOp = LoadOp::DontCare;

        // Operation performed on the attachment after rendering finishes.
        StoreOp m_StoreOp = StoreOp::DontCare;

        /* @brief Union containing the value used to clear the attachment.
        * The active member depends on the attachment type.
        */
        union ClearValue {

            // RGBA color used when clearing a color attachment.
            struct {
                Vector4 m_RGBA{};
            } m_Color;

            // Depth and stencil values used when clearing a depth/stencil attachment.
            struct {
                float32 m_Depth{};
                uint32 m_Stencil{};
            } m_DepthStencil;

            // Creates a clear value for a color attachment.
            static constexpr ClearValue Color(Vector4 color) noexcept {
                return ClearValue{
                    .m_Color = { color }
                };
            }

            // Creates a clear value for a depth/stencil attachment.
            static constexpr ClearValue DepthStencil(float32 depth, uint32 stencil) {
                return ClearValue{
                    .m_DepthStencil = { depth, stencil }
                };
            }

        } m_ClearValue{};

    };

} // namespace lum::rhi
