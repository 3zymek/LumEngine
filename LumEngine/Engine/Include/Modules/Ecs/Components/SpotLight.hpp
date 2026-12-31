//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: Lights component for the ECS.
//
//=============================================================================//
#pragma once

#include "Core/CoreDefines.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Utils/TypeID.hpp"
#include "Ecs/EcsTypes.hpp"

#include "Ecs/Components/SpotLight.gen.hpp"

namespace lum {

	/* @brief Spot light component — emits light in a cone shape from a single position. */
	LUM_CLASS(
		DisplayName = "Spot Light",
		Category = "LIGHTNING"
	)
		struct CSpotLight : public ComponentBase {

		LUM_GENERATED_BODY()

			LUM_PROPERTY()
			float32 m_Intensity = 100.f;

		LUM_PROPERTY(DragSpeed = 0.2f, MinVal = 0.1f)
			float32 m_Radius = 10.f; // Maximum range of the light

		LUM_PROPERTY(DragSpeed = 0.2f, MinVal = 0.1f)
			float32 m_InnerAngle = 15.f;

		LUM_PROPERTY(DragSpeed = 0.2f, MinVal = 0.1f)
			float32 m_OuterCone = 30.f;

		LUM_PROPERTY()
			Vector3 m_Direction = Vector3(0.f, -1.f, 0.f);

		LUM_PROPERTY(DragSpeed = 0.2f, MaxVal = 1.0f)
			Vector3 m_Color = Vector3(1.f); // Light color in linear RGB

	};

	LUM_CLASS_EXTENSIONS()

} // namespace lum