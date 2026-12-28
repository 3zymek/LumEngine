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
#include <QSpinBox>

#include "Core/Utils/Optional.hpp"
#include "Ecs/EcsTypes.hpp"

#include "Ecs/EntityComponentSystem.hpp"

namespace lum::editor {

    class IInspector : public QWidget {

        Q_OBJECT

    public:

        virtual ~IInspector( ) = default;
        virtual QWidget* Widget( ) = 0;
        virtual void Bind( ecs::EntityComponentSystem& ecs, EntityHandle entity ) = 0;
        virtual void Sync( ecs::EntityComponentSystem& ecs, EntityHandle entity ) = 0;
        virtual void Unbind( ) = 0;

    private:

    };

    
    class InspectorCTransform : public IInspector {

        Q_OBJECT

    public:

        explicit InspectorCTransform( ) {

            m_Position = new QSpinBox( );
            m_Rotation = new QSpinBox( );
            m_Scale = new QSpinBox( );

        }

    private:

        QSpinBox* m_Position;
        QSpinBox* m_Rotation;
        QSpinBox* m_Scale;

    };


    class Inspector final : public QWidget {

        Q_OBJECT

    public:

        void Update(
            const Optional<EntityHandle> selectedEntity,
            const Optional<ComponentTypeID> selectedComponent
        );

    private:

        QVBoxLayout* m_QBoxLayout = nullptr;

    };

}
