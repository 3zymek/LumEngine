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
#include <vector>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/RhiTypes.hpp"
#include <Rhi/Interfaces/Core/RhiCommandBuffer.hpp>

namespace lum::render {

	class SkyboxPass : public IRenderPass {
	public:

		void Setup( const PassSetupInfo& info, PassBuilder& builder ) override;
		void Execute( PassContext& ctx ) override;
		void OnResourcesCreated( PassContext& ctx ) override;

		void SetInputs( GraphImageID input, GraphImageID depth );
		GraphImageID GetOutputImage( ) const noexcept;
		void SetEquirectangularCubemapImage( std::array<ImageData, 6>& faces );

	private:

		SafePtr<RendererContext> m_Ctx = nullptr;
		SafePtr<const CameraUniform> m_CameraUniform = nullptr;

		rhi::ImageHandle m_CubemapImage{};
		rhi::BufferHandle m_VertexBuffer{};
		rhi::BufferHandle m_ElementBuffer{};
		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};
		rhi::SamplerHandle m_Sampler{};
		rhi::PipelineHandle m_Pipeline{};

		bool m_UpdateResourceSet = false;

		GraphImageID m_InputImage{};
		GraphImageID m_DepthImage{};

		static const inline std::vector<rhi::Vertex> s_CubemapVertices = {

			{ { 1.0f, 1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
			{ { 1.0f, -1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
			{ { -1.0f, -1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
			{ { -1.0f, 1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },

			{ { 1.0f, 1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
			{ { 1.0f, -1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
			{ { -1.0f, -1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
			{ { -1.0f, 1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } }
			
		};

		static const inline std::vector<uint32> s_CubemapIndices = {

			// +Z
			0, 1, 2,
			0, 2, 3,

			// -Z
			7, 6, 5,
			7, 5, 4,

			// +X
			4, 5, 1,
			4, 1, 0,

			// -X
			3, 2, 6,
			3, 6, 7,

			// +Y
			4, 0, 3,
			4, 3, 7,

			// -Y
			1, 5, 6,
			1, 6, 2

		};

		void setup_cubemap_mesh( );
		void create_cubemap_image( const rhi::Extent2D imageExtent );
		void setup_resource_set( );
		void update_resource_set( rhi::CommandBuffer& ctx );
		void setup_sampler( );
		void setup_pipeline( );

	};

} // namespace lum::render
