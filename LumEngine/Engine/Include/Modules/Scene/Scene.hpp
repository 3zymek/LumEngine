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

#include "Core/CoreTypes.hpp"
#include "Core/CoreDefines.hpp"
#include "Ecs/EntityComponentSystem.hpp"
#include "Ecs/EntityHierarchy.hpp"
#include "Ecs/EcsTypes.hpp"
#include "Core/Utils/Optional.hpp"
#include "Platform/FileSystem/Path.hpp"

namespace lum {

    /* @brief Represents a single scene — holds a list of active entities
    *  and their corresponding ECS manager.
    */
    class LUM_API Scene {
    public:

        void Initialize(ev::EventBus& bus) noexcept {
            m_ECS.Initialize(bus);
        }
        auto GetECS() noexcept -> ecs::EntityComponentSystem& {
            return m_ECS;
        }
        auto GetScenePath() const noexcept -> Path {
            return m_ScenePath;
        }

    private:

        /* @brief ECS manager owning and managing components for this scene. */
        ecs::EntityComponentSystem m_ECS{};

        /* @brief Path of this scene. */
        Path m_ScenePath{};

    };

} // namespace lum
