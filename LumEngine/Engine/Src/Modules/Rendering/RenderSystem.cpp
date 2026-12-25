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

// Header file impl
#include "Rendering/RenderSystem.hpp"

#include "Rendering/Renderer.hpp"
#include "Scene/Scene.hpp"
#include "Ecs/Components/Transform.hpp"
#include "Ecs/Components/Mesh.hpp"
#include "Ecs/Components/Material.hpp"

namespace lum::render {

    void RenderingSystem::Initialize(render::Renderer& renderer) {
        m_Renderer = renderer;
    }

    void RenderingSystem::Update(SafePtr<Scene> scene) {

        if (!scene)
            return;

        scene().GetECS().EachWithID<CTransform, CStaticMesh, CMaterialInstance>(
            [&](EntityID id, CTransform& tranform, CStaticMesh& mesh, CMaterialInstance& mat) {

                render::RenderInstance inst{
                    .m_StaticMesh = mesh,
                    .m_Transform = tranform,
                    .m_Material = mat
                };

                m_Renderer().SubmitInstance(inst);

            }
        );

    }

}
