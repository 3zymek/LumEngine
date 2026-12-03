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

#include "Core/CoreDefines.hpp"
#include "Rendering/DeferredBuffer.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/Passes/LightPass.hpp"
#include "Rendering/RenderGraph.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum {

	namespace ev {
		class EventBus;
	} // namespace ev

	namespace render {

		class LUM_API Renderer {
		public:

			Renderer( ) = default;

			void Initialize( const RendererContext& ctx, ev::EventBus& bus );
			const rhi::ImageHandle GetFrameTexture( ) const noexcept;
			void SubmitInstance( const RenderInstance& instance ) noexcept;
			void SubmitCameraData( const CameraData& data ) noexcept;

			void BeginFrame( );
			void EndFrame( );

		private:

			RendererContext m_Ctx{};
			bool m_RefreshResources = false;

			DeferredBuffer m_DeferredBuffer{};

			NGeometryPass m_GeometryPass{};
			LightPass m_LightPass{};
			NScreenPass m_ScreenPass{};

			RenderGraph m_Graph{};

		};

	} // namespace render

} // namespace lum
