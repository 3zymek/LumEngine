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
#include "Core/Utils/LogMacros.hpp"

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

                auto current = m_Tree->currentItem();

                auto entity = current->data(0, HierarchyRole::EntityRole);

                if (entity.isValid()) {

                    m_SelectedEntity = entity.value<EntityHandle>();
                    m_SelectedComponent = Optional<ComponentTypeID>::Empty();

                }
                else {

                    auto comp = current->data(0, HierarchyRole::ComponentRole);
                    if (comp.isValid()) {

                        auto parentEnt = current->parent()->data(0, HierarchyRole::EntityRole);

                        if (parentEnt.isValid()) {
                            m_SelectedEntity = parentEnt.value<EntityHandle>();
                            m_SelectedComponent = comp.value<ComponentTypeID>();
                        }

                    }

                }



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
                HierarchyRole::EntityRole,
                QVariant::fromValue(entity)
            );

            scene().GetECS().ForEachComponent(
                entity,
                [&](SafePtr<const ComponentBase> base, ecs::ComponentBasePool* pool) {

                    const char* name = pool->GetDisplayName().data();
                    auto* comp = new QTreeWidgetItem({ name });
                    comp->setData(
                        0,
                        HierarchyRole::ComponentRole,
                        pool->GetTypeId()
                    );
                    entityWidget->addChild(comp);

                }
            );

            m_Tree->addTopLevelItem(entityWidget);

            });

        m_LastEntityCount = entityCount;

    }

    Optional<EntityHandle> SceneHierarchyWidget::GetSelectedEntity() const noexcept {
        return m_SelectedEntity;
    }
    Optional<ComponentTypeID> SceneHierarchyWidget::GetSelectedComponent() const noexcept {
        return m_SelectedComponent;
    }

} // namespace lum::editor
