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

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Core/CoreDefines.hpp"
#include "Core/Math/Vec4.hpp"

namespace lum {
	namespace rhi { class CommandBuffer; }
} // namespace lum

namespace lum::render {

	class DeferredBuffer;

	struct LUM_API DirectionalLight{

		Vector4 m_Direction = Vector4( 0.0f, 0.0f, -1.0f, 0.0f );
		Vector4 m_Color = Vector4( 1.0f );
		float32 m_Intensity = 1.0f;

	};

	/*
	struct SpotLight {

	};

	struct PointLight {
		Vector3 m_Position{};
		float32 m_Intensity{};
		Vector3 m_Color{};
		float32 m_Radius{};
	};
	*/

	class LightPass : public IRenderPass {
	public:

		void Setup( const PassSetupInfo& info, PassBuilder& builder ) override;
		void Execute( PassContext& ctx ) override;
		void OnResourcesCreated( PassContext& ctx ) override;
		void OnResize( PassContext& ctx, uint32 width, uint32 height ) override;

		void SetInputs( GeometryOutputs out ) noexcept;
		GraphImageID GetOutputs( ) noexcept;

		void SetDirectionalLight( const DirectionalLight& light ) noexcept;

	private:

		SafePtr<RendererContext> m_Ctx = nullptr;
		SafePtr<const CameraUniform> m_CameraUniform = nullptr;

		DirectionalLight m_DirLight{};

		GraphImageID m_Albedo{};
		GraphImageID m_Depth{};
		GraphImageID m_Normal{};
		GraphImageID m_Lit{};

		rhi::BufferHandle m_DirLightUbo{};
		rhi::BufferHandle m_CameraUbo{};
		rhi::SamplerHandle m_FrameSampler{};

		rhi::PipelineHandle m_LightsPipeline{};
		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};

		void setup_images( PassBuilder& builder );
		void setup_resource_set( );
		void setup_pipeline( );
		void setup_sampler( );
		void setup_buffer( );
		void update_resource_set( PassContext& ctx ) noexcept;

	};

} // namespace lum
