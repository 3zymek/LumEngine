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

#include "Core/Utils/Optional.hpp"
#include "Ecs/EcsTypes.hpp"

#include "Ecs/EntityComponentSystem.hpp"

namespace lum::editor {

    class Inspector : public QWidget {
    public:

        explicit Inspector(ecs::EntityComponentSystem& ecs) noexcept;
        void Update(
            const Optional<EntityHandle> selectedEntity,
            const Optional<ComponentTypeID> selectedComponent
        );

    private:

        ecs::EntityComponentSystem& m_ECS;

    };

}
