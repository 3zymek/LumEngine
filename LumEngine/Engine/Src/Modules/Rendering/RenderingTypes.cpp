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

#include "Rendering/RenderingTypes.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Math/MathUtils.hpp"
#include "Core/Math/MatrixOperations.hpp"
#include "Core/Math/ScalarConstants.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Math/Vec4.hpp"
#include "Core/Utils/LogMacros.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandDescriptors.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"

namespace lum::render {

	void CameraUniform::Initialize( RendererContext& ctx ) {

		ctx.Assert( );
		m_Ctx = ctx;

		setup( );
		update_resource_set( );

	}

	void CameraUniform::UpdateCameraData( const CameraData& data ) {

		m_PendingCamera.m_View = LookAt( data.m_Position, data.m_Position + data.m_Front, data.m_Up );

		m_PendingCamera.m_Projection = Perspective(
			Radians( data.m_Fov ),
			data.m_AspectRatio,
			0.01f,
			10000.0f
		);

		m_PendingCamera.m_InvertedProjection = Inverse( m_PendingCamera.m_Projection );

		auto& pos = data.m_Position;
		m_PendingCamera.m_Position = Vector4( pos.m_X, pos.m_Y, pos.m_Z, 0.0f );

	}

	void CameraUniform::SendToGPU( ) {

		rhi::cmd::UpdateBuffer update{};
		update.m_Buffer = m_Buffer;
		update.m_DataSize = sizeof( m_PendingCamera );
		update.m_NewData = &m_PendingCamera;
		update.m_Offset = 0;

		rhi::CommandBuffer cmdBuff{};
		cmdBuff.Push( update );

		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuff );

	}

	void CameraUniform::setup( ) {

		{ // Resource Layout

			rhi::ResourceLayoutCreateInfo info{};
			rhi::ResourceSetBinding binding{};
			binding.m_Binding = LUMSB_CAMERA_DATA;
			binding.m_ResourceCount = 1;
			binding.m_ShaderStages = rhi::ShaderStageFlag::Fragment | rhi::ShaderStageFlag::Vertex;
			binding.m_Type = rhi::ResourceType::UniformBuffer;
			info.m_Bindings.push_back( binding );

			m_ResourceLayout = m_Ctx( ).m_RenderDevice( ).CreateResourceLayout( info );

		}

		{ // Resource Set
			rhi::ResourceSetCreateInfo info{};
			info.m_Layout = m_ResourceLayout;
			m_ResourceSet = m_Ctx( ).m_RenderDevice( ).CreateResourceSet( info );
		}

		{ // Uniform Buffer

			rhi::BufferCreateInfo info{};
			info.m_BufferSize = sizeof( CameraGPU );
			info.m_Usage = rhi::BufferUsageFlag::Uniform | rhi::BufferUsageFlag::TransferDestination;
			m_Buffer = m_Ctx( ).m_RenderDevice( ).CreateBuffer( info );

		}

	}
	void CameraUniform::update_resource_set( ) {

		rhi::cmd::UpdateResourceSet updateSet{};
		updateSet.m_SetHandle = m_ResourceSet;

		rhi::UpdateBufferInfo bufferInfo{};
		bufferInfo.m_ArrayIndex = 0;
		bufferInfo.m_Binding = LUMSB_CAMERA_DATA;
		bufferInfo.m_BufferHandle = m_Buffer;
		bufferInfo.m_Offset = 0;
		bufferInfo.m_Range = sizeof( m_PendingCamera );
		updateSet.m_BufferInfos.PushBack( bufferInfo );

		rhi::CommandBuffer cmdBuff{};
		cmdBuff.Push( updateSet );
		m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuff );

	}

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