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
#include <array>
#include <unordered_map>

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

		Vector4 m_BaseColor = Vector4(1.0f);
		float32 m_Roughness = 0.5f;
		float32 m_Metalness = 0.0f;

		float32 _m_Pad[2]{};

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
		uint32 _m_Pad[3]{};
	};

	struct GeometryOutputs {
		GraphImage m_Albedo{};
		GraphImage m_Normal{};
		GraphImage m_Depth{};
	};

	class NGeometryPass : public IRenderPass {
	public:

		void Setup(const RenderPassSetupInfo& info, RenderPassBuilder& builder) override {

			{ // Albedo attachment

				rhi::ImageCreateInfo info{};
				info.m_ArrayLayers = 1;
				info.m_MipmapLevels = 1;
				info.m_Extent = { extent.m_Width, extent.m_Height, 1 };
				info.m_Dimension = rhi::ImageDimension::Image2D;
				info.m_Format = rhi::ImageFormat::RGBA16_FLOAT;
				info.m_SampleCount = rhi::SampleCount::Sample1;
				info.m_ViewType = rhi::ImageViewType::Default;
				info.m_UsageFlags = rhi::ImageUsageFlag::ColorAttachment | rhi::ImageUsageFlag::ShaderSampled;

				m_Outputs.m_Albedo = builder.CreateImage(info, ResourceAccess::Write);

			}

			{ // Depth attachment

				rhi::ImageCreateInfo info{};
				info.m_ArrayLayers = 1;
				info.m_MipmapLevels = 1;
				info.m_Extent = { extent.m_Width, extent.m_Height, 1 };
				info.m_Dimension = rhi::ImageDimension::Image2D;
				info.m_Format = rhi::ImageFormat::D32_FLOAT;
				info.m_SampleCount = rhi::SampleCount::Sample1;
				info.m_ViewType = rhi::ImageViewType::Default;
				info.m_UsageFlags = rhi::ImageUsageFlag::DepthStencilAttachment | rhi::ImageUsageFlag::ShaderSampled;

				m_Outputs.m_Depth = builder.CreateImage(info, ResourceAccess::Write);

			}

			{ // Normal attachment

				rhi::ImageCreateInfo info{};
				info.m_ArrayLayers = 1;
				info.m_MipmapLevels = 1;
				info.m_Extent = { extent.m_Width, extent.m_Height, 1 };
				info.m_Dimension = rhi::ImageDimension::Image2D;
				info.m_Format = rhi::ImageFormat::RGBA16_FLOAT;
				info.m_SampleCount = rhi::SampleCount::Sample1;
				info.m_ViewType = rhi::ImageViewType::Default;
				info.m_UsageFlags = rhi::ImageUsageFlag::ColorAttachment | rhi::ImageUsageFlag::ShaderSampled;

				m_Outputs.m_Normal = builder.CreateImage(info, ResourceAccess::Write);

			}

		}
		void RefreshResources() override {

		}
		void Execute() override {

		}

		GeometryOutputs GetOutputs() const noexcept {
			return m_Outputs;
		}

	private:

		GeometryOutputs m_Outputs{};

	};

	class GeometryPass {
	public:

		GeometryPass() = default;

		void Initialize(RendererContext& ctx);
		void SubmitInstance(const RenderInstance& instance);
		void SubmitCameraData(const CameraData& data);
		void Execute();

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

		void draw_instance(const RenderInstance& instance, uint32 drawIndex, rhi::CommandBuffer& cmdBuffer) noexcept;
		void draw_mesh(const RenderInstance& instance, rhi::CommandBuffer& cmdBuffer) noexcept;
		void send_materials(rhi::CommandBuffer& cmdBuffer) noexcept;
		void send_camera(rhi::CommandBuffer& cmdBuffer) noexcept;

	};

} // namespace lum::render
