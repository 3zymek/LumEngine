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
#include <queue>
#include <span>
#include <vector>
#include <deque>

#include <vulkan/vulkan_core.h>

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec2.hpp"
#include "Core/Utils/HandlePool.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiBuffer_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiImage_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiPipeline_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiResourceSet_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiSampler_vulkan.hpp"
#include "Rhi/Backends/Vulkan/RhiTypes_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Utils/CommandProcessor.hpp"
#include "Rhi/Backends/Vulkan/Utils/PipelineFactory.hpp"
#include "Rhi/Backends/Vulkan/Utils/VulkanAdapterEvaluator.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/RhiTypes.hpp"
#include "Rhi/Backends/Vulkan/VulkanAdapter.hpp"

namespace lum {

	class IVulkanSurfaceProvider;
	class Path;

} // namespace lum

namespace lum::rhi::vk {

	namespace detail {

		template<typename tType>
		using InFlightArray = std::array<tType, k_MaxFramesInFlight>;

	} // namespace detail

	/* @brief Vulkan implementation of the API-independent render device.
	* Owns the logical device, swapchain, queues and native resource pools, and
	* translates RHI command buffers into Vulkan commands for each frame.
	*/
	class LUM_API VulkanDevice : public IRenderDevice {
	public:

		// Creates the Vulkan instance, selects an adapter and initializes device resources.
		void Initialize( const RenderDeviceCreateInfo& info ) noexcept override;

		// Releases resources owned by the Vulkan render device.
		void Finalize( ) noexcept override;

		// Returns the handle for the swapchain image acquired for the current frame.
		ImageHandle GetCurrentSwapchainImage( ) const noexcept override;

		// Returns the current swapchain dimensions in pixels.
		Extent2D GetSwapchainExtent( ) const noexcept override;

		// Acquires a swapchain image and prepares synchronization for frame recording.
		bool BeginFrame( ) override;
		// Submits pending work and presents the acquired swapchain image.
		void EndFrame( ) override;

		BufferHandle CreateBuffer( const BufferCreateInfo& info ) noexcept override;
		void DestroyBuffer( BufferHandle& handle ) noexcept override;

		PipelineHandle CreatePipeline( const PipelineCreateInfo& info ) noexcept override;
		void DestroyPipeline( PipelineHandle& handle ) noexcept override;

		ImageHandle CreateImage( const ImageCreateInfo& info ) noexcept override;
		void DestroyImage( ImageHandle& handle ) noexcept override;

		SamplerHandle CreateSampler( const SamplerCreateInfo& info ) noexcept override;
		void DestroySampler( SamplerHandle& handle ) noexcept override;

		ResourceLayoutHandle CreateResourceLayout( const ResourceLayoutCreateInfo& info ) noexcept override;
		void DestroyResourceLayout( ResourceLayoutHandle& handle ) noexcept override;

		ResourceSetHandle CreateResourceSet( const ResourceSetCreateInfo& info ) noexcept override;
		void DestroyResourceSet( ResourceSetHandle& handle ) noexcept override;

		void SendCommandBuffer( CommandBuffer& buffer ) noexcept override;

		ImageInfo GetImageRuntimeInfo( const ImageHandle handle ) const noexcept override;
		BufferInfo GetBufferRuntimeInfo( const BufferHandle handle ) const noexcept override;

		virtual bool IsValid( rhi::BufferHandle handle ) const noexcept override;
		virtual bool IsValid( rhi::PipelineHandle handle ) const noexcept override;
		virtual bool IsValid( rhi::ImageHandle handle ) const noexcept override;
		virtual bool IsValid( rhi::SamplerHandle handle ) const noexcept override;
		virtual bool IsValid( rhi::ResourceLayoutHandle handle ) const noexcept override;
		virtual bool IsValid( rhi::ResourceSetHandle handle ) const noexcept override;

	private:

		friend class PipelineFactory;
		friend class ResourceSetFactory;

		static inline constexpr usize s_MaxBuffers = 256;
		static inline constexpr usize s_MaxPipelines = 32;
		static inline constexpr usize s_MaxImages = 128;
		static inline constexpr usize s_MaxSamplers = 32;
		static inline constexpr usize s_MaxResourceSets = 128;

		HandlePool<
			BufferHandle,
			VulkanBuffer,
			BufferID> m_Buffers{ s_MaxBuffers };

		HandlePool<
			PipelineHandle,
			VulkanPipeline,
			PipelineID> m_Pipelines{ s_MaxPipelines };

		HandlePool<
			ImageHandle,
			VulkanImage,
			ImageID> m_Images{ s_MaxImages };

		HandlePool<
			SamplerHandle,
			VulkanSampler,
			SamplerID> m_Samplers{ s_MaxSamplers };

		HandlePool<
			ResourceSetHandle,
			VulkanResourceSet,
			ResourceSetID> m_ResourceSets{ s_MaxResourceSets };

		HandlePool<
			ResourceLayoutHandle,
			VulkanResourceLayout,
			ResourceLayoutID> m_ResourceLayouts{ s_MaxResourceSets };


		// Decodes RHI commands and queues command buffers until they can be submitted.
		VulkanCommandProcessor m_CommandProcessor{};
		std::deque<CommandBuffer> m_CommandBuffersToFlush{};

		// Cached window size and adapter/swapchain state used by frame management.
		Vector2u m_WindowSize{};

		VulkanAdapterEvaluator m_AdapterEvaluator{};
		VulkanAdapter m_Adapter{};

		VkExtent2D m_SwapchainExtent{};
		SafePtr<IVulkanSurfaceProvider> m_SurfaceProvider = nullptr;

		uint32 m_CurrentFrameIndex = 0;

		bool m_IsInitialized = false;
		bool m_RecreateSwapchain = false;
		bool m_BeginRenderingFailed = false;

		PipelineFactory m_PipelineFactory{};


		// ===========================================================
		// Native Vulkan instance, logical device, surface and presentation chain.
		// ===========================================================

		VkInstance m_Instance = VK_NULL_HANDLE;
		VkDevice m_LogicalDevice = VK_NULL_HANDLE;
		VkSurfaceKHR m_MainSurface = VK_NULL_HANDLE;
		VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;

		uint32 m_CurrentSwapchainImageIndex = 0;
		// RHI handles wrapping swapchain color images and owned depth targets.
		std::vector<ImageHandle> m_SwapchainImageHandles{};
		std::vector<ImageHandle> m_DepthImages{};

		// Command pool and per-frame command buffers used to record GPU work.
		VkCommandPool m_CmdPool = VK_NULL_HANDLE;
		detail::InFlightArray<VkCommandBuffer> m_CmdBuffers{};

		// Queues selected for rendering, compute dispatch and image presentation.
		VkQueue m_GraphicsQueue = VK_NULL_HANDLE;
		VkQueue m_ComputeQueue = VK_NULL_HANDLE;
		VkQueue m_PresentQueue = VK_NULL_HANDLE;

		// Semaphores and fences coordinate image acquisition, submission and frame reuse.
		std::vector<VkSemaphore> m_ImageAvailableSemaphores{};
		std::vector<VkSemaphore> m_RenderFinishedSemaphores{};

		detail::InFlightArray<VkFence> m_InFlightFences{};
		
		// Per-frame upload buffers and deferred temporary staging-buffer releases.

		class StagingBuffer {
		public:

			void ClearOffset( ) noexcept { m_CurrentOffset = 0; }

			VulkanBuffer m_Buffer{};
			usize m_CurrentOffset = 0;

		};

		detail::InFlightArray<StagingBuffer> m_StagingBuffers{};
		detail::InFlightArray<std::queue<BufferHandle>> m_TemporaryStagingBuffers{};

		// Pipeline layout tracked to apply compatible push constant updates.
		VkPipelineLayout m_BoundPipelineLayout = VK_NULL_HANDLE;

		bool m_RenderingActive = false;


		// ===========================================================
		// INITIALIZATION HELPERS
		// ===========================================================

		void create_vk_instance( const RenderDeviceCreateInfo& info ) noexcept;
		void choose_adapter( ) noexcept;
		void create_logical_device( ) noexcept;
		void acquire_queues( ) noexcept;
		void create_main_surface( ) noexcept;
		void recreate_swapchain( ) noexcept;
		void recreate_swapchain_primitives( ) noexcept;
		void create_command_pool( ) noexcept;
		void allocate_command_buffers( ) noexcept;
		void create_sync_primitives( ) noexcept;
		void handle_resize( ) noexcept;
		void bind_commands_implementations( ) noexcept;
		void create_staging_buffers( ) noexcept;


		// ===========================================================
		// RUNTIME HELPERS
		// ===========================================================

		void assert_device( ) const;
		void decode_command_buffer( std::span<uint8> rawBuffer, VkCommandBuffer& vkBuffer ) noexcept;

		void process_commands( VkCommandBuffer vkCmdBuffer ) noexcept;
		void transition_image_layout( const detail::TransitionImageInfo& info ) noexcept;


	};

} // namespace lum::rhi::vk
