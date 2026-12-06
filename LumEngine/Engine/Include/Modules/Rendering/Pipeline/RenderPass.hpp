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

#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Core/Utils/SparseSet.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Core/Utils/Flags.hpp"

namespace lum::render {

	class RendererContext;

	struct PassDetails {
		String m_Name = "NOT NAMED";
	};

	class PassBuilder {
	public:

		GraphImageID CreateImage( const rhi::ImageCreateInfo& info );
		void DeclareImageAccess( const GraphImageID id, const GraphImageDeclaration& decl ) noexcept;

	private:

		friend class RenderGraph;

		std::vector<std::pair<GraphImageID, rhi::ImageCreateInfo>> m_RegisteredImages{};
		detail::ResourceDeclarations m_Declarations{};
		PassDetails m_Details{};

	};

	struct PassSetupInfo {
		SafePtr<render::RendererContext> m_RenderContext = nullptr;
	};

	class ExecutePassContext {
	public:

		rhi::ImageHandle GetImage( const GraphImageID id ) const;
		rhi::CommandBuffer& GetCommandBuffer( ) noexcept { return m_CommandBuffer; }

	private:

		friend class RenderGraph;

		rhi::CommandBuffer m_CommandBuffer{};
		SafePtr<SparseSet<GraphID, rhi::ImageHandle>> m_Images = nullptr;
		detail::ResourceDeclarations m_Declarations{};
		StringView m_PassName{};

	};




	class IRenderPass {
	public:

		virtual ~IRenderPass( ) = default;

		virtual void Setup( const PassSetupInfo& info, PassBuilder& builder ) = 0;
		virtual void Execute( ExecutePassContext& ctx ) = 0;
		virtual void OnResize( uint32 width, uint32 height ) {}

		void SetName( const String& name ) { m_Name = name; }
		const StringView GetName( ) const noexcept { return m_Name; }

	protected:

		String m_Name = "NOT NAMED";

	};

} // namespace lum::render