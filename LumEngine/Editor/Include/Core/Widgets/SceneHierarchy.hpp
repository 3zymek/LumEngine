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

#include <QWidget>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/SafePtr.hpp"
#include "Core/Utils/Optional.hpp"
#include "Ecs/EcsTypes.hpp"

class QTreeWidget;

namespace lum {
    class Scene;
}

Q_DECLARE_METATYPE(lum::EntityHandle)

namespace lum::editor {

    enum HierarchyRole {
        EntityRole = (Qt::UserRole + 1),
        ComponentRole = (Qt::UserRole + 2)
    };

    class SceneHierarchyWidget final : public QWidget {

        Q_OBJECT

    public:

        void Initialize();
        void Update(SafePtr<Scene> scene);

        Optional<EntityHandle> GetSelectedEntity() const noexcept;
        Optional<ComponentTypeID> GetSelectedComponent() const noexcept;

    private:

        Optional<EntityHandle> m_SelectedEntity{};
        Optional<ComponentTypeID> m_SelectedComponent{};
        usize m_LastEntityCount = 0;
        QTreeWidget* m_QTree = nullptr;

    };


} // namespace lum::editor
