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

#include "Core/CoreTypes.hpp"
#include "Core/Limits.hpp"
#include "Core/Math/Mat4.hpp"
#include "Core/Math/Vec4.hpp"
#include "Core/Utils/FixedVector.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/MeshBuilder.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"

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

	class GeometryPass : public IRenderPass {
	public:

		void Setup( const PassSetupInfo& info, PassBuilder& builder ) override;
		void Execute( PassContext& ctx ) override;

		void SubmitInstance( const RenderInstance& instance );

		GeometryOutputs GetOutputs( ) const noexcept {
			return m_Outputs;
		}

	private:

		GeometryOutputs m_Outputs{};
		SafePtr<RendererContext> m_Ctx = nullptr;

		std::array<MaterialGPU, limits::k_MaxDrawCallsPerFrame + 1> m_MaterialData{};
		std::array<DrawPushConstants, limits::k_MaxDrawCallsPerFrame> m_DrawPushConstants{};
		std::unordered_map<const CMaterialInstance*, uint32> m_MaterialIndices{};
		MeshBuilder m_MeshBuilder{};

		constexpr inline static usize s_TempSize = 64;

		FixedVector<RenderInstance, limits::k_MaxDrawCallsPerFrame> m_PendingInstances{};
		FixedVector<RenderInstance, s_TempSize> m_TemporaryInstances{};

		rhi::ResourceLayoutHandle m_ResourceLayout{};
		rhi::ResourceSetHandle m_ResourceSet{};
		rhi::BufferHandle m_MaterialUbo{};
		rhi::PipelineHandle m_GeometryPipeline{};

		SafePtr<const CameraUniform> m_CameraUniform = nullptr;

		void draw_instance( const RenderInstance& instance, uint32 drawIndex, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void draw_mesh( const RenderInstance& instance, rhi::CommandBuffer& cmdBuffer ) noexcept;
		void send_materials( rhi::CommandBuffer& cmdBuffer ) noexcept;


	};

} // namespace lum::render
