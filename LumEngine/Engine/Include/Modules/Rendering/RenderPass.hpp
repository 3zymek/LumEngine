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

	class RenderPassBuilder {
	public:

		void RegisterImage(GraphImage image, Flags<ResourceAccess> access);

	private:



	};

	class IRenderPass {
	public:

		virtual ~IRenderPass() {};

		virtual void Setup(RenderPassBuilder& builder) = 0;
		virtual void Execute() = 0;

	};

} // namespace lum::render