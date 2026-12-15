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

#include <array>

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Math/Mat4.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Math/Vec4.hpp"
#include "Core/Utils/Assert.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"

namespace lum {

	//====Forward declarations=====
	struct CTransform;
	struct CStaticMesh;
	struct CMaterialInstance;
	class Path;
	namespace rhi {
		class IRenderDevice;
	} // namespace rhi
	namespace ev {
		class EventBus;
	} // namespace ev
	//=============================

	namespace render {

		class RendererContext {
		public:

			SafePtr<rhi::IRenderDevice> m_RenderDevice = nullptr;
			SafePtr<ev::EventBus> m_EventBus = nullptr;

			void Assert( ) const {
				LUM_ASSERT( m_RenderDevice, "RendererContext: IRenderDevice is nullptr" );
				LUM_ASSERT( m_EventBus, "RendererContext: EventBus is nullptr" );
			}

		};

		struct CameraData {

			Vector3 m_Position{};
			Vector3 m_Front{};
			Vector3 m_Up{};
			Vector3 m_Right{};
			float32 m_Fov = 60.0f; // In degrees
			float32 m_AspectRatio = 0.0f;

		};

		struct CameraGPU {

			Matrix4 m_View{};
			Matrix4 m_Projection{};
			Matrix4 m_InvertedProjection{};
			Vector4 m_Position{};

		};


		class CameraUniform {
		public:

			rhi::ResourceLayoutHandle m_ResourceLayout{};
			rhi::ResourceSetHandle m_ResourceSet{};
			rhi::BufferHandle m_Buffer{};

			void Initialize( RendererContext& ctx );
			void UpdateCameraData( const CameraData& data );
			void SendToGPU( );

		private:

			SafePtr<RendererContext> m_Ctx = nullptr;
			CameraGPU m_PendingCamera{};

			void setup( );
			void update_resource_set( );

		};

		struct LUM_API RenderInstance {

			SafePtr<CTransform> m_Transform = nullptr;
			SafePtr<CStaticMesh> m_StaticMesh = nullptr;
			SafePtr<CMaterialInstance> m_Material = nullptr;

		};

		std::array<ImageData, 6> LoadEquirectangularToCubemap( const Path& path );

	} // namespace render


} // namespace lum