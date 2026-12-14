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
#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec4.hpp"
#include "Core/Utils/HandlePool.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiShader.hpp"

namespace lum::rhi {

	using PipelineID = uint32;
	namespace detail {
		struct PipelineTag {};
	} // namespace detail

	using PipelineHandle = BaseHandle<detail::PipelineTag, PipelineID>;

	// Rule used to assemble submitted vertices into primitives.
	enum class PrimitiveTopology : uint8 {
		TriangleList = 0U, // Each group of three vertices forms an independent triangle.
		TriangleStrip,      // Each new vertex extends a triangle strip.
		PointList,          // Each vertex forms an independent point.
		LineList,           // Each pair of vertices forms an independent line.
		LineStrip,          // Each new vertex extends a connected line strip.
	};

	struct AssemblyPass {

		PrimitiveTopology m_Topology = PrimitiveTopology::TriangleList;
		bool m_PrimitiveRestart = false;

	};

	enum class CullMode : uint8 {
		None = 0U, // Keep both front-facing and back-facing primitives.
		Front,     // Discard front-facing primitives.
		Back,      // Discard back-facing primitives.
	};

	enum class PolygonMode : uint8 {
		Fill = 0U, // Rasterize polygon interiors.
		Wireframe, // Rasterize polygon edges as lines.
	};

	enum class FrontFace : uint8 {
		CounterClockwise = 0U, // Counter-clockwise vertex order identifies front faces.
		Clockwise             // Clockwise vertex order identifies front faces.
	};

	struct RasterizationPass {

		bool m_RasterizerEnabled = true;

		FrontFace m_FrontFace = FrontFace::Clockwise;
		CullMode m_CullMode = CullMode::Back;
		PolygonMode m_PolygonMode = PolygonMode::Fill;
		float32 m_WireframeWidth = 1.0f;

		bool m_DepthBiasEnabled = false;
		float32 m_DepthBiasConstant = 0.0f;
		float32 m_DepthBiasSlope = 0.0f;
		float32 m_DepthBiasClamp = 0.0f;


	};

	enum class BlendFactor : uint8 {
		Zero = 0U,                 // Blend contribution is zero.
		One,                       // Blend contribution is one.

		SrcColor,                  // Use the source color as the factor.
		OneMinusSrcColor,          // Use one minus the source color as the factor.

		DstColor,                  // Use the destination color as the factor.
		OneMinusDstColor,          // Use one minus the destination color as the factor.

		SrcAlpha,                  // Use the source alpha as the factor.
		OneMinusSrcAlpha,          // Use one minus the source alpha as the factor.

		DstAlpha,                  // Use the destination alpha as the factor.
		OneMinusDstAlpha,          // Use one minus the destination alpha as the factor.

		ConstantColor,             // Use the configured blend constant color as the factor.
		OneMinusConstantColor,     // Use one minus the blend constant color as the factor.

		ConstantAlpha,             // Use the configured blend constant alpha as the factor.
		OneMinusConstantAlpha,     // Use one minus the blend constant alpha as the factor.
	};

	enum class BlendOp : uint8 {
		Add = 0U,           // Add the factored source and destination values.
		Substract,          // Subtract the factored destination from the source.
		ReverseSubstract,   // Subtract the factored source from the destination.
		Min,                // Keep the component-wise minimum of source and destination.
		Max                 // Keep the component-wise maximum of source and destination.
	};

	// Color channels enabled for writes to a color attachment.
	enum class ColorComponentFlag : bitfield {

		None = 1 << 0, // No color channel is writable.
		Red = 1 << 1,  // Red channel is writable.
		Green = 1 << 2,// Green channel is writable.
		Blue = 1 << 3, // Blue channel is writable.
		Alpha = 1 << 4,// Alpha channel is writable.

		RGB = Red | Green | Blue,          // Red, green and blue channels are writable.
		RGBA = Red | Green | Blue | Alpha, // All color channels are writable.

	};
	LUM_ENABLE_ENUM_BITFLAG_OPERATIONS(lum::rhi::ColorComponentFlag);

	using ColorComponentFlags = Flags<ColorComponentFlag>;

	struct ColorBlendAttachment {

		bool m_BlendEnabled = false;
		BlendFactor m_SrcColorBlendFactor{};
		BlendFactor m_DstColorBlendFactor{};
		BlendFactor m_SrcAlphaBlendFactor{};
		BlendFactor m_DstAlphaBlendFactor{};

		BlendOp m_ColorBlendOp{};
		BlendOp m_AlphaBlendOp{};

		ColorComponentFlags m_ColorMask =
			ColorComponentFlag::Red | ColorComponentFlag::Green | ColorComponentFlag::Blue | ColorComponentFlag::Alpha;

	};

	struct ColorBlendPass {

		std::vector<ColorBlendAttachment> m_Attachments{};
		Vector4 m_BlendConstants{};

	};

	struct MultisamplePass {

		SampleCount m_SampleCount = SampleCount::Sample1;

		bool m_AlphaToCoverage = false;
		bool m_AlphaToOne = false;

	};

	struct VertexAttribute {

		uint32 m_Location = 0;
		uint32 m_Binding = 0;
		uint32 m_Offset = 0;

		ImageFormat m_Format = ImageFormat::RGBA8_UNORM;

	};

	struct VertexBinding {

		uint32 m_Binding = 0;
		uint32 m_Stride = 0;
		bool m_Instanced = false;

	};

	struct VertexInputPass {

		std::vector<VertexAttribute> m_Attributes{};
		std::vector<VertexBinding> m_Bindings{};

	};

	enum class CompareOp : uint8 {
		Never = 0U,     // Comparison always fails.
		Less,           // Pass when the incoming value is less than the reference.
		Equal,          // Pass when the incoming value equals the reference.
		LessOrEqual,    // Pass when the incoming value is less than or equal to the reference.
		Greater,        // Pass when the incoming value is greater than the reference.
		NotEqual,       // Pass when the incoming value differs from the reference.
		GreaterOrEqual, // Pass when the incoming value is greater than or equal to the reference.
		Always          // Comparison always passes.
	};

	enum class StencilOp : uint8 {
		Keep = 0U,        // Preserve the current stencil value.
		Zero,             // Replace the stencil value with zero.
		Replace,          // Replace the stencil value with the reference value.
		IncrementAndClamp,// Increment and clamp at the largest representable value.
		DecrementAndClamp,// Decrement and clamp at zero.
		Invert,           // Bitwise invert the stencil value.
		IncrementAndWrap, // Increment and wrap around on overflow.
		DecrementAndWrap  // Decrement and wrap around on underflow.
	};

	struct StencilOpState {

		StencilOp m_FailOp = StencilOp::Keep;
		StencilOp m_PassOp = StencilOp::Keep;
		StencilOp m_DepthFailOp = StencilOp::Keep;

		CompareOp m_CompareOp = CompareOp::Always;

		uint32 m_CompareMask = ~0u;
		uint32 m_WriteMask = ~0u;
		uint32 m_Reference = 0;

	};

	struct DepthStencilPass {

		bool m_DepthTestEnabled = false;
		bool m_DepthWriteEnabled = true;
		CompareOp m_CompareOp = CompareOp::Less;

		bool m_StencilTestEnabled = false;

		StencilOpState m_FrontStencil{};
		StencilOpState m_BackStencil{};

		float32 m_MinDepthBounds = 0.0f;
		float32 m_MaxDepthBounds = 1.0f;

		bool m_DepthBoundsTestEnabled = false;

	};

	struct PushConstantRange {
		ShaderStageFlags m_ShaderStageFlags{};
		usize m_Offset = 0;
		usize m_Size = 0;
	};

	struct PipelineLayout {

		std::vector<ResourceLayoutHandle> m_ResourceLayouts{};
		std::vector<PushConstantRange> m_PushConstantRanges{};

	};

	// Complete fixed-function, shader and attachment configuration for a pipeline.
	struct PipelineCreateInfo {

		std::vector<ShaderInfo> m_ShaderInfos{};
		AssemblyPass		m_AssemblyPass{};
		RasterizationPass	m_RasterizationPass{};
		ColorBlendPass		m_ColorBlendPass{};
		MultisamplePass		m_MultisamplePass{};
		VertexInputPass		m_VertexInputPass{};
		DepthStencilPass	m_DepthStencilPass{};
		PipelineLayout		m_Layout{};
		std::vector<ImageFormat> m_ColorAttachmentFormats{};

	};


} // namespace lum::rhi
