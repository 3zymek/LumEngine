#pragma once

#include "Core/CoreTypes.hpp"
#include "Core/Utils/HandlePool.hpp"

namespace lum::rhi {

    using SamplerID = uint32;
    namespace detail {
        struct SamplerTag {};
    } // namespace detail

    using SamplerHandle = BaseHandle<detail::SamplerTag, SamplerID>;

    // Texel selection rule used when sampling a texture.
    enum class SamplerFilter {
        Linear,  // Interpolate neighboring texels or mip levels.
        Nearest  // Select the closest texel or mip level without interpolation.
    };

    // Addressing behavior applied when texture coordinates leave the image bounds.
    enum class SamplerWrap {
        Repeat,         // Wrap coordinates to repeat the image periodically.
        RepeatMirrored, // Repeat the image while mirroring every other period.
        ClampEdge,      // Clamp coordinates to the nearest edge texel.
        ClampBorder     // Return the configured border color outside the image.
    };

    // Sampling and addressing parameters for a GPU sampler.
    struct SamplerCreateInfo {

        // Filter that applies to texture, when texture is magnified ( scaled up )
        SamplerFilter m_MagFilter{};
        // Filter that applies to texture, when texture is minified ( scaled down )
        SamplerFilter m_MinFilter{};

        SamplerFilter m_MipmapFilter{};

        // How texture is acting out of bounds on s( x ) axis ( when s > 1 )
        SamplerWrap m_WrapU{};
        // How texture is acting out of bounds on t( y ) axis ( when t > 1 )
        SamplerWrap m_WrapV{};
        // How texture is acting out of bounds on r( z ) axis ( when r > 1, ONLY FOR 3D TEXTURES )
        SamplerWrap m_WrapW{};

        float32 m_MinLod = 0.0f;
        float32 m_MaxLod = 11.0f; // 11.0f For full mipmaps
        float32 m_MipLodBias = 0.0f;

        // Level of anisotropic filtering ( sharpens textures at steep viewing angles, prevents blur and stretch ) 0 for disabled
        float32 m_Anisotropy = 0.0f;
        float32 m_MaxAnisotropy = 1.0f;

    };

    struct Sampler {

    };

}
