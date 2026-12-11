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
#include "Core/CorePch.hpp"

// Header impl file
#include "Rendering/Passes/SkyboxPass.hpp"

#include "Core/CoreTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rhi/Interfaces/Core/RhiImage.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"

namespace lum::render {

    void SkyboxPass::Setup(const PassSetupInfo& info, PassBuilder& builder) {

        SetName("Screen");

        info.m_RenderContext().Assert();
        m_Ctx = info.m_RenderContext;

        setup_cubemap_mesh();

        {
            rhi::ImageCreateInfo imgInfo{};
            imgInfo.m_ArrayLayers = 6;
            imgInfo.m_Dimension = rhi::ImageDimension::Image2D;
            imgInfo.m_Format = rhi::ImageFormat::RGBA16_FLOAT;
            imgInfo.m_MipmapLevels = 1;
            imgInfo.m_UsageFlags = rhi::ImageUsageFlag::ShaderSampled;
            imgInfo.m_ViewType = rhi::ImageViewType::ImageCube;

            GraphImageCreateInfo graphInfo{};
            graphInfo.m_RhiInfo = imgInfo;
            graphInfo.m_AlignExtentToWindow = false;

            m_Output = builder.CreateImage(graphInfo);

            GraphImageDeclaration decl{};
            decl.m_Access = ResourceAccess::Read;
            decl.m_Stages = rhi::ShaderStageFlag::Fragment;
            decl.m_Use = rhi::ImageUse::Sampled;
            builder.DeclareImageAccess(m_Output, decl);

        }

    }

    void SkyboxPass::Execute(PassContext& ctx) {

    }

    void SkyboxPass::setup_cubemap_mesh() {

        { // VBO
            rhi::BufferCreateInfo info{};
            info.m_BufferSize = sizeof(rhi::Vertex) * s_CubemapVertices.size();
            info.m_Data = s_CubemapVertices.data();
            info.m_DataSize = sizeof(rhi::Vertex) * s_CubemapVertices.size();
            info.m_Usage = rhi::BufferUsageFlag::Vertex;
            m_VertexBuffer = m_Ctx().m_RenderDevice().CreateBuffer(info);
        }
        { // EBO
            rhi::BufferCreateInfo info{};
            info.m_BufferSize = sizeof(uint32) * s_CubemapIndices.size();
            info.m_Data = s_CubemapIndices.data();
            info.m_DataSize = sizeof(uint32) * s_CubemapIndices.size();
            info.m_Usage = rhi::BufferUsageFlag::Element;
            m_IndicesBuffer = m_Ctx().m_RenderDevice().CreateBuffer(info);
        }

    }

    void SkyboxPass::setup_resource_set() {

        rhi::ResourceLayoutCreateInfo layoutInfo{};
        rhi::ResourceSetBinding arrayBinding{};
        arrayBinding.m_Binding = LUMSB_SKYBOX_ARRAY;
        arrayBinding.m_ResourceCount = 1;
        arrayBinding.m_ShaderStages = rhi::ShaderStageFlag::Fragment;
        layoutInfo.m_Bindings.push_back(arrayBinding);
        m_ResourceLayout = m_Ctx().m_RenderDevice().CreateResourceLayout(layoutInfo);

        rhi::ResourceSetCreateInfo info{};
        info.m_Layout = m_ResourceLayout;
        m_ResourceSet = m_Ctx().m_RenderDevice().CreateResourceSet(info);

    }
    void SkyboxPass::update_resource_set() {

        rhi::cmd::UpdateResourceSet updateCmd{};
        rhi::UpdateImageInfo updateImg{};
        updateImg.m_ArrayIndex = 1;

    }

    void SkyboxPass::setup_sampler() {

    }

} // namespace lum::render