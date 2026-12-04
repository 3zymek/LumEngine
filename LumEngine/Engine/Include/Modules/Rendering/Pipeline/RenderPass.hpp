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
#include "Core/Utils/Flags.hpp"

namespace lum::render {

	class RendererContext;

	struct PassDetails {
		String m_Name = "NOT NAMED";
	};

	class PassBuilder {
	public:

		GraphImageID CreateImage(const rhi::ImageCreateInfo& info);
		void DeclareImageAccess(const GraphImageID id, ResourceAccessFlags access) noexcept;
		void SetPassName(const String& name);

	private:

		friend class RenderGraph;

		std::vector<std::pair<GraphImageID, rhi::ImageCreateInfo>> m_RegisteredImages{};
		std::vector<std::pair<GraphImageID, ResourceAccessFlags>> m_DeclaredAccess{};
		detail::DebugResourceDeclarations m_Declarations{};
		PassDetails m_Details{};

	};

	struct PassSetupInfo {
		SafePtr<render::RendererContext> m_RenderContext = nullptr;
	};

	class ExecutePassContext {
	public:

		rhi::ImageHandle GetImage(const GraphImageID id) const;

	private:

		friend class RenderGraph;

		SafePtr<SparseSet<GraphID, rhi::ImageHandle>> m_Images = nullptr;
		detail::DebugResourceDeclarations m_Declarations{};
		StringView m_PassName{};

	};




	class IRenderPass {
	public:

		virtual ~IRenderPass() = default;

		virtual void Setup(const PassSetupInfo& info, PassBuilder& builder) = 0;
		virtual void RefreshResources() = 0;
		virtual void Execute(ExecutePassContext& ctx) = 0;

		void SetName(const String& name) { m_Name = name; }
		const StringView GetName() const noexcept { return m_Name; }

	protected:

		String m_Name = "NOT NAMED";

	};

} // namespace lum::render