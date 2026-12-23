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

#include <QTreeWidget>
#include <QTreeWidgetItem>

// Header file impl
#include "Core/Widgets/SceneHierarchy.hpp"

#include "Scene/SceneManager.hpp"
#include "Ecs/EcsTypes.hpp"
#include "Ecs/Entity.hpp"

namespace lum::editor {

    void SceneHierarchyWidget::Initialize(SceneManager& mgr) {

        m_SceneManager = mgr;

        m_Tree = new QTreeWidget(this);

        m_Tree->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        m_Tree->setColumnCount(1);
        m_Tree->setHeaderLabel("Scene Hierarchy");

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(m_Tree);

        auto* ent = new QTreeWidgetItem({ "Entity 1" });
        auto* comp = new QTreeWidgetItem({ "Component 1" });
        ent->addChild(comp);
        m_Tree->addTopLevelItem(ent);

    }

    void SceneHierarchyWidget::Update() {

        auto scene = m_SceneManager().GetCurrentScene();
        if (!scene)
            return;

        auto entityCount = scene().m_Entities.size();

        if (entityCount == m_LastEntityCount)
            return;
        /*
        for (usize i = m_LastEntityCount; i < entityCount; i++) {

            auto entity = scene().m_Entities[i];

            auto* entityWidget = new QTreeWidget(m_Tree);

            scene().m_EntityMgr.ForEachComponent(
                entity.GetId(),
                [&](ComponentBase* base, detail::ComponentBasePool* pool) {

                }
            );*/

        m_LastEntityCount = entityCount;

    }

} // namespace lum::editor