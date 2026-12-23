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

#include "Core/Math/MatrixOperations.hpp"
#include "Core/Math/Mat4.hpp"
#include "Ecs/EcsTypes.hpp"
#include "Scene/Scene.hpp"
#include "Ecs/EntityComponentSystem.hpp"
#include "Ecs/TransformSystem.hpp"
#include "Scene/SceneManager.hpp"

#include "Ecs/Components/Transform.hpp"

namespace lum {

    void TransformSystem::Update(Scene& scene) {

        ecs::EntityComponentSystem& mgr = scene.m_EntityMgr;

        mgr.EachWithID<CTransform>(
            [&](EntityID id, CTransform& transform) {

                if (scene.m_Parents.contains(id)) return;

                transform.m_WorldMatrix = Matrix4(1.0f);
                transform.m_WorldMatrix = Translate(transform.m_WorldMatrix, transform.m_Position);
                transform.m_WorldMatrix = Rotate(transform.m_WorldMatrix, transform.m_Rotation);
                transform.m_WorldMatrix = Scale(transform.m_WorldMatrix, transform.m_Scale);

            }
        );

        for (auto& [parent, children] : scene.m_Children) {
            for (EntityID child : children)
                update_entity_recursive(scene, child);
        }

    }

    void TransformSystem::update_entity_recursive(Scene& scene, EntityID id) {

        ecs::EntityComponentSystem& mgr = scene.m_EntityMgr;

        CTransform* transform = mgr.GetComponent<CTransform>(id);

        transform->m_WorldMatrix = Matrix4(1.0f);
        transform->m_WorldMatrix = Translate(transform->m_WorldMatrix, transform->m_Position);
        transform->m_WorldMatrix = Rotate(transform->m_WorldMatrix, transform->m_Rotation);
        transform->m_WorldMatrix = Scale(transform->m_WorldMatrix, transform->m_Scale);

        if (CTransform* parentTransform = mgr.GetComponent<CTransform>(scene.m_Parents[id]))
            transform->m_WorldMatrix = parentTransform->m_WorldMatrix * transform->m_WorldMatrix;

        if (scene.m_Children.contains(id)) {
            for (EntityID child : scene.m_Children[id])
                update_entity_recursive(scene, child);
        }

    }

} // namespace lum