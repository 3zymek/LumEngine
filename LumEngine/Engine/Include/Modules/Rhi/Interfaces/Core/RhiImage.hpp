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
#include "Core/Utils/Flags.hpp"
#include "Core/Utils/HandlePool.hpp"
#include "Core/Utils/Optional.hpp"

namespace lum::rhi {

	using ImageID = uint32;
	namespace detail {
		struct ImageTag {};
	} // namespace detail

	using ImageHandle = BaseHandle<detail::ImageTag, ImageID>;

	// GPU operations supported by an image allocation. Combine flags for images used in multiple roles.
	enum class ImageUsageFlag : bitfield {

		None = 0,                 // No image usage has been declared.

		TransferSource = 1 << 0,      // Image may provide data to a transfer operation.
		TransferDestination = 1 << 1, // Image may receive data from a transfer operation.

		ShaderSampled = 1 << 2,  // Image may be sampled by shaders.
		ShaderStorage = 1 << 3,  // Image may be accessed as shader storage.

		ColorAttachment = 1 << 4,       // Image may be used as a color render target.
		DepthStencilAttachment = 1 << 5, // Image may be used as a depth or stencil target.

		InputAttachment = 1 << 6, // Image may be read as an input attachment during rendering.

		TransientAttachment = 1 << 7 // Attachment contents need not persist beyond the rendering operation.

	};
	LUM_ENABLE_ENUM_BITFLAG_OPERATIONS( lum::rhi::ImageUsageFlag );

	using ImageUsageFlags = Flags<ImageUsageFlag>;

	// Intended access to an image. The backend translates each use into native state and synchronization.
	enum class ImageUse : uint8 {
		ColorAttachment,      // Read or write the image as a color render target.
		DepthStencilAttachment,// Read or write depth/stencil attachment data.
		Sampled,              // Read the image through a sampled-image shader binding.
		StorageRead,          // Read the image through a storage-image binding.
		StorageWrite,         // Write the image through a storage-image binding.
		StorageReadWrite,     // Read and write the image through a storage-image binding.
		TransferSource,       // Read the image as the source of a copy or transfer.
		TransferDestination,  // Write the image as the destination of a copy or transfer.
		Present               // Make the image available for presentation.
	};

	// Spatial dimensionality of an image resource.
	enum class ImageDimension : uint8 {
		Image1D = 0U, // One-dimensional image indexed by a single coordinate.
		Image2D,      // Two-dimensional image, commonly used for textures and render targets.
		Image3D,      // Three-dimensional image with depth slices.
	};

	// Shape of the image view created for resource access.
	enum class ImageViewType : uint8 {
		Default = 0U, // View follows the image dimension and layer configuration.
		ImageCube,    // View exposes six compatible 2D layers as a cube texture.
		ImageArray    // View exposes multiple layers through an array texture.
	};

	// Pixel formats supported by the RHI, named by channel count, component width and numeric encoding.
	enum class ImageFormat : uint8 {

		R8_UNORM = 0U, // One 8-bit unsigned normalized color channel.
		R8_SNORM,      // One 8-bit signed normalized color channel.
		R8_UINT,       // One 8-bit unsigned integer color channel.
		R8_SINT,       // One 8-bit signed integer color channel.
		R8_SRGB,       // One 8-bit sRGB-encoded color channel.

		RG8_UNORM, // Two 8-bit unsigned normalized color channels.
		RG8_SNORM, // Two 8-bit signed normalized color channels.
		RG8_UINT,  // Two 8-bit unsigned integer color channels.
		RG8_SINT,  // Two 8-bit signed integer color channels.
		RG8_SRGB,  // Two 8-bit sRGB-encoded color channels.

		RGB8_UNORM, // Three 8-bit unsigned normalized color channels.
		RGB8_SNORM, // Three 8-bit signed normalized color channels.
		RGB8_UINT,  // Three 8-bit unsigned integer color channels.
		RGB8_SINT,  // Three 8-bit signed integer color channels.
		RGB8_SRGB,  // Three 8-bit sRGB-encoded color channels.

		RGBA8_UNORM, // Four 8-bit unsigned normalized color channels.
		RGBA8_SNORM, // Four 8-bit signed normalized color channels.
		RGBA8_UINT,  // Four 8-bit unsigned integer color channels.
		RGBA8_SINT,  // Four 8-bit signed integer color channels.
		RGBA8_SRGB,  // Four 8-bit sRGB-encoded color channels.


		R16_UNORM, // One 16-bit unsigned normalized color channel.
		R16_SNORM, // One 16-bit signed normalized color channel.
		R16_UINT,  // One 16-bit unsigned integer color channel.
		R16_SINT,  // One 16-bit signed integer color channel.
		R16_FLOAT, // One 16-bit floating-point color channel.

		RG16_UNORM, // Two 16-bit unsigned normalized color channels.
		RG16_SNORM, // Two 16-bit signed normalized color channels.
		RG16_UINT,  // Two 16-bit unsigned integer color channels.
		RG16_SINT,  // Two 16-bit signed integer color channels.
		RG16_FLOAT, // Two 16-bit floating-point color channels.

		RGB16_UNORM, // Three 16-bit unsigned normalized color channels.
		RGB16_SNORM, // Three 16-bit signed normalized color channels.
		RGB16_UINT,  // Three 16-bit unsigned integer color channels.
		RGB16_SINT,  // Three 16-bit signed integer color channels.
		RGB16_FLOAT, // Three 16-bit floating-point color channels.

		RGBA16_UNORM, // Four 16-bit unsigned normalized color channels.
		RGBA16_SNORM, // Four 16-bit signed normalized color channels.
		RGBA16_UINT,  // Four 16-bit unsigned integer color channels.
		RGBA16_SINT,  // Four 16-bit signed integer color channels.
		RGBA16_FLOAT, // Four 16-bit floating-point color channels.


		R32_UINT,  // One 32-bit unsigned integer color channel.
		R32_SINT,  // One 32-bit signed integer color channel.
		R32_FLOAT, // One 32-bit floating-point color channel.

		RG32_UINT,  // Two 32-bit unsigned integer color channels.
		RG32_SINT,  // Two 32-bit signed integer color channels.
		RG32_FLOAT, // Two 32-bit floating-point color channels.

		RGB32_UINT,  // Three 32-bit unsigned integer color channels.
		RGB32_SINT,  // Three 32-bit signed integer color channels.
		RGB32_FLOAT, // Three 32-bit floating-point color channels.

		RGBA32_UINT,  // Four 32-bit unsigned integer color channels.
		RGBA32_SINT,  // Four 32-bit signed integer color channels.
		RGBA32_FLOAT, // Four 32-bit floating-point color channels.

		D16_UNORM, // 16-bit unsigned normalized depth component.
		D32_FLOAT, // 32-bit floating-point depth component.

		D24_UNORM_S8_UINT, // 24-bit normalized depth and 8-bit unsigned stencil components.
		D32_FLOAT_S8_UINT, // 32-bit floating-point depth and 8-bit unsigned stencil components.

	};
	
	enum class ImageLayout : uint8 {
		Undefined = 0U,        // No defined layout or prior contents are assumed.
		General,               // General-purpose layout for shader reads and writes.
		ColorAttachment,       // Layout for color attachment access.
		DepthStencilAttachment,// Layout for depth/stencil attachment access.
		DepthStencilReadOnly,  // Read-only layout for depth/stencil data.
		ShaderReadOnly,        // Read-only layout for shader sampling.
		TransferSource,        // Layout while the image is read by a transfer.
		TransferDestination,   // Layout while the image is written by a transfer.
		Present                // Layout required before presenting the image.
	};

	struct Extent3D {

		uint32 m_Width = 0;
		uint32 m_Height = 0;
		uint32 m_Depth = 1;

	};

	struct Extent2D {

		uint32 m_Width = 0;
		uint32 m_Height = 0;

	};

	// Number of samples stored for each image pixel in a multisampled image.
	enum class SampleCount : uint8 {
		Sample1 = 0U, // One sample per pixel; multisampling is disabled.
		Sample2,      // Two samples per pixel.
		Sample4,      // Four samples per pixel.
		Sample8,      // Eight samples per pixel.
		Sample16,     // Sixteen samples per pixel.
		Sample32,     // Thirty-two samples per pixel.
		Sample64      // Sixty-four samples per pixel.
	};

	// Parameters used to allocate an image and its views.
	struct ImageCreateInfo {

		ImageUsageFlags m_UsageFlags = ImageUsageFlag::None;
		ImageDimension m_Dimension = ImageDimension::Image2D;
		ImageFormat m_Format = ImageFormat::RGBA32_FLOAT;
		Extent3D m_Extent{};
		ImageViewType m_ViewType = ImageViewType::Default;
		SampleCount m_SampleCount = SampleCount::Sample1;

		uint32 m_MipmapLevels = 1;
		uint32 m_ArrayLayers = 1;

	};

	// Properties and tracked layout of a created image.
	struct ImageInfo {

		ImageUsageFlags m_UsageFlags = ImageUsageFlag::None;
		ImageLayout m_CurrentLayout = ImageLayout::Undefined;
		ImageFormat m_Format = ImageFormat::RGBA32_FLOAT;
		Extent3D m_Extent{};
		ImageViewType m_ViewType = ImageViewType::Default;
		SampleCount m_SampleCount = SampleCount::Sample1;
		uint32 m_MipmapLevels = 1;
		uint32 m_ArrayLayers = 1;

	};

} // namespace lum::rhi
