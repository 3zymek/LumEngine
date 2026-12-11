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

#include "Core/Utils/SafePtr.hpp"
#include "Core/CoreTypes.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rhi/Interfaces/Core/RhiBuffer.hpp"
#include "Rhi/Interfaces/Core/RhiResourceSet.hpp"
#include "Rhi/Interfaces/Core/RhiSampler.hpp"

namespace lum::render {

    class SkyboxPass : public IRenderPass {
    public:

        void Setup(const PassSetupInfo& info, PassBuilder& builder) override;
        void Execute(PassContext& ctx) override;

    private:

        SafePtr<RendererContext> m_Ctx = nullptr;

        GraphImageID m_Output{};
        rhi::BufferHandle m_VertexBuffer{};
        rhi::BufferHandle m_IndicesBuffer{};
        rhi::ResourceLayoutHandle m_ResourceLayout{};
        rhi::ResourceSetHandle m_ResourceSet{};
        rhi::SamplerHandle m_Sampler{};

        static const inline std::vector<rhi::Vertex> s_CubemapVertices = {
            { { 1.0f, 1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
            { { 1.0f, -1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
            { { -1.0f, -1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },
            { { -1.0f, 1.0f, 1.0f },{ 0.0f, 0.0f, -1.0f } },

            { { 1.0f, 1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
            { { 1.0f, -1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
            { { -1.0f, -1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } },
            { { -1.0f, 1.0f, -1.0f },{ 0.0f, 0.0f, 0.0f } }
        };

        static const inline std::vector<uint32_t> s_CubemapIndices = {
            // +Z
            0, 1, 2,
            0, 2, 3,

            // -Z
            7, 6, 5,
            7, 5, 4,

            // +X
            4, 5, 1,
            4, 1, 0,

            // -X
            3, 2, 6,
            3, 6, 7,

            // +Y
            4, 0, 3,
            4, 3, 7,

            // -Y
            1, 5, 6,
            1, 6, 2
        };

        void setup_cubemap_mesh();
        void setup_resource_set();
        void update_resource_set();
        void setup_sampler();

    };

} // namespace lum::render