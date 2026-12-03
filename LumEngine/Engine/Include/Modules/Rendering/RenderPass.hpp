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

	class PassBuilder {
	public:

		GraphImageID CreateImage( const rhi::ImageCreateInfo& info, ResourceAccessFlags access );
		void SetPassName( const String& name );

	private:

		friend class RenderGraph;

		std::vector<std::pair<GraphImageID, rhi::ImageCreateInfo>> m_RegisteredImages{};
		String m_Name{};

	};

	struct PassSetupInfo {
		SafePtr<render::RendererContext> m_RenderContext = nullptr;
	};
	



	class ExecutePassContext {
	public:

		rhi::ImageHandle GetImage( const GraphImageID id ) const;

	private:

		friend class RenderGraph;

		SafePtr<SparseSet<GraphID, rhi::ImageHandle>> m_Images = nullptr;

	};




	class IRenderPass {
	public:

		virtual ~IRenderPass( ) {};

		virtual void Setup( const PassSetupInfo& info, PassBuilder& builder ) = 0;
		virtual void RefreshResources( ) = 0;
		virtual void Execute( ExecutePassContext& ctx ) = 0;

	protected:

		String m_Name{};

	};

} // namespace lum::render