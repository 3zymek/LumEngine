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
#include <QGroupBox>
#include <QGridLayout>

#include "Ecs/EcsTypes.hpp"
#include "Ecs/EntityComponentSystem.hpp"
#include "Ecs/Components/Transform.hpp"

//namespace lum::ecs {
//	class EntityComponentSystem;
//}

namespace lum::editor {

	class IInspectorWidget : public QGroupBox {

		Q_OBJECT
			
	public:

		virtual void Bind( ecs::EntityComponentSystem& ecs, EntityID id ) = 0;
		virtual void Sync( ) = 0;
		virtual void Unbind( ) = 0;

	protected:

		SafePtr<ecs::EntityComponentSystem> m_ECS = nullptr;
		EntityID m_Entity{};

	};

	class CTransformInspector final : public IInspectorWidget {
	public:

		//explicit CTransformInspector(QWidget* parent = nullptr ) : QGroupBox(QStringLiteral("Transform" ), this ) {}

		void Bind( ecs::EntityComponentSystem& ecs, EntityID id ) override {

			m_ECS = ecs;
			m_Entity = id;

			const bool hasComp = m_ECS( ).HasComponent<CTransform>( id );
			setEnabled( hasComp );

			if (hasComp) {
				Sync( );
			}

		}
		
		void Sync( ) override {

			if (!m_ECS) {
				setEnabled( false );
				return;
			}

			const auto comp = m_ECS( ).GetComponent<CTransform>( m_Entity );
			if (!comp) {
				setEnabled( false );
				return;
			}

			setEnabled( true );
			//
			//
			//

		}

		void Unbind( ) override {
			m_ECS = nullptr;
			m_Entity = {};
			setEnabled( false );
		}

	private:

		//QGroupBox

	};

}