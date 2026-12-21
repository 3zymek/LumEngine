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

#include "Rhi/Backends/Vulkan/VulkanPch.hpp"

// Header impl file
#include "Rhi/Backends/Vulkan/Core/RhiDevice_vulkan.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Assert.hpp"
#include "Core/Utils/LogMacros.hpp"
#include "Event/EventBus.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Platform/FileSystem/FileSystem.hpp"
#include "Platform/FileSystem/Path.hpp"
#include "Platform/VulkanSurfaceProvider.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiImage_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Core/RhiSampler_vulkan.hpp"
#include "Rhi/Backends/Vulkan/RhiEnumCast_vulkan.hpp"
#include "Rhi/Backends/Vulkan/RhiTypes_vulkan.hpp"
#include "Rhi/Backends/Vulkan/Utils/PipelineFactory.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiPipeline.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"
#include "Rhi/Interfaces/RhiAdapter.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum::rhi::vk {

	// ===========================================================
	// PUBLIC
	// ===========================================================

	void VulkanDevice::Initialize( const RenderDeviceCreateInfo& info ) noexcept {

		if (volkInitialize( ) != VK_SUCCESS) {
			LUM_LOG_FATAL( "Failed to initialize volk (Vulkan loader)" );
			return;
		}

		m_SurfaceProvider = static_cast<IVulkanSurfaceProvider*>(&info.m_SurfaceProvider( ));

		m_IsInitialized = true;

		bind_commands_implementations( );

		create_vk_instance( info );
		if (m_Instance == VK_NULL_HANDLE) {
			LUM_LOG_ERROR("Vulkan initialization stopped: instance creation failed");
			m_IsInitialized = false;
			return;
		}
		volkLoadInstance( m_Instance );
		create_main_surface( );
		if (m_MainSurface == VK_NULL_HANDLE) {
			LUM_LOG_ERROR("Vulkan initialization stopped: surface creation failed");
			m_IsInitialized = false;
			return;
		}
		choose_adapter( );
		if (m_Adapter.m_Device == VK_NULL_HANDLE) {
			LUM_LOG_ERROR("Vulkan initialization stopped: no compatible physical device");
			m_IsInitialized = false;
			return;
		}
		create_logical_device( );
		if (m_LogicalDevice == VK_NULL_HANDLE) {
			LUM_LOG_ERROR("Vulkan initialization stopped: logical device creation failed");
			m_IsInitialized = false;
			return;
		}
		acquire_queues( );
		recreate_swapchain( );
		if (m_Swapchain == VK_NULL_HANDLE) {
			LUM_LOG_ERROR("Vulkan initialization stopped: swapchain creation failed");
			m_IsInitialized = false;
			return;
		}
		recreate_swapchain_primitives( );
		create_command_pool( );
		allocate_command_buffers( );
		create_sync_primitives( );
		create_staging_buffers( );

		info.m_EventBus( ).SubscribePermanently<EWindowResized>(
			[ & ]( const EWindowResized& e ) {
				m_WindowSize = { e.m_Width, e.m_Height };
			}
		);

		m_PipelineFactory.Initialize( *this );

	}

	void VulkanDevice::Finalize( ) noexcept {

		assert_device( );

		if (m_LogicalDevice != VK_NULL_HANDLE && m_IsInitialized) {

			vkDeviceWaitIdle( m_LogicalDevice );

			for (auto img : m_SwapchainImageHandles) {
				vkDestroyImageView( m_LogicalDevice, m_Images[ img ].m_VkView, nullptr );
			}

			for (auto&& [handle, buffer] : m_Buffers.Iterate( )) {
				DestroyBuffer( handle );
			}
			for (auto&& [handle, value] : m_Pipelines.Iterate( )) {
				DestroyPipeline( handle );
			}
			for (auto&& [handle, value] : m_Images.Iterate( )) {
				DestroyImage( handle );
			}
			for (auto&& [handle, value] : m_Samplers.Iterate( )) {
				DestroySampler( handle );
			}
			for (auto&& [handle, value] : m_ResourceSets.Iterate( )) {
				DestroyResourceSet( handle );
			}
			for (auto&& [handle, value] : m_ResourceLayouts.Iterate( )) {
				DestroyResourceLayout( handle );
			}
			for (auto& fence : m_InFlightFences) {
				vkDestroyFence( m_LogicalDevice, fence, nullptr );
			}

			for (auto& semaphore : m_ImageAvailableSemaphores) {
				vkDestroySemaphore( m_LogicalDevice, semaphore, nullptr );
			}
			for (auto& semaphore : m_RenderFinishedSemaphores) {
				vkDestroySemaphore( m_LogicalDevice, semaphore, nullptr );
			}

			vkDestroyCommandPool( m_LogicalDevice, m_CmdPool, nullptr );

			vkDestroySwapchainKHR( m_LogicalDevice, m_Swapchain, nullptr );

			vkDestroySurfaceKHR( m_Instance, m_MainSurface, nullptr );
			vkDestroyDevice( m_LogicalDevice, nullptr );
			vkDestroyInstance( m_Instance, nullptr );

		}

	}

	ImageHandle VulkanDevice::GetCurrentSwapchainImage( ) const noexcept {
		return m_SwapchainImageHandles[ m_CurrentSwapchainImageIndex ];
	}

	Extent2D VulkanDevice::GetSwapchainExtent( ) const noexcept {
		return { m_SwapchainExtent.width, m_SwapchainExtent.height };
	}

	bool VulkanDevice::BeginFrame( ) {

		assert_device( );

		auto waitResult = LUM_VK_RESULT_CHECK(
			vkWaitForFences( m_LogicalDevice, 1, &m_InFlightFences[ m_CurrentFrameIndex ], VK_TRUE, UINT64_MAX )
		);

		if (!waitResult) {
			m_BeginRenderingFailed = true;
			return false;
		}

		uint32 imageIndex{};

		if (m_RecreateSwapchain) {
			handle_resize( );
			m_RecreateSwapchain = false;
			return false;
		}

		VkResult result = vkAcquireNextImageKHR(
			m_LogicalDevice,
			m_Swapchain,
			16'000'000, // 16 ms
			m_ImageAvailableSemaphores[ m_CurrentFrameIndex ],
			VK_NULL_HANDLE,
			&imageIndex
		);

		if (result == VK_ERROR_OUT_OF_DATE_KHR) {
			m_RecreateSwapchain = true;
			return false;
		}
		else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
			return false;

		m_CurrentSwapchainImageIndex = imageIndex;

		auto resetFenceResult = LUM_VK_RESULT_CHECK( vkResetFences(
			m_LogicalDevice, 1,
			&m_InFlightFences[ m_CurrentFrameIndex ]
		) );

		if (!resetFenceResult) {
			return false;
		}

		m_BeginRenderingFailed = false;

		return true;

	}
	void VulkanDevice::EndFrame( ) {

		if (m_BeginRenderingFailed) {
			return;
		}

		// Begin recording
		VkCommandBuffer& commandBuffer = m_CmdBuffers[ m_CurrentFrameIndex ];
		if (!LUM_VK_RESULT_CHECK( vkResetCommandBuffer( commandBuffer, 0 ))) {
			return;
		}

		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		if (!LUM_VK_RESULT_CHECK( vkBeginCommandBuffer( commandBuffer, &beginInfo ) )) {
			return;
		}

		process_commands( commandBuffer );


		detail::TransitionImageInfo swapchainImageBarrier{};
		swapchainImageBarrier.m_Image = m_Images[ m_SwapchainImageHandles[ m_CurrentSwapchainImageIndex ] ];
		swapchainImageBarrier.m_NewLayout = ImageLayout::Present;
		swapchainImageBarrier.m_NewAccess = VK_ACCESS_2_NONE;
		swapchainImageBarrier.m_NewStage = VK_PIPELINE_STAGE_2_NONE;
		swapchainImageBarrier.m_VkCommandBuffer = commandBuffer;
		transition_image_layout( swapchainImageBarrier );



		VkSemaphore& imageAvailableSemaphore = m_ImageAvailableSemaphores[ m_CurrentFrameIndex ];

		// Send commands to GPU
		VkSemaphoreSubmitInfo waitSemaphoreInfo{};
		waitSemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
		waitSemaphoreInfo.semaphore = imageAvailableSemaphore;
		waitSemaphoreInfo.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;

		VkSemaphoreSubmitInfo signalSemaphoreInfo{};
		signalSemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
		signalSemaphoreInfo.semaphore = m_RenderFinishedSemaphores[ m_CurrentSwapchainImageIndex ];
		signalSemaphoreInfo.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;

		VkCommandBufferSubmitInfo cmdBufferInfo{};
		cmdBufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
		cmdBufferInfo.commandBuffer = commandBuffer;

		VkSubmitInfo2 submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
		submitInfo.waitSemaphoreInfoCount = 1;
		submitInfo.pWaitSemaphoreInfos = &waitSemaphoreInfo;
		submitInfo.signalSemaphoreInfoCount = 1;
		submitInfo.pSignalSemaphoreInfos = &signalSemaphoreInfo;
		submitInfo.commandBufferInfoCount = 1;
		submitInfo.pCommandBufferInfos = &cmdBufferInfo;

		if (!LUM_VK_RESULT_CHECK( vkEndCommandBuffer( commandBuffer ) )) {
			return;
		}

		if (!LUM_VK_RESULT_CHECK( vkQueueSubmit2( m_GraphicsQueue, 1, &submitInfo, m_InFlightFences[ m_CurrentFrameIndex ] ) )) {
			LUM_ASSERT( false, "" );
			return;
		}
		m_CommandBuffersToFlush.clear( );

		// Calculate Frame
		m_CurrentFrameIndex = (m_CurrentFrameIndex + 1) % k_MaxFramesInFlight;

		// Present
		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = &m_RenderFinishedSemaphores[ m_CurrentSwapchainImageIndex ];
		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = &m_Swapchain;
		presentInfo.pImageIndices = &m_CurrentSwapchainImageIndex;

		auto presentResult = vkQueuePresentKHR( m_PresentQueue, &presentInfo );
		
		if (presentResult == VK_SUBOPTIMAL_KHR || presentResult == VK_ERROR_OUT_OF_DATE_KHR) {
			m_RecreateSwapchain = true;
		}
		else if (presentResult != VK_SUCCESS) {
			LUM_LOG_DEBUG( "Failed to present frame wiht VkResult: '{}'", static_cast<int32>(presentResult) );
			return;
		}

	}

	void VulkanDevice::SendCommandBuffer( CommandBuffer& buffer ) noexcept {

		assert_device( );
		m_CommandBuffersToFlush.push_back( buffer );

	}

	ImageInfo VulkanDevice::GetImageRuntimeInfo( const ImageHandle handle ) const noexcept {
		LUM_ASSERT( m_Images.Contains( handle ), "GetImageRuntimeInfo: Invalid image handle" );
		return m_Images[ handle ].m_RuntimeInfo;
	}
	BufferInfo VulkanDevice::GetBufferRuntimeInfo( const BufferHandle handle ) const noexcept {
		LUM_ASSERT( m_Buffers.Contains( handle ), "GetBufferRuntimeInfo: Invalid buffer handle" );
		return m_Buffers[ handle ].m_RuntimeInfo;
	}


	bool VulkanDevice::IsValid( rhi::BufferHandle handle ) const noexcept {
		return m_Buffers.Contains( handle );
	}
	bool VulkanDevice::IsValid( rhi::PipelineHandle handle ) const noexcept {
		return m_Pipelines.Contains( handle );
	}
	bool VulkanDevice::IsValid( rhi::ImageHandle handle ) const noexcept {
		return m_Images.Contains( handle );
	}
	bool VulkanDevice::IsValid( rhi::SamplerHandle handle ) const noexcept {
		return m_Samplers.Contains( handle );
	}
	bool VulkanDevice::IsValid( rhi::ResourceLayoutHandle handle ) const noexcept {
		return m_ResourceLayouts.Contains( handle );
	}
	bool VulkanDevice::IsValid( rhi::ResourceSetHandle handle ) const noexcept {
		return m_ResourceSets.Contains( handle );
	}






	// ===========================================================
	// RUNTIME HELPERS (PRIVATE)
	// ===========================================================

	void VulkanDevice::assert_device( ) const {
		LUM_ASSERT( m_IsInitialized, "RHI Device is not initialized!" );
	}

	void VulkanDevice::decode_command_buffer( std::span<uint8> rawBuffer, VkCommandBuffer& vkBuffer ) noexcept {

		uint8* current = rawBuffer.data( );
		const uint8* end = current + rawBuffer.size( );

		while (current < end) {

			CommandType type = *reinterpret_cast<CommandType*>( current );
			current += sizeof( CommandType );
			m_CommandProcessor.ExecuteCall( type, vkBuffer, current );

		}

	}

	void VulkanDevice::process_commands( VkCommandBuffer vkCmdBuffer ) noexcept {

		if (m_CommandBuffersToFlush.size( ) == 1) {
			decode_command_buffer( m_CommandBuffersToFlush.front( ).GetByteStream( ), vkCmdBuffer );
			return;
		}

		usize totalSize = 0;
		for (auto& buffer : m_CommandBuffersToFlush) {
			totalSize += buffer.GetByteStream( ).size( );
		}

		static std::vector<uint8> combinedBuffer{};
		combinedBuffer.clear( );
		combinedBuffer.reserve( totalSize );

		for (auto& commandBuffer : m_CommandBuffersToFlush) {

			auto buffer = commandBuffer.GetByteStream( );

			usize end = combinedBuffer.size( );
			combinedBuffer.resize( end + buffer.size( ) );

			std::memcpy( combinedBuffer.data( ) + end, buffer.data( ), buffer.size_bytes( ) );

		}

		decode_command_buffer( combinedBuffer, vkCmdBuffer );

	}

	void VulkanDevice::transition_image_layout( const detail::TransitionImageInfo& info ) noexcept {

		LUM_ASSERT( info.m_Image, "Image cannot be null, fix your code." );
		LUM_ASSERT( info.m_VkCommandBuffer != VK_NULL_HANDLE, "VkCommandBuffer is null." );

		auto& imageInfo = info.m_Image( ).m_RuntimeInfo;

		bool sameLayout = imageInfo.m_CurrentLayout == info.m_NewLayout;
		bool sameStage = info.m_Image( ).m_VkStageMask == info.m_NewStage;
		bool sameAccess = info.m_Image( ).m_VkAccessMask == info.m_NewAccess;

		const VkAccessFlags2 writeAccessMask =
			VK_ACCESS_2_SHADER_WRITE_BIT |
			VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT |
			VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT |
			VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
			VK_ACCESS_2_TRANSFER_WRITE_BIT |
			VK_ACCESS_2_HOST_WRITE_BIT |
			VK_ACCESS_2_MEMORY_WRITE_BIT;
		const bool hasWriteAccess = (info.m_NewAccess & writeAccessMask) != 0;

		// Repeated read-only use needs no dependency. Keep barriers between
		// identical write usages too, since they still need write-after-write ordering.
		if (sameLayout && sameAccess && sameStage && !hasWriteAccess) {
			return;
		}

		VkImageMemoryBarrier2 barrier{};
		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;

		barrier.srcStageMask = (info.m_Image( ).m_VkStageMask == 0 && imageInfo.m_CurrentLayout == ImageLayout::Undefined)
			? VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT
			: info.m_Image( ).m_VkStageMask;
		barrier.srcAccessMask = info.m_Image( ).m_VkAccessMask;
		barrier.oldLayout = ToVk( imageInfo.m_CurrentLayout );

		barrier.dstStageMask = info.m_NewStage;
		barrier.dstAccessMask = info.m_NewAccess;
		barrier.newLayout = ToVk( info.m_NewLayout );

		barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.image = info.m_Image( ).m_VkImage;
		barrier.subresourceRange.aspectMask = GetAspectMask( imageInfo.m_Format );
		barrier.subresourceRange.baseMipLevel = 0;
		barrier.subresourceRange.levelCount = imageInfo.m_MipmapLevels;
		barrier.subresourceRange.baseArrayLayer = 0;
		barrier.subresourceRange.layerCount = imageInfo.m_ArrayLayers;

		VkDependencyInfo dependency{};
		dependency.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependency.imageMemoryBarrierCount = 1;
		dependency.pImageMemoryBarriers = &barrier;

		vkCmdPipelineBarrier2( info.m_VkCommandBuffer, &dependency );

		imageInfo.m_CurrentLayout = info.m_NewLayout;
		info.m_Image( ).m_VkStageMask = info.m_NewStage;
		info.m_Image( ).m_VkAccessMask = info.m_NewAccess;

	}


} // namespace lum::rhi::vk
