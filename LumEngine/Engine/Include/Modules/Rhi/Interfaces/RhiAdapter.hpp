#pragma once

#include <unordered_map>
#include <unordered_set>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Ranged.hpp"
#include "Rhi/RhiTypes.hpp"

namespace lum::rhi {

	// Broad hardware category reported for a graphics adapter.
	enum class AdapterType : uint8 {
		Discrete,   // Dedicated GPU with its own local video memory.
		Integrated, // GPU integrated with the CPU and typically sharing system memory.
		Virtual,    // Adapter exposed by a virtualized graphics environment.
		Cpu,        // Software or CPU-based rendering adapter.
		Unknown     // Adapter category was not identified.
	};

	// Memory and device type information used to compare graphics adapters.
	struct AdapterDescription {
		AdapterType m_AdapterType = AdapterType::Unknown;
		uint64 m_DedicatedVideoMemory = 0;
		uint64 m_SharedSystemMemory = 0;
	};


	// Optional GPU capabilities that can be required or weighted during adapter selection.
	enum class AdapterFeature {

		Anisotropy,        // Supports anisotropic texture filtering.
		GeometryShader,    // Supports geometry shader stages.
		TessellationShader,// Supports tessellation control and evaluation stages.
		MultiViewport,     // Allows a draw to use more than one viewport.
		IndependentBlend,  // Allows separate blend state for each color attachment.
		SampleRateShading, // Allows fragment shader execution to vary by sample.
		WideLines,         // Supports line widths greater than one pixel.

	};

	class AdapterRequirements {
	public:

		// Reject adapters that do not support this feature.
		void AddRequiredFeature( AdapterFeature feature ) {
			m_RequiredFeatures.emplace( feature );
		}

		// Prefer adapters supporting this feature; weight is used in scoring.
		void AddFeature( AdapterFeature feature, Ranged<uint32, 0, 100> weight ) {
			m_FeatureWeights.try_emplace( feature, weight );
		}

		const std::unordered_set<AdapterFeature>& GetRequiredFeatures( ) const noexcept { return m_RequiredFeatures; }
		const std::unordered_map<AdapterFeature, uint32>& GetFeatures( ) const noexcept { return m_FeatureWeights; }

	private:

		std::unordered_set<AdapterFeature> m_RequiredFeatures{};
		std::unordered_map<AdapterFeature, uint32> m_FeatureWeights{};

	};

} // namespace lum::rhi
