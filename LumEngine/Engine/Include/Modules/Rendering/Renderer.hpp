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

#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/Passes/LightPass.hpp"
#include "Rendering/Passes/SkyboxPass.hpp"
#include "Rendering/Pipeline/RenderGraph.hpp"
#include "Rendering/RenderingTypes.hpp"

namespace lum {

	namespace ev {
		class EventBus;
	} // namespace ev

	namespace render {


		class Renderer {
		public:

			Renderer() = default;

			void Initialize(const RendererContext& ctx, ev::EventBus& bus);
			void SubmitInstance(const RenderInstance& instance) noexcept;
			void SubmitCameraData(const CameraData& data) noexcept;

			void BeginFrame();
			void EndFrame();

		private:

			CameraResources m_CameraResources{};

			RendererContext m_Ctx{};
			RenderGraph m_Graph{};

			GeometryPass m_GeometryPass{};
			LightPass m_LightPass{};
			SkyboxPass m_SkyboxPass{};
			ScreenPass m_ScreenPass{};

		};

	} // namespace render

} // namespace lum
