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

#include "Ecs/EcsTypes.hpp"
#include "Ecs/ComponentPool.hpp"
#include "Scene/SceneManager.hpp"

namespace lum::editor {

    void SceneHierarchyWidget::Initialize() {

        m_Tree = new QTreeWidget(this);

        m_Tree->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        m_Tree->setColumnCount(1);
        m_Tree->setHeaderLabel("Scene Hierarchy");

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(m_Tree);

        connect(
            m_Tree,
            &QTreeWidget::itemSelectionChanged,
            this,
            [this]() {
                // Finish entity selection
            }
        );

    }

    void SceneHierarchyWidget::Update(SafePtr<Scene> scene) {

        if (!scene)
            return;

        usize entityCount = scene().GetECS().EntitiesCount();

        if (entityCount == m_LastEntityCount)
            return;

        scene().GetECS().ForEachEntity([&](auto entity, auto&) {

            if (entityCount <= m_LastEntityCount) return;
            auto entityId = FormatString(
                "Entity {}", entity.m_Id
            );
            auto* entityWidget = new QTreeWidgetItem({ entityId.c_str() });

            entityWidget->setData(
                0,
                Qt::UserRole,
                entity.m_Id
            );

            connect(
                entityWidget,
                &QTreeWidgetItem::isSelected(),

                )

                scene().GetECS().ForEachComponent(
                    entity,
                    [&](SafePtr<const ComponentBase> base, ecs::ComponentBasePool* pool) {

                        const char* name = pool->GetDisplayName().data();
                        auto* comp = new QTreeWidgetItem({ name });
                        entityWidget->addChild(comp);

                    }
                );

            m_Tree->addTopLevelItem(entityWidget);

            });

        m_LastEntityCount = entityCount;

    }

} // namespace lum::editor
