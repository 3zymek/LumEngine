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
	struct GeometryOutputs;

	class NScreenPass : public IRenderPass {
	public:

		void Setup( const PassSetupInfo& info, PassBuilder& builder ) override;
		void Execute( ExecutePassContext& ctx ) override;
		void SetInputs( GeometryOutputs outputs );
		void RefreshResources( ) override {}

		/* TODO:
		1. Finish ScreenPass as Interface derived
		2. Chain it with GeometryPass in renderer using RenderGraph
		3. Try to make it fast and work
		*/


	private:

		SafePtr<RendererContext> m_Ctx = nullptr;

		GraphImageID m_ScreenImage{};
		GraphImageID m_AlbedoImage{};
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

		bool m_UpdateResourceSet = true;

		void setup_resources( );
		void update_resource_set( ExecutePassContext& ctx );
		void create_main_pipeline( );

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