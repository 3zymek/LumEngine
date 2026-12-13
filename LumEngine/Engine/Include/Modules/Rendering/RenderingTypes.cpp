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
#include "Core/CorePch.hpp"

#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Utils/LogMacros.hpp"
#include "Core/Math/ScalarConstants.hpp"

namespace lum::render {

	std::array<ImageData, 6> LoadEquirectangularToCubemap( const Path& path ) {

		auto faceUvToDir = []( usize faceIdx, float32 u, float32 v ) -> Vector3 {
			switch (faceIdx) {
				case 0: return { u, -v,  1.0f }; // +Z (Front)
				case 1: return { -u, -v, -1.0f }; // -Z (Back)
				case 2: return { 1.0f, -v, -u }; // +X (Right)
				case 3: return { -1.0f, -v,  u }; // -X (Left)
				case 4: return { u,  1.0f,  v }; // +Y (Top)
				case 5: return { u, -1.0f, -v }; // -Y (Bottom)
				default: return { 0.0f, 0.0f, 1.0f };
			}
			};

		auto loadedHandle = ResourceRegistry::GetStatic( ).LoadResourceFromFile<ResourceType::Image>( path );
		auto dataOpt = ResourceRegistry::GetStatic( ).GetCachedImage( loadedHandle );

		if (!dataOpt) {
			LUM_LOG_ERROR( "Failed to load equirectangular image" );
			return {};
		}

		const auto& data = dataOpt.Value( );

		if (data.m_Width == 0 || data.m_Height == 0 || data.m_Channels == 0 || data.m_Pixels.empty( )) {
			LUM_LOG_ERROR( "Invalid equirectangular image dimensions or pixel buffer" );
			return {};
		}

		const usize faceSize = std::max<usize>( 1, data.m_Width / 4 );
		const float32 invFaceSize = 1.0f / static_cast<float32>(faceSize);
		const float32 srcW = static_cast<float32>(data.m_Width);
		const float32 srcH = static_cast<float32>(data.m_Height);
		constexpr float32 twoPi = 2.0f * Pi<float32>( );
		constexpr float32 pi = Pi<float32>( );

		std::array<ImageData, 6> faces{};

		for (usize f = 0; f < faces.size( ); f++) {

			faces[ f ].m_Width = faceSize;
			faces[ f ].m_Height = faceSize;
			faces[ f ].m_Channels = data.m_Channels;
			faces[ f ].m_Pixels.resize( faceSize * faceSize * data.m_Channels );

			for (usize y = 0; y < faceSize; y++) {
				const float32 v = (2.0f * (static_cast<float32>( y ) + 0.5f)) * invFaceSize - 1.0f;

				for (usize x = 0; x < faceSize; x++) {
					const float32 u = (2.0f * (static_cast<float32>( x ) + 0.5f)) * invFaceSize - 1.0f;

					Vector3 dir = Normalize( faceUvToDir( f, u, v ) );

					float32 eqU = std::atan2( dir.m_X, dir.m_Z ) / twoPi + 0.5f;
					float32 eqV = 0.5f - std::asin( std::clamp( dir.m_Y, -1.0f, 1.0f ) ) / pi;

					eqU = eqU - std::floor( eqU );
					eqV = std::clamp( eqV, 0.0f, 0.999999f );

					const usize srcX = std::min( static_cast<usize>(eqU * srcW), static_cast<usize>(data.m_Width - 1) );
					const usize srcY = std::min( static_cast<usize>(eqV * srcH), static_cast<usize>(data.m_Height - 1) );

					const usize srcIdx = (srcY * data.m_Width + srcX) * data.m_Channels;
					const usize dstIdx = (y * faceSize + x) * data.m_Channels;

					for (usize c = 0; c < data.m_Channels; c++) {
						faces[ f ].m_Pixels[ dstIdx + c ] = data.m_Pixels[ srcIdx + c ];
					}
				}
			}
		}

		return faces;
	}

} // namespace lum::render