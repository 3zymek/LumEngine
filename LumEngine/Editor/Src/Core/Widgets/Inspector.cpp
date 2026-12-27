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
#include "Core/Widgets/Inspector.hpp"

#include "Ecs/EntityComponentSystem.hpp"

namespace lum::editor {

    Inspector::Inspector(ecs::EntityComponentSystem& ecs) noexcept
        : QWidget(nullptr), m_ECS(ecs) {

    }

    void Inspector::Update(
        const Optional<EntityHandle> selectedEntity,
        const Optional<ComponentTypeID> selectedComponent
    ) {

        bool entitySelected = selectedEntity.HasValue();
        bool compSelected = selectedComponent.HasValue();

        // Cannot display component with unknown owner
        if (compSelected && !entitySelected) {
            return;
        }
        else if (entitySelected && !compSelected) {
            // Display each component for entity

            //m_ECS.ForEachComponent(
            //    selectedEntity.Value(),
            //    [&](ComponentBase* base, ecs::ComponentBasePool* pool) {


            //    }
            //);

        }
        else if (entitySelected && compSelected) {



        }



    }

}