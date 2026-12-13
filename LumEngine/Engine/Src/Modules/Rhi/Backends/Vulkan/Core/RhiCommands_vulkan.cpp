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
#include "Core/CorePch.hpp"
#include "Rhi/Backends/Vulkan/VulkanPch.hpp"

#include "Rhi/Backends/Vulkan/Core/RhiDevice_vulkan.hpp"

#include "Core/Utils/Assert.hpp"
#include "Rhi/Backends/Vulkan/RhiEnumCast_vulkan.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"
#include <Core/Utils/ResourceRegistry.hpp>
#include <Rhi/Backends/Vulkan/Core/RhiBuffer_vulkan.hpp>
#include <Rhi/Backends/Vulkan/RhiTypes_vulkan.hpp>
#include <Rhi/Interfaces/Core/RhiBuffer.hpp>
#include <Rhi/Interfaces/Core/RhiImage.hpp>
#include <Rhi/Interfaces/Core/RhiResourceSet.hpp>
#include <Rhi/RhiTypes.hpp>

namespace lum::rhi::vk {

	void VulkanDevice::bind_commands_implementations( ) noexcept {

		m_CommandProcessor.RegisterCommandCall<cmd::Draw>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::Draw& cmd ) {

				LUM_ASSERT( m_RenderingActive, "Draw: Rendering must be active before issuing a draw (commandBufferNull={}).", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE) );

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					cmd.m_VertexCount == 0 ||
					cmd.m_InstanceCount == 0) {
					LUM_LOG_WARN( "Draw: Skipping draw; commandBufferNull={}, vertexCount={}, instanceCount={}, firstVertex={}, firstInstance={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), cmd.m_VertexCount, cmd.m_InstanceCount, cmd.m_FirstVertex, cmd.m_FirstInstance );
					return;
				}

				vkCmdDraw(
					vkCmdBuffer,
					cmd.m_VertexCount,
					cmd.m_InstanceCount,
					cmd.m_FirstVertex,
					cmd.m_FirstInstance
				);

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::DrawIndexed>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::DrawIndexed& cmd ) {

				LUM_ASSERT( m_RenderingActive, "DrawIndexed: Rendering must be active before issuing an indexed draw (commandBufferNull={}).", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE) );

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					cmd.m_IndexCount == 0 ||
					cmd.m_InstanceCount == 0) {
					LUM_LOG_WARN( "DrawIndexed: Skipping draw; commandBufferNull={}, indexCount={}, instanceCount={}, firstIndex={}, vertexOffset={}, firstInstance={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), cmd.m_IndexCount, cmd.m_InstanceCount, cmd.m_FirstIndex, cmd.m_VertexOffset, cmd.m_FirstInstance );
					return;
				}

				vkCmdDrawIndexed(
					vkCmdBuffer,
					cmd.m_IndexCount,
					cmd.m_InstanceCount,
					cmd.m_FirstIndex,
					cmd.m_VertexOffset,
					cmd.m_FirstInstance
				);

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::BindGraphicsPipeline>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::BindGraphicsPipeline& cmd ) {

				LUM_ASSERT( m_RenderingActive, "BindGraphicsPipeline: Rendering is inactive" );

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					!m_Pipelines.Contains( cmd.m_Handle )) {
					LUM_LOG_WARN( "BindGraphicsPipeline: Skipping bind; commandBufferNull={}, pipelineId={}, pipelineGeneration={}, handleExists={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), cmd.m_Handle.m_Id, cmd.m_Handle.m_Generation, static_cast<uint32>(m_Pipelines.Contains( cmd.m_Handle )) );
					return;
				}

				auto& pip = m_Pipelines[ cmd.m_Handle ];

				if (pip.m_VkPipeline == VK_NULL_HANDLE ||
					pip.m_VkLayout == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "BindGraphicsPipeline: Pipeline id {} has invalid Vulkan objects (VkPipelineNull={}, VkPipelineLayoutNull={}).", cmd.m_Handle.m_Id, static_cast<uint32>(pip.m_VkPipeline == VK_NULL_HANDLE), static_cast<uint32>(pip.m_VkLayout == VK_NULL_HANDLE) );
					return;
				}

				vkCmdBindPipeline(
					vkCmdBuffer,
					VK_PIPELINE_BIND_POINT_GRAPHICS,
					pip.m_VkPipeline
				);

				m_BoundPipelineLayout = pip.m_VkLayout;

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::BindElementBuffer>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::BindElementBuffer& cmd ) {

				LUM_ASSERT( m_RenderingActive, "BindElementBuffer: Rendering is inactive" );

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					!m_Buffers.Contains( cmd.m_BufferHandle )) {
					LUM_LOG_WARN( "BindElementBuffer: Skipping index-buffer bind; commandBufferNull={}, bufferId={}, bufferGeneration={}, handleExists={}, offset={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), cmd.m_BufferHandle.m_Id, cmd.m_BufferHandle.m_Generation, static_cast<uint32>(m_Buffers.Contains( cmd.m_BufferHandle )), cmd.m_StartingOffset );
					return;
				}

				auto& buffer = m_Buffers[ cmd.m_BufferHandle ];

				if (buffer.m_VkBuffer == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "BindElementBuffer: Buffer id {} has a null VkBuffer.", cmd.m_BufferHandle.m_Id );
					return;
				}

				vkCmdBindIndexBuffer(
					vkCmdBuffer,
					buffer.m_VkBuffer,
					cmd.m_StartingOffset,
					VK_INDEX_TYPE_UINT32
				);

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::BindVertexBuffers>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::BindVertexBuffers& cmd ) {

				LUM_ASSERT( m_RenderingActive, "BindVertexBuffer: Rendering is inactive" );

				const usize count = cmd.m_BufferHandles.Size( );

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					count == 0 ||
					count > k_MaxVertexBufferBindCount ||
					cmd.m_FirstBinding > std::numeric_limits<uint32>::max( ) - count) {
					LUM_LOG_WARN( "BindVertexBuffers: Skipping bind; commandBufferNull={}, bufferCount={}, maxCount={}, firstBinding={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), count, k_MaxVertexBufferBindCount, cmd.m_FirstBinding );
					return;
				}

				VkBuffer buffers[ k_MaxVertexBufferBindCount ]{};

				for (usize i = 0; i < count; ++i) {

					const auto& handle = cmd.m_BufferHandles[ i ];

					if (!m_Buffers.Contains( handle )) {
						LUM_LOG_WARN( "BindVertexBuffers: Buffer id {} generation {} at command index {} does not exist.", handle.m_Id, handle.m_Generation, i );
						return;
					}

					const auto& buffer = m_Buffers[ handle ];

					if (buffer.m_VkBuffer == VK_NULL_HANDLE) {
						LUM_LOG_WARN( "BindVertexBuffers: Buffer id {} at command index {} contains a null VkBuffer.", handle.m_Id, i );
						return;
					}

					buffers[ i ] = buffer.m_VkBuffer;

				}

				const VkDeviceSize offset = 0;

				vkCmdBindVertexBuffers(
					vkCmdBuffer,
					cmd.m_FirstBinding,
					static_cast<uint32>(count),
					buffers,
					&offset
				);

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::SetViewport>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::SetViewport& cmd ) {

				LUM_ASSERT( m_RenderingActive, "SetViewport: Rendering is inactive" );

				if (vkCmdBuffer == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "SetViewport: Invalid command buffer." );
					return;
				}

				auto size = cmd.m_Size;

				if (size.m_X == 0 && size.m_Y == 0) {
					size = {
						m_SwapchainExtent.width,
						m_SwapchainExtent.height
					};
				}

				if (size.m_X == 0 ||
					size.m_Y == 0 ||
					cmd.m_MinDepth < 0.0f ||
					cmd.m_MaxDepth > 1.0f ||
					cmd.m_MinDepth > cmd.m_MaxDepth) {

					LUM_LOG_WARN( "SetViewport: Invalid viewport; position=({}, {}), size=({}, {}), depth=[{}, {}], swapchainExtent=({}, {}).", cmd.m_Position.m_X, cmd.m_Position.m_Y, size.m_X, size.m_Y, cmd.m_MinDepth, cmd.m_MaxDepth, m_SwapchainExtent.width, m_SwapchainExtent.height );
					return;

				}

				VkViewport viewport{};
				viewport.x = static_cast<float32>(cmd.m_Position.m_X);
				viewport.y = static_cast<float32>(cmd.m_Position.m_Y);
				viewport.width = static_cast<float32>(size.m_X);
				viewport.height = static_cast<float32>(size.m_Y);
				viewport.minDepth = cmd.m_MinDepth;
				viewport.maxDepth = cmd.m_MaxDepth;

				vkCmdSetViewport( vkCmdBuffer, 0, 1, &viewport );

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::SetScissors>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::SetScissors& cmd ) {

				LUM_ASSERT( m_RenderingActive, "SetScissors: Rendering is inactive" );

				if (vkCmdBuffer == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "SetScissors: Invalid command buffer." );
					return;
				}

				VkRect2D scissor{};
				scissor.offset = {
					cmd.m_Offset.m_X,
					cmd.m_Offset.m_Y
				};

				if (cmd.m_Extent.m_X == 0 && cmd.m_Extent.m_Y == 0) {
					scissor.extent = m_SwapchainExtent;
				}
				else if (cmd.m_Extent.m_X == 0 || cmd.m_Extent.m_Y == 0) {
					LUM_LOG_WARN( "SetScissors: Extent must be either fully zero (use swapchain) or fully nonzero; requested=({}, {}).", cmd.m_Extent.m_X, cmd.m_Extent.m_Y );
					return;
				}
				else {
					scissor.extent = {
						cmd.m_Extent.m_X,
						cmd.m_Extent.m_Y
					};
				}

				if (scissor.offset.x < 0 ||
					scissor.offset.y < 0 ||
					static_cast<uint64>( scissor.offset.x ) + scissor.extent.width > m_SwapchainExtent.width ||
					static_cast<uint64>( scissor.offset.y ) + scissor.extent.height > m_SwapchainExtent.height) {
					LUM_LOG_WARN( "SetScissors: Rectangle offset=({}, {}), extent=({}, {}) exceeds swapchain extent=({}, {}).", scissor.offset.x, scissor.offset.y, scissor.extent.width, scissor.extent.height, m_SwapchainExtent.width, m_SwapchainExtent.height );
					return;
				}

				vkCmdSetScissor( vkCmdBuffer, 0, 1, &scissor );

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::UpdateResourceSet>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::UpdateResourceSet& cmd ) {

				// Validate the set and its layout before resolving descriptor bindings.
				LUM_ASSERT(
					m_LogicalDevice != VK_NULL_HANDLE,
					"UpdateResourceSet: Cannot update set id {} because VkDevice is null.",
					cmd.m_SetHandle.m_Id
				);
				LUM_ASSERT(
					m_ResourceSets.Contains( cmd.m_SetHandle ),
					"UpdateResourceSet: Resource set id {} generation {} does not exist.",
					cmd.m_SetHandle.m_Id,
					cmd.m_SetHandle.m_Generation
				);

				if (m_LogicalDevice == VK_NULL_HANDLE ||
					!m_ResourceSets.Contains( cmd.m_SetHandle )) {
					return;
				}

				auto& set = m_ResourceSets[ cmd.m_SetHandle ];
				LUM_ASSERT(
					set.m_VkResourceSet != VK_NULL_HANDLE,
					"UpdateResourceSet: Set id {} has a null VkDescriptorSet.",
					cmd.m_SetHandle.m_Id
				);
				if (set.m_VkResourceSet == VK_NULL_HANDLE) return;
				LUM_ASSERT(
					m_ResourceLayouts.Contains( set.m_Info.m_Layout ),
					"UpdateResourceSet: Layout id {} generation {} for set id {} is invalid.",
					set.m_Info.m_Layout.m_Id,
					set.m_Info.m_Layout.m_Generation,
					cmd.m_SetHandle.m_Id
				);
				if (!m_ResourceLayouts.Contains( set.m_Info.m_Layout )) {
					return;
				}

				auto& layout = m_ResourceLayouts[ set.m_Info.m_Layout ];

				std::vector<VkWriteDescriptorSet> writeSets{};
				std::vector<VkDescriptorBufferInfo> vkBufferInfos{};
				std::vector<VkDescriptorImageInfo> vkImageInfos{};

				// Descriptor writes keep pointers into these vectors until the update call.
				const auto writeCount = cmd.m_BufferInfos.Size( ) +
					cmd.m_ImageInfos.Size( ) + cmd.m_SamplerInfos.Size( );

				writeSets.reserve( writeCount );
				vkBufferInfos.reserve( cmd.m_BufferInfos.Size( ) );
				vkImageInfos.reserve(
					cmd.m_ImageInfos.Size( ) + cmd.m_SamplerInfos.Size( )
				);

				for (const auto& bufferInfo : cmd.m_BufferInfos) {

					LUM_ASSERT(
						m_Buffers.Contains( bufferInfo.m_BufferHandle ),
						"UpdateResourceSet: Buffer id {} generation {} for binding {} "
						"array element {} does not exist.",
						bufferInfo.m_BufferHandle.m_Id,
						bufferInfo.m_BufferHandle.m_Generation,
						bufferInfo.m_Binding,
						bufferInfo.m_ArrayIndex
					);
					if (!m_Buffers.Contains( bufferInfo.m_BufferHandle )) {
						continue;
					}

					auto& buffer = m_Buffers[ bufferInfo.m_BufferHandle ];
					LUM_ASSERT(
						buffer.m_VkBuffer != VK_NULL_HANDLE,
						"UpdateResourceSet: Buffer id {} has a null VkBuffer.",
						bufferInfo.m_BufferHandle.m_Id
					);
					if (buffer.m_VkBuffer == VK_NULL_HANDLE) continue;

					const auto& bindings = layout.m_Info.m_Bindings;
					auto it = std::find_if( bindings.begin( ), bindings.end( ), [ &bufferInfo ]( const auto& b ) {
						return b.m_Binding == bufferInfo.m_Binding;
						} );

					LUM_ASSERT(
						it != bindings.end( ),
						"UpdateResourceSet: Buffer binding {} not found in resource set.",
						bufferInfo.m_Binding
					);
					if (it == bindings.end( )) continue;
					LUM_ASSERT(
						it->m_Type == ResourceType::UniformBuffer ||
						it->m_Type == ResourceType::StorageBuffer,
						"UpdateResourceSet: Buffer resource type does not match binding {}.",
						bufferInfo.m_Binding
					);
					if (it->m_Type != ResourceType::UniformBuffer &&
						it->m_Type != ResourceType::StorageBuffer) continue;
					LUM_ASSERT(
						bufferInfo.m_ArrayIndex < it->m_ResourceCount,
						"UpdateResourceSet: Buffer array index {} exceeds binding {} "
						"count {}.",
						bufferInfo.m_ArrayIndex,
						bufferInfo.m_Binding,
						it->m_ResourceCount
					);
					if (bufferInfo.m_ArrayIndex >= it->m_ResourceCount) continue;
					LUM_ASSERT(
						bufferInfo.m_Offset <= buffer.m_RuntimeInfo.m_Size,
						"UpdateResourceSet: Buffer id {} binding {} offset {} "
						"exceeds buffer size {}.",
						bufferInfo.m_BufferHandle.m_Id,
						bufferInfo.m_Binding,
						bufferInfo.m_Offset,
						buffer.m_RuntimeInfo.m_Size
					);
					if (bufferInfo.m_Offset > buffer.m_RuntimeInfo.m_Size) continue;

					const VkDeviceSize range = bufferInfo.m_Range == 0 ? VK_WHOLE_SIZE : bufferInfo.m_Range;

					LUM_ASSERT(
						range == VK_WHOLE_SIZE ||
						range <= buffer.m_RuntimeInfo.m_Size - bufferInfo.m_Offset,
						"UpdateResourceSet: Buffer id {} binding {} range {} at offset {} "
						"exceeds buffer size {}.",
						bufferInfo.m_BufferHandle.m_Id,
						bufferInfo.m_Binding,
						range,
						bufferInfo.m_Offset,
						buffer.m_RuntimeInfo.m_Size
					);
					if (range != VK_WHOLE_SIZE &&
						range > buffer.m_RuntimeInfo.m_Size - bufferInfo.m_Offset) continue;

					VkDescriptorBufferInfo vkBufferInfo{};
					vkBufferInfo.buffer = buffer.m_VkBuffer;
					vkBufferInfo.offset = bufferInfo.m_Offset;
					vkBufferInfo.range = range;

					vkBufferInfos.push_back( vkBufferInfo );

					VkWriteDescriptorSet vkInfo{};
					vkInfo.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
					vkInfo.dstSet = set.m_VkResourceSet;
					vkInfo.dstBinding = bufferInfo.m_Binding;
					vkInfo.dstArrayElement = bufferInfo.m_ArrayIndex;
					vkInfo.descriptorCount = 1;
					vkInfo.descriptorType = ToVk( it->m_Type );
					vkInfo.pBufferInfo = &vkBufferInfos.back( );

					writeSets.push_back( vkInfo );
				}

				for (const auto& imageInfo : cmd.m_ImageInfos) {

					LUM_ASSERT(
						m_Images.Contains( imageInfo.m_ImageHandle ),
						"UpdateResourceSet: Image id {} generation {} for binding {} "
						"array element {} does not exist.",
						imageInfo.m_ImageHandle.m_Id,
						imageInfo.m_ImageHandle.m_Generation,
						imageInfo.m_Binding,
						imageInfo.m_ArrayIndex
					);
					if (!m_Images.Contains( imageInfo.m_ImageHandle )) continue;

					auto& image = m_Images[ imageInfo.m_ImageHandle ];
					LUM_ASSERT(
						image.m_VkView != VK_NULL_HANDLE,
						"UpdateResourceSet: Image id {} has a null VkImageView.",
						imageInfo.m_ImageHandle.m_Id
					);
					if (image.m_VkView == VK_NULL_HANDLE) continue;

					const auto& bindings = layout.m_Info.m_Bindings;
					auto it = std::find_if( bindings.begin( ), bindings.end( ), [ &imageInfo ]( const auto& b ) {
						return b.m_Binding == imageInfo.m_Binding;
						} );

					LUM_ASSERT(
						it != bindings.end( ),
						"UpdateResourceSet: Image binding {} not found in resource set.",
						imageInfo.m_Binding
					);
					if (it == bindings.end( )) continue;
					LUM_ASSERT(
						it->m_Type == ResourceType::SampledImage ||
						it->m_Type == ResourceType::StorageImage,
						"UpdateResourceSet: Image resource type does not match binding {}.",
						imageInfo.m_Binding
					);
					if (it->m_Type != ResourceType::SampledImage &&
						it->m_Type != ResourceType::StorageImage) continue;
					LUM_ASSERT(
						imageInfo.m_ArrayIndex < it->m_ResourceCount,
						"UpdateResourceSet: Image array index {} exceeds binding {} "
						"count {}.",
						imageInfo.m_ArrayIndex,
						imageInfo.m_Binding,
						it->m_ResourceCount
					);
					if (imageInfo.m_ArrayIndex >= it->m_ResourceCount) continue;

					VkDescriptorImageInfo vkImageInfo{};
					vkImageInfo.imageView = image.m_VkView;
					switch (it->m_Type) {
						case ResourceType::SampledImage:
						vkImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
						break;

						case ResourceType::StorageImage:
						vkImageInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
						break;

						default:
						break;
					}

					vkImageInfos.push_back( vkImageInfo );

					VkWriteDescriptorSet vkInfo{};
					vkInfo.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
					vkInfo.dstSet = set.m_VkResourceSet;
					vkInfo.dstBinding = imageInfo.m_Binding;
					vkInfo.dstArrayElement = imageInfo.m_ArrayIndex;
					vkInfo.descriptorCount = 1;
					vkInfo.descriptorType = ToVk( it->m_Type );
					vkInfo.pImageInfo = &vkImageInfos.back( );

					writeSets.push_back( vkInfo );
				}

				for (const auto& samplerInfo : cmd.m_SamplerInfos) {

					LUM_ASSERT(
						m_Samplers.Contains( samplerInfo.m_SamplerHandle ),
						"UpdateResourceSet: Sampler id {} generation {} for binding {} "
						"array element {} does not exist.",
						samplerInfo.m_SamplerHandle.m_Id,
						samplerInfo.m_SamplerHandle.m_Generation,
						samplerInfo.m_Binding,
						samplerInfo.m_ArrayIndex
					);
					if (!m_Samplers.Contains( samplerInfo.m_SamplerHandle )) continue;

					const auto& bindings = layout.m_Info.m_Bindings;
					auto it = std::find_if(
						bindings.begin( ), bindings.end( ),
						[ &samplerInfo ]( const auto& binding ) {
							return binding.m_Binding == samplerInfo.m_Binding;
						}
					);

					LUM_ASSERT(
						it != bindings.end( ),
						"UpdateResourceSet: Sampler binding {} not found in resource set.",
						samplerInfo.m_Binding
					);
					if (it == bindings.end( )) continue;
					LUM_ASSERT(
						it->m_Type == ResourceType::Sampler,
						"UpdateResourceSet: Sampler resource type does not match "
						"binding {}.",
						samplerInfo.m_Binding
					);
					if (it->m_Type != ResourceType::Sampler) continue;
					LUM_ASSERT(
						samplerInfo.m_ArrayIndex < it->m_ResourceCount,
						"UpdateResourceSet: Sampler array index {} exceeds binding {} "
						"count {}.",
						samplerInfo.m_ArrayIndex,
						samplerInfo.m_Binding,
						it->m_ResourceCount
					);
					if (samplerInfo.m_ArrayIndex >= it->m_ResourceCount) continue;

					VkDescriptorImageInfo vkSamplerInfo{};
					vkSamplerInfo.sampler = m_Samplers[ samplerInfo.m_SamplerHandle ].m_VkSampler;
					LUM_ASSERT(
						vkSamplerInfo.sampler != VK_NULL_HANDLE,
						"UpdateResourceSet: Sampler id {} has a null VkSampler.",
						samplerInfo.m_SamplerHandle.m_Id
					);
					if (vkSamplerInfo.sampler == VK_NULL_HANDLE) continue;

					vkImageInfos.push_back( vkSamplerInfo );

					VkWriteDescriptorSet vkInfo{};
					vkInfo.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
					vkInfo.dstSet = set.m_VkResourceSet;
					vkInfo.dstBinding = samplerInfo.m_Binding;
					vkInfo.dstArrayElement = samplerInfo.m_ArrayIndex;
					vkInfo.descriptorCount = 1;
					vkInfo.descriptorType = ToVk( it->m_Type );
					vkInfo.pImageInfo = &vkImageInfos.back( );

					writeSets.push_back( vkInfo );

				}

				if (!writeSets.empty( )) {
					vkUpdateDescriptorSets(
						m_LogicalDevice,
						static_cast<uint32>(writeSets.size( )),
						writeSets.data( ),
						0,
						nullptr
					);
				}

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::BindResourceSet>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::BindResourceSet& cmd ) {

				if (vkCmdBuffer == VK_NULL_HANDLE ||
					m_BoundPipelineLayout == VK_NULL_HANDLE ||
					!m_ResourceSets.Contains( cmd.m_SetHandle )) {
					LUM_LOG_WARN( "BindResourceSet: Skipping bind; commandBufferNull={}, pipelineLayoutNull={}, setId={}, setGeneration={}, setExists={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE), static_cast<uint32>(m_BoundPipelineLayout == VK_NULL_HANDLE), cmd.m_SetHandle.m_Id, cmd.m_SetHandle.m_Generation, static_cast<uint32>(m_ResourceSets.Contains( cmd.m_SetHandle )) );
					return;
				}

				auto& set = m_ResourceSets[ cmd.m_SetHandle ];

				if (set.m_VkResourceSet == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "BindResourceSet: Resource set id {} contains a null VkDescriptorSet.", cmd.m_SetHandle.m_Id );
					return;
				}

				vkCmdBindDescriptorSets(
					vkCmdBuffer,
					VK_PIPELINE_BIND_POINT_GRAPHICS,
					m_BoundPipelineLayout,
					0,
					1,
					&set.m_VkResourceSet,
					0,
					nullptr
				);

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::TransferImage>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::TransferImage& cmd ) {

				LUM_ASSERT( !m_RenderingActive, "TransferImage: Rendering is active." );

				auto cachedData = ResourceRegistry::GetStatic( ).GetCachedImage( cmd.m_DataHandle );
				if (!cachedData) {
					LUM_LOG_WARN( "TransferImage: Invalid image data handle" );
					return;
				}

				const auto& data = cachedData.Value( );

				if (data.m_Width == 0 || data.m_Height == 0 || data.m_Pixels.empty( )) {
					LUM_LOG_WARN( "TransferImage: Invalid image dimensions or pixel data." );
					return;
				}

				if (!m_Images.Contains( cmd.m_Image )) {
					LUM_LOG_WARN( "TransferImage: Image handle does not exist." );
					return;
				}

				auto& image = m_Images[ cmd.m_Image ];

				if (data.m_Width != image.m_RuntimeInfo.m_Extent.m_Width ||
					data.m_Height != image.m_RuntimeInfo.m_Extent.m_Height) {
					LUM_LOG_WARN( "TransferImage: Pixel dimensions do not match image dimensions." );
					return;
				}

				if (cmd.m_ArrayLayer >= image.m_RuntimeInfo.m_ArrayLayers) {
					LUM_LOG_WARN(
						"TransferImage: Tried to transfer data into {} layer but image has only {} layers.",
						cmd.m_ArrayLayer,
						image.m_RuntimeInfo.m_ArrayLayers
					);
					return;
				}

				auto stagingBuffer = m_StagingBuffers[ m_CurrentFrameIndex ].m_Buffer;
				auto stagingOffset = m_StagingBuffers[ m_CurrentFrameIndex ].m_CurrentOffset;
				auto stagingSize = stagingBuffer.m_RuntimeInfo.m_Size;

				auto alignment = m_Adapter.m_Properties.limits.optimalBufferCopyOffsetAlignment;
				if (alignment > 1) {
					stagingOffset = (stagingOffset + alignment - 1) & ~(alignment - 1);
				}

				const VkDeviceSize dataSize = static_cast<VkDeviceSize>(data.m_Pixels.size( ));

				if (dataSize == 0) {
					LUM_LOG_WARN( "TransferImage: Invalid staging buffer range." );
					return;
				}

				if (stagingOffset > stagingSize || dataSize > stagingSize - stagingOffset) {

					BufferCreateInfo bufferInfo{};
					bufferInfo.m_BufferSize = dataSize;
					bufferInfo.m_DataSize = dataSize;
					bufferInfo.m_Data = data.m_Pixels.data( );
					bufferInfo.m_Usage = BufferUsageFlag::TransferSource;

					BufferHandle fallbackBufferHandle = CreateBuffer( bufferInfo );
					LUM_ASSERT( m_Buffers.Contains( fallbackBufferHandle ), "TransferImage: Couldn't create temporary staging buffer" );
					stagingBuffer = m_Buffers[ fallbackBufferHandle ];

					m_TemporaryStagingBuffers[ m_CurrentFrameIndex ].push( fallbackBufferHandle );

					stagingOffset = 0;

				}
				else {

					void* mapped = nullptr;

					const VkResult mapResult = vkMapMemory(
						m_LogicalDevice,
						stagingBuffer.m_VkMemory,
						stagingOffset,
						dataSize,
						0,
						&mapped
					);

					if (mapResult != VK_SUCCESS || mapped == nullptr) {
						LUM_LOG_ERROR( "TransferImage: vkMapMemory failed (VkResult={}, frame={}, requestedBytes={}, stagingSize={}, imageId={}).", static_cast<int>(mapResult), m_CurrentFrameIndex, dataSize, stagingBuffer.m_RuntimeInfo.m_Size, cmd.m_Image.m_Id );
						return;
					}

					std::memcpy(
						mapped,
						data.m_Pixels.data( ),
						static_cast<usize>(dataSize)
					);

					vkUnmapMemory(
						m_LogicalDevice,
						stagingBuffer.m_VkMemory
					);

					m_StagingBuffers[ m_CurrentFrameIndex ].m_CurrentOffset = stagingOffset + dataSize;

				}

				detail::TransitionImageInfo info{};
				info.m_Image = image;
				info.m_NewLayout = ImageLayout::TransferDestination;
				info.m_NewStage = VK_PIPELINE_STAGE_2_COPY_BIT;
				info.m_NewAccess = VK_ACCESS_2_TRANSFER_WRITE_BIT;
				info.m_VkCommandBuffer = vkCmdBuffer;

				transition_image_layout( info );

				VkBufferImageCopy region{};
				region.bufferOffset = stagingOffset;
				region.bufferRowLength = 0;
				region.bufferImageHeight = 0;

				region.imageSubresource.aspectMask = GetAspectMask( image.m_RuntimeInfo.m_Format );
				region.imageSubresource.mipLevel = 0;
				region.imageSubresource.baseArrayLayer = cmd.m_ArrayLayer;
				region.imageSubresource.layerCount = 1;

				region.imageOffset = { 0, 0, 0 };
				region.imageExtent = {
					data.m_Width,
					data.m_Height,
					1
				};

				vkCmdCopyBufferToImage(
					vkCmdBuffer,
					stagingBuffer.m_VkBuffer,
					image.m_VkImage,
					VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
					1,
					&region
				);

				detail::TransitionImageInfo readInfo{};
				readInfo.m_Image = image;
				readInfo.m_NewLayout = ImageLayout::ShaderReadOnly;
				readInfo.m_NewStage = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
				readInfo.m_NewAccess = VK_ACCESS_2_SHADER_READ_BIT;
				readInfo.m_VkCommandBuffer = vkCmdBuffer;

				transition_image_layout( readInfo );

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::PushConstants>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::PushConstants& cmd ) {

				LUM_ASSERT( cmd.m_Data, "PushConstants: Data pointer is null (offset={}, size={}).", cmd.m_Offset, cmd.m_Size );
				LUM_ASSERT( cmd.m_Size > 0, "PushConstants: Size must be greater than zero (offset={}).", cmd.m_Offset );
				LUM_ASSERT(
					cmd.m_Size % 4 == 0 && cmd.m_Offset % 4 == 0,
					"PushConstants: Offset and size must be 4-byte aligned (offset={}, size={}).", cmd.m_Offset, cmd.m_Size
				);
				LUM_ASSERT(
					cmd.m_Offset <= m_Adapter.m_Properties.limits.maxPushConstantsSize &&
					cmd.m_Size <= m_Adapter.m_Properties.limits.maxPushConstantsSize - cmd.m_Offset,
					"PushConstants: Range [offset={}, end={}) exceeds maxPushConstantsSize={}.", cmd.m_Offset, cmd.m_Offset + cmd.m_Size, m_Adapter.m_Properties.limits.maxPushConstantsSize
				);
				LUM_ASSERT( cmd.m_ShaderStageFlags != 0, "PushConstants: Shader stage flags are empty (offset={}, size={}).", cmd.m_Offset, cmd.m_Size );

				if (m_BoundPipelineLayout == VK_NULL_HANDLE) {
					LUM_LOG_WARN( "PushConstants: No pipeline layout is currently bound" );
					return;
				}

				vkCmdPushConstants(
					vkCmdBuffer,
					m_BoundPipelineLayout,
					ToVk( cmd.m_ShaderStageFlags ),
					cmd.m_Offset,
					cmd.m_Size,
					cmd.m_Data
				);


			}
		);



		m_CommandProcessor.RegisterCommandCall<cmd::TransitionImage>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::TransitionImage& cmd ) {

				LUM_ASSERT( !m_RenderingActive, "TransitionImage: Cannot transition image id {} to use {} while dynamic rendering is active.", cmd.m_Image.m_Id, static_cast<uint32>(cmd.m_NewUse) );
				LUM_ASSERT( m_Images.Contains( cmd.m_Image ), "TransitionImage: Image id {} generation {} does not exist (requested use {}).", cmd.m_Image.m_Id, cmd.m_Image.m_Generation, static_cast<uint32>(cmd.m_NewUse) );

				auto& image = m_Images[ cmd.m_Image ];
				detail::TransitionImageInfo transitionInfo{};
				transitionInfo.m_Image = image;
				transitionInfo.m_VkCommandBuffer = vkCmdBuffer;

				switch (cmd.m_NewUse) {
					case ImageUse::ColorAttachment:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::ColorAttachment ),
						"TransitionImage: Image lacks ColorAttachment usage" );
					transitionInfo.m_NewLayout = ImageLayout::ColorAttachment;
					transitionInfo.m_NewStage = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
					transitionInfo.m_NewAccess = VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
					break;
					case ImageUse::DepthStencilAttachment:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::DepthStencilAttachment ),
						"TransitionImage: Image lacks DepthStencilAttachment usage" );
					transitionInfo.m_NewLayout = ImageLayout::DepthStencilAttachment;
					transitionInfo.m_NewStage = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
					transitionInfo.m_NewAccess = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
					break;
					case ImageUse::Sampled:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::ShaderSampled ),
						"TransitionImage: Image lacks ShaderSampled usage" );
					LUM_ASSERT( !cmd.m_ShaderStages.IsEmpty( ), "TransitionImage: Sampled use requires shader stages" );
					transitionInfo.m_NewLayout = ImageLayout::ShaderReadOnly;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Vertex )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Fragment )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Geometry )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Compute )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
					transitionInfo.m_NewAccess = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
					break;
					case ImageUse::StorageRead:
					case ImageUse::StorageWrite:
					case ImageUse::StorageReadWrite:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::ShaderStorage ),
						"TransitionImage: Image lacks ShaderStorage usage" );
					LUM_ASSERT( !cmd.m_ShaderStages.IsEmpty( ), "TransitionImage: Storage use requires shader stages" );
					transitionInfo.m_NewLayout = ImageLayout::General;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Vertex )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Fragment )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Geometry )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT;
					if (cmd.m_ShaderStages.Has( ShaderStageFlag::Compute )) transitionInfo.m_NewStage |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
					if (cmd.m_NewUse == ImageUse::StorageRead || cmd.m_NewUse == ImageUse::StorageReadWrite)
						transitionInfo.m_NewAccess |= VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
					if (cmd.m_NewUse == ImageUse::StorageWrite || cmd.m_NewUse == ImageUse::StorageReadWrite)
						transitionInfo.m_NewAccess |= VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
					break;
					case ImageUse::TransferSource:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::TransferSource ),
						"TransitionImage: Image lacks TransferSource usage" );
					transitionInfo.m_NewLayout = ImageLayout::TransferSource;
					transitionInfo.m_NewStage = VK_PIPELINE_STAGE_2_COPY_BIT;
					transitionInfo.m_NewAccess = VK_ACCESS_2_TRANSFER_READ_BIT;
					break;
					case ImageUse::TransferDestination:
					LUM_ASSERT( image.m_RuntimeInfo.m_UsageFlags.Has( ImageUsageFlag::TransferDestination ),
						"TransitionImage: Image lacks TransferDestination usage" );
					transitionInfo.m_NewLayout = ImageLayout::TransferDestination;
					transitionInfo.m_NewStage = VK_PIPELINE_STAGE_2_COPY_BIT;
					transitionInfo.m_NewAccess = VK_ACCESS_2_TRANSFER_WRITE_BIT;
					break;
					case ImageUse::Present:
					transitionInfo.m_NewLayout = ImageLayout::Present;
					transitionInfo.m_NewStage = VK_PIPELINE_STAGE_2_NONE;
					transitionInfo.m_NewAccess = VK_ACCESS_2_NONE;
					break;
					default:
					LUM_ASSERT( false, "TransitionImage: Unsupported image use" );
					return;
				}

				transition_image_layout( transitionInfo );
			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::BeginRendering>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::BeginRendering& cmd ) {

				LUM_ASSERT( !m_RenderingActive, "BeginRendering: A rendering scope is already active; cannot begin area {}x{} with {} color attachment(s), depth={}, stencil={}.", cmd.m_RenderArea.m_Width, cmd.m_RenderArea.m_Height, cmd.m_ColorAttachments.Size( ), static_cast<uint32>(static_cast<bool>(cmd.m_DepthAttachment)), static_cast<uint32>(static_cast<bool>(cmd.m_StencilAttachment)) );
				LUM_ASSERT( cmd.m_RenderArea.m_Width > 0, "BeginRendering: Render area width must be > 0 (width={}, height={}).", cmd.m_RenderArea.m_Width, cmd.m_RenderArea.m_Height );
				LUM_ASSERT( cmd.m_RenderArea.m_Height > 0, "BeginRendering: Render area height must be > 0 (width={}, height={}).", cmd.m_RenderArea.m_Width, cmd.m_RenderArea.m_Height );

				VkRenderingInfo vkInfo{};
				vkInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
				vkInfo.pNext = nullptr;
				vkInfo.flags = 0;
				vkInfo.renderArea.offset = { 0, 0 };
				vkInfo.renderArea.extent = {
					cmd.m_RenderArea.m_Width,
					cmd.m_RenderArea.m_Height
				};

				vkInfo.layerCount = cmd.m_LayerCount;
				vkInfo.viewMask = 0;

				//==============================================================
				// Color Attachments
				//==============================================================//

				FixedVector<VkRenderingAttachmentInfo, 4> vkColorAttachments{};

				for (const RenderingAttachment& attachment : cmd.m_ColorAttachments) {

					LUM_ASSERT( m_Images.Contains( attachment.m_Image ), "BeginRendering: Invalid color attachment image" );

					auto& image = m_Images[ attachment.m_Image ];
					LUM_ASSERT( image.m_RuntimeInfo.m_CurrentLayout == ImageLayout::ColorAttachment,
						"BeginRendering: Color attachment was not declared for ColorAttachment use" );

					VkRenderingAttachmentInfo vkAttachment{};
					vkAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
					vkAttachment.storeOp = ToVk( attachment.m_StoreOp );
					vkAttachment.loadOp = ToVk( attachment.m_LoadOp );
					vkAttachment.clearValue = VkClearValue{
						.color = {
							attachment.m_ClearValue.m_Color.m_RGBA.m_R,
							attachment.m_ClearValue.m_Color.m_RGBA.m_G,
							attachment.m_ClearValue.m_Color.m_RGBA.m_B,
							attachment.m_ClearValue.m_Color.m_RGBA.m_A
						}
					};
					vkAttachment.imageView = image.m_VkView;
					vkAttachment.imageLayout = ToVk( image.m_RuntimeInfo.m_CurrentLayout );

					vkColorAttachments.PushBack( vkAttachment );

					//==============================================================
					// Depth Attachment
					//==============================================================//

					VkRenderingAttachmentInfo vkDepthAttachment{};

					if (cmd.m_DepthAttachment) {

						const RenderingAttachment& attachment = cmd.m_DepthAttachment.Value( );

						LUM_ASSERT( m_Images.Contains( attachment.m_Image ), "BeginRendering: Invalid DepthAttachment image" );
						auto& imageInfo = m_Images[ attachment.m_Image ];
						LUM_ASSERT( imageInfo.m_RuntimeInfo.m_CurrentLayout == ImageLayout::DepthStencilAttachment,
							"BeginRendering: Depth attachment was not declared for DepthStencilAttachment use" );

						vkDepthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
						vkDepthAttachment.pNext = nullptr;
						vkDepthAttachment.imageView = imageInfo.m_VkView;
						vkDepthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
						vkDepthAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
						vkDepthAttachment.resolveImageView = VK_NULL_HANDLE;
						vkDepthAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
						vkDepthAttachment.loadOp = ToVk( attachment.m_LoadOp );
						vkDepthAttachment.storeOp = ToVk( attachment.m_StoreOp );
						vkDepthAttachment.clearValue.depthStencil = {
							attachment.m_ClearValue.m_DepthStencil.m_Depth,
							attachment.m_ClearValue.m_DepthStencil.m_Stencil
						};

						vkInfo.pDepthAttachment = &vkDepthAttachment;
					}

					//==============================================================
					// Stencil Attachment
					//==============================================================//

					VkRenderingAttachmentInfo vkStencilAttachment{};

					if (cmd.m_StencilAttachment) {

						const RenderingAttachment& attachment = cmd.m_StencilAttachment.Value( );

						LUM_ASSERT( m_Images.Contains( attachment.m_Image ), "BeginRendering: Invalid StencilAttachment image" );
						auto& imageInfo = m_Images[ attachment.m_Image ];
						LUM_ASSERT( imageInfo.m_RuntimeInfo.m_CurrentLayout == ImageLayout::DepthStencilAttachment,
							"BeginRendering: Stencil attachment was not declared for DepthStencilAttachment use" );

						vkStencilAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
						vkStencilAttachment.pNext = nullptr;
						vkStencilAttachment.imageView = imageInfo.m_VkView;
						vkStencilAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
						vkStencilAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
						vkStencilAttachment.resolveImageView = VK_NULL_HANDLE;
						vkStencilAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
						vkStencilAttachment.loadOp = ToVk( attachment.m_LoadOp );
						vkStencilAttachment.storeOp = ToVk( attachment.m_StoreOp );
						vkStencilAttachment.clearValue.depthStencil = {
							attachment.m_ClearValue.m_DepthStencil.m_Depth,
							attachment.m_ClearValue.m_DepthStencil.m_Stencil
						};

						vkInfo.pStencilAttachment = &vkStencilAttachment;
					}

				}

				vkInfo.colorAttachmentCount = static_cast<uint32>(vkColorAttachments.Size( ));
				vkInfo.pColorAttachments = vkColorAttachments.Empty( ) ? nullptr : vkColorAttachments.Data( );

				vkCmdBeginRendering( vkCmdBuffer, &vkInfo );

				m_RenderingActive = true;

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::EndRendering>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::EndRendering& cmd ) {

				LUM_ASSERT( m_RenderingActive, "EndRendering: No rendering scope is active; commandBufferNull={}.", static_cast<uint32>(vkCmdBuffer == VK_NULL_HANDLE) );

				vkCmdEndRendering( vkCmdBuffer );

				m_RenderingActive = false;
			}
		);


		m_CommandProcessor.RegisterCommandCall<cmd::CopyImageToImage>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::CopyImageToImage& cmd ) {

				LUM_ASSERT( cmd.m_Src != cmd.m_Dst, "CopyImageToImage: Source and destination refer to the same image id {}.", cmd.m_Src.m_Id );

				if (!m_Images.Contains( cmd.m_Src )) {
					LUM_LOG_WARN( "CopyImageToImage: Source image is invalid" );
					return;
				}
				if (!m_Images.Contains( cmd.m_Dst )) {
					LUM_LOG_WARN( "CopyImageToImage: Destination image is invalid" );
					return;
				}

				auto& src = m_Images[ cmd.m_Src ];
				auto& dst = m_Images[ cmd.m_Dst ];

				VkCopyImageToImageInfo info{};
				info.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_IMAGE_INFO;
				info.srcImage = src.m_VkImage;
				info.srcImageLayout = ToVk( src.m_RuntimeInfo.m_CurrentLayout );
				info.dstImage = dst.m_VkImage;
				info.dstImageLayout = ToVk( dst.m_RuntimeInfo.m_CurrentLayout );

				const VkResult res = vkCopyImageToImage( m_LogicalDevice, &info );
				if (res != VK_SUCCESS) {
					LUM_LOG_ERROR( "CopyImageToImage: Failed with VkResult {}", static_cast<int32>(res) );
					return;
				}

			}
		);

		m_CommandProcessor.RegisterCommandCall<cmd::UpdateBuffer>(
			[ this ]( VkCommandBuffer vkCmdBuffer, const cmd::UpdateBuffer& cmd ) {

				LUM_ASSERT( cmd.m_DataSize > 0, "UpdateBuffer: Data size must be greater than zero (bufferId={}, offset={}, size={}).", cmd.m_Buffer.m_Id, cmd.m_Offset, cmd.m_DataSize );
				LUM_ASSERT( cmd.m_DataSize <= 65536 && cmd.m_DataSize % 4 == 0, "UpdateBuffer: Vulkan update size must be 4-byte aligned and at most 65536 bytes (bufferId={}, offset={}, size={}).", cmd.m_Buffer.m_Id, cmd.m_Offset, cmd.m_DataSize );
				LUM_ASSERT( cmd.m_NewData != nullptr, "UpdateBuffer: Source data is null (bufferId={}, offset={}, size={}).", cmd.m_Buffer.m_Id, cmd.m_Offset, cmd.m_DataSize );
				LUM_ASSERT( !m_RenderingActive, "UpdateBuffer: Cannot update buffer id {} at offset {} ({} bytes) while rendering is active.", cmd.m_Buffer.m_Id, cmd.m_Offset, cmd.m_DataSize );

				if (!m_Buffers.Contains( cmd.m_Buffer )) {
					LUM_LOG_WARN( "UpdateBuffer: Destination buffer id {} generation {} does not exist; offset={}, size={}.", cmd.m_Buffer.m_Id, cmd.m_Buffer.m_Generation, cmd.m_Offset, cmd.m_DataSize );
					return;
				}

				auto& buffer = m_Buffers[ cmd.m_Buffer ];
				if (buffer.m_VkBuffer == VK_NULL_HANDLE || cmd.m_Offset > buffer.m_RuntimeInfo.m_Size || cmd.m_DataSize > buffer.m_RuntimeInfo.m_Size - cmd.m_Offset) {
					LUM_LOG_ERROR( "UpdateBuffer: Invalid destination range; bufferId={}, VkBufferNull={}, offset={}, size={}, bufferSize={}.", cmd.m_Buffer.m_Id, static_cast<uint32>(buffer.m_VkBuffer == VK_NULL_HANDLE), cmd.m_Offset, cmd.m_DataSize, buffer.m_RuntimeInfo.m_Size );
					return;
				}

				vkCmdUpdateBuffer(
					vkCmdBuffer,
					buffer.m_VkBuffer,
					cmd.m_Offset,
					cmd.m_DataSize,
					cmd.m_NewData
				);

			}
		);

	}

} // namespace lum::rhi::vk
