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

        auto& mgr = scene.GetECS();
        auto& hierarchy = mgr.GetHierarchy();

        mgr.EachWithID<CTransform>(
            [&](EntityID id, CTransform& transform) {

                if (hierarchy.m_Parents.contains(id)) return;

                transform.m_WorldMatrix = Matrix4(1.0f);
                transform.m_WorldMatrix = Translate(transform.m_WorldMatrix, transform.m_Position);
                transform.m_WorldMatrix = Rotate(transform.m_WorldMatrix, transform.m_Rotation);
                transform.m_WorldMatrix = Scale(transform.m_WorldMatrix, transform.m_Scale);

            }
        );

        for (auto& [parent, children] : hierarchy.m_Children) {
            for (EntityID child : children)
                update_entity_recursive(scene, child);
        }

    }

    void TransformSystem::update_entity_recursive(Scene& scene, EntityID id) {

        auto& mgr = scene.GetECS();
        auto& hierarchy = mgr.GetHierarchy();

        auto parentTransform = mgr.GetComponent<CTransform>(hierarchy.m_Parents[id]);
        mgr.ChangeComponent<CTransform>(id, [&](CTransform& transform) {
            transform.m_WorldMatrix = Matrix4(1.0f);
            transform.m_WorldMatrix = Translate(transform.m_WorldMatrix, transform.m_Position);
            transform.m_WorldMatrix = Rotate(transform.m_WorldMatrix, transform.m_Rotation);
            transform.m_WorldMatrix = Scale(transform.m_WorldMatrix, transform.m_Scale);
            if (parentTransform)
                transform.m_WorldMatrix = parentTransform().m_WorldMatrix * transform.m_WorldMatrix;
        });

        if (hierarchy.m_Children.contains(id)) {
            for (EntityID child : hierarchy.m_Children[id])
                update_entity_recursive(scene, child);
        }

    }

} // namespace lum
