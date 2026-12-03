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
#include <unordered_map>
#include <vector>

#include "Core/CoreTypes.hpp"
#include "Core/Limits.hpp"
#include "Core/Math/Mat4.hpp"
#include "Core/Utils/FixedVector.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/MeshBuilder.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rendering/RenderGraph.hpp"
#include "Rendering/RenderPass.hpp"

namespace lum {

	struct CMaterialInstance;
	class DeferredBuffer;

	namespace rhi {
		class CommandBuffer;
	} // namespace rhi

} // namespace lum

namespace lum::render {

	struct alignas(16) MaterialGPU {

		Vector4 m_BaseColor = Vector4( 1.0f );
		float32 m_Roughness = 0.5f;
		float32 m_Metalness = 0.0f;

		float32 _m_Pad[ 2 ]{};

	};

	struct CameraGPU {
		Matrix4 m_View{};
		Matrix4 m_Projection{};
		Matrix4 m_InvertedProjection{};
		Vector4 m_Position{};
	};

	struct alignas(16) DrawPushConstants {
		Matrix4 m_Model{};
		uint32 m_MaterialIndex = 0;
		uint32 _m_Pad[ 3 ]{};
	};

	struct GeometryOutputs {
		GraphImageID m_Albedo{};
		GraphImageID m_Normal{};
		GraphImageID m_Depth{};
	};

	class NGeometryPass : public IRenderPass {
	public:

		void Setup( const PassSetupInfo& info, PassBuilder& builder ) override;
		void RefreshResources( ) override {}
		void Execute( ExecutePassContext& ctx ) override;
		void SubmitInstance( const RenderInstance& instance );
		void SubmitCameraData( const CameraData& data );

		GeometryOutputs GetOutputs( ) const noexcept {
			return m_Outputs;
		}

	private:

		GeometryOutputs m_Outputs{};
		SafePtr<RendererContext> m_Ctx = nullptr;

		CameraGPU m_PendingCamera{};
		std::array<MaterialGPU, limits::k_MaxDrawCallsPerFrame + 1> m_MaterialData{};
		std::array<DrawPushConstants, limits::k_MaxDrawCallsPerFrame> m_DrawPushConstants{};
		std::unordered_map<const CMaterialInstance*, uint32> m_MaterialIndices{};
		MeshBuilder m_MeshBuilder{};

		constexpr inline static usize s_TempSize = 64;

		FixedVector<RenderInstance, limits::k_MaxDrawCallsPerFrame> m_PendingInstances{};
		FixedVector<RenderInstance, s_TempSize> m_TemporaryInstances{};

		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};
		rhi::BufferHandle m_CameraUbo{};
		rhi::BufferHandle m_MaterialUbo{};
		rhi::PipelineHandle m_GeometryPipeline{};


		void draw_instance( const RenderInstance& instance, uint32 drawIndex, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void draw_mesh( const RenderInstance& instance, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void send_materials( rhi::CommandBuffer& cmdBuffer ) noexcept;
		void send_camera( rhi::CommandBuffer& cmdBuffer ) noexcept;


	};








	class GeometryPass {
	public:

		GeometryPass( ) = default;

		void Initialize( RendererContext& ctx );
		void SubmitInstance( const RenderInstance& instance );
		void SubmitCameraData( const CameraData& data );
		void Execute( );

	private:

		SafePtr<RendererContext> m_Ctx = nullptr;

		CameraGPU m_PendingCamera{};
		std::array<MaterialGPU, limits::k_MaxDrawCallsPerFrame + 1> m_MaterialData{};
		std::array<DrawPushConstants, limits::k_MaxDrawCallsPerFrame> m_DrawPushConstants{};
		std::unordered_map<const CMaterialInstance*, uint32> m_MaterialIndices{};
		MeshBuilder m_MeshBuilder{};

		constexpr inline static usize s_TempSize = 64;

		FixedVector<RenderInstance, limits::k_MaxDrawCallsPerFrame> m_PendingInstances{};
		FixedVector<RenderInstance, s_TempSize> m_TemporaryInstances{};

		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};
		rhi::BufferHandle m_CameraUbo{};
		rhi::BufferHandle m_MaterialUbo{};
		rhi::PipelineHandle m_GeometryPipeline{};

		void draw_instance( const RenderInstance& instance, uint32 drawIndex, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void draw_mesh( const RenderInstance& instance, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void send_materials( rhi::CommandBuffer& cmdBuffer ) noexcept;
		void send_camera( rhi::CommandBuffer& cmdBuffer ) noexcept;

	};

} // namespace lum::render
