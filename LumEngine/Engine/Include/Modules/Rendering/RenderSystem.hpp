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

#include "Core/Utils/SafePtr.hpp"

namespace lum {

    class Scene;

    namespace render {

        class Renderer;

        class RenderingSystem {
        public:

            void Initialize(render::Renderer& renderer);
            void Update(SafePtr<Scene> scene);

        private:

            SafePtr<render::Renderer> m_Renderer = nullptr;

        };
    }

} // namespace lum