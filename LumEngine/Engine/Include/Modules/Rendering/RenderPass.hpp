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

#include "Rendering/RenderGraph.hpp"
#include "Core/Utils/Flags.hpp"

namespace lum::render {

	class RendererContext;

	class RenderPassBuilder {
	public:

		GraphImage CreateImage( const rhi::ImageCreateInfo& info, ResourceAccessFlags access );
		void SetPassName( const String& name );

	private:

		friend class RenderGraph;

		std::vector<std::pair<GraphImage, rhi::ImageCreateInfo>> m_RegisteredImages{};
		String m_Name{};

	};

	struct RenderPassSetupInfo {
		SafePtr<render::RendererContext> m_RenderContext = nullptr;
	};

	class IRenderPass {
	public:

		virtual ~IRenderPass() {};

		virtual void Setup(const RenderPassSetupInfo& info, RenderPassBuilder& builder) = 0;
		virtual void RefreshResources() = 0;
		virtual void Execute() = 0;

	protected:

		String m_Name{};

	};

#	define LUM_DEFAULT_SETUP_IRENDER_PASS( info ) \
		m_Name = info.m_Name

} // namespace lum::render