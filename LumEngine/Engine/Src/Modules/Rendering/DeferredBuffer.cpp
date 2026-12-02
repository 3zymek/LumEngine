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

// Header file impl
#include "Rendering/DeferredBuffer.hpp"

#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Core/CoreTypes.hpp"

namespace lum::render {

	void DeferredBuffer::Initialize(rhi::IRenderDevice& device) {
		m_RenderDevice = device;
		create_assets();
	}

	void DeferredBuffer::RefreshResources() {
		create_assets();
	}

	rhi::ImageHandle DeferredBuffer::GetAttachment(DeferredAttachment attachment) const noexcept {
		switch (attachment) {
		case DeferredAttachment::Albedo:
		{
			return m_AlbedoAttachment;
		}
		case DeferredAttachment::Depth:
		{
			return m_DepthAttachment;
		}
		case DeferredAttachment::Lit:
		{
			return m_LitAttachment;
		}
		case DeferredAttachment::Normal:
		{
			return m_NormalAttachment;
		}
		default:
		{
			break;
		}
		}
		return m_AlbedoAttachment;
	}

	void DeferredBuffer::create_assets() {

		auto extent = m_RenderDevice().GetSwapchainExtent();


	}

} // namespace lum
