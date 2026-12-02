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

#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Core/Utils/SafePtr.hpp"

#include "Rendering/RenderGraph.hpp"
#include "Rendering/RenderPass.hpp"

namespace lum::render {

	class RendererContext;


	class NScreenPass : public IRenderPass {
	public:

		void Setup( const RenderPassSetupInfo& info, RenderPassBuilder& builder ) override;
		void Execute( ) override;

		/* TODO:
		1. Finish ScreenPass as Interface derived
		2. Chain it with GeometryPass in renderer using RenderGraph
		3. Try to make it fast and work
		*/


	private:


	};







	class ScreenPass {
	public:

		void Initialize( RendererContext& ctx );
		void RefreshResources( );
		void Execute( );

	private:

		SafePtr<RendererContext> m_Ctx = nullptr;

		rhi::ImageHandle m_Image{};
		rhi::SamplerHandle m_Sampler{};

		rhi::PipelineHandle m_Pipeline{};
		rhi::BufferHandle m_VertexBuffer{};
		rhi::BufferHandle m_ElementBuffer{};

		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};

		static inline const std::vector<rhi::Vertex> s_Vertices = {
			{ { -1.0f, -1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f },{ 0.0f, 0.0f } },
			{ { 1.0f, -1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f },{ 1.0f, 0.0f } },
			{ { 1.0f,  1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f },{ 1.0f, 1.0f } },
			{ { -1.0f,  1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f },{ 0.0f, 1.0f } }
		};

		static inline const std::vector<uint32> s_Indices = {
			0, 1, 2,
			2, 3, 0
		};

		void setup_resources( );
		void update_resource_set( );
		void create_screen_quad_primitives( );
		void create_main_pipeline( );

	};

} // namespace lum::render