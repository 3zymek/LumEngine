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

#include <utility>
#include <vector>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Core/Utils/SparseSet.hpp"
#include "Rendering/Pipeline/DebugResourceDeclaration.hpp"
#include "Rendering/Pipeline/GraphTypes.hpp"
#include "Rhi/Interfaces/Core/RhiCommandBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rendering/RenderingTypes.hpp"

namespace lum::render {

	class RendererContext;

	struct PassDetails {
		String m_Name = "NOT NAMED";
	};

	class PassBuilder {
	public:

		GraphImageID CreateImage( const GraphImageCreateInfo& info );
		void DeclareImageAccess( const GraphImageID id, const GraphImageDeclaration& decl ) noexcept;

	private:

		friend class RenderGraph;

		std::vector<std::pair<GraphImageID, GraphImageCreateInfo>> m_RegisteredImages{};
		detail::ResourceDeclarations m_Declarations{};
		PassDetails m_Details{};

	};

	struct PassSetupInfo {
		SafePtr<render::RendererContext> m_RenderContext = nullptr;
		SafePtr<const CameraUniform> m_CameraUniform{};
	};

	class PassContext {
	public:

		rhi::ImageHandle GetColorImage( const GraphImageID id, ResourceAccess access ) const;
		rhi::ImageHandle GetDepthStencilImage( const GraphImageID id, ResourceAccess access ) const;
		rhi::ImageHandle GetSampledImage( const GraphImageID id ) const;

		rhi::CommandBuffer& GetCommandBuffer( ) noexcept { return m_CommandBuffer; }

	private:

		friend class RenderGraph;

		rhi::CommandBuffer m_CommandBuffer{};
		SafePtr<SparseSet<GraphID, GraphImage>> m_Images = nullptr;
		detail::ResourceDeclarations m_Declarations{};
		StringView m_PassName{};

	};


	class IRenderPass {
	public:

		virtual ~IRenderPass( ) = default;

		virtual void Setup( const PassSetupInfo& info, PassBuilder& builder ) = 0;
		virtual void Execute( PassContext& ctx ) = 0;
		virtual void OnResize( PassContext& ctx, uint32 width, uint32 height ) {}
		virtual void OnResourcesCreated( PassContext& ctx ) {}

		void SetName( const String& name ) { m_Name = name; }
		const StringView GetName( ) const noexcept { return m_Name; }

	protected:

		String m_Name = "NOT NAMED";

	};



	struct GraphPass {

		SafePtr<IRenderPass> m_Pass{};
		detail::ResourceDeclarations m_Declarations{};

	};

} // namespace lum::render