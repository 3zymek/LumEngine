class GeometryPass {

    void Setup(RenderPassBuilder& builder) {

        builder.RegisterImage(m_Albedo, ResourceAccess::Write);
        builder.RegisterImage(m_Normal, ResourceAccess::Write);
        builder.RegisterImage(m_Depth, ResourceAccess::Write);

    }

    void Execute() {

        rhi::CommandBuffer cmdBuffer{};

send_camera( cmdBuffer );
send_materials( cmdBuffer );

rhi::RenderingAttachment colorAttachment{};
colorAttachment.m_Image = m_DeferredBuffer( ).GetAttachment( DeferredAttachment::Albedo );
colorAttachment.m_StoreOp = rhi::StoreOp::Store;
colorAttachment.m_LoadOp = rhi::LoadOp::Clear;
colorAttachment.m_ClearValue = colorAttachment.m_ClearValue.Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

rhi::RenderingAttachment depthAttachment{};
depthAttachment.m_Image = m_DeferredBuffer( ).GetAttachment( DeferredAttachment::Depth );
depthAttachment.m_StoreOp = rhi::StoreOp::Store;
depthAttachment.m_LoadOp = rhi::LoadOp::Clear;
depthAttachment.m_ClearValue = rhi::RenderingAttachment::ClearValue::DepthStencil( 1.0f, 0 );

rhi::RenderingAttachment normalAttachment{};
normalAttachment.m_Image = m_DeferredBuffer( ).GetAttachment( DeferredAttachment::Normal );
normalAttachment.m_StoreOp = rhi::StoreOp::Store;
normalAttachment.m_LoadOp = rhi::LoadOp::Clear;
normalAttachment.m_ClearValue = rhi::RenderingAttachment::ClearValue::Color( { 0.0f, 0.0f, 0.0f, 0.0f } );

rhi::cmd::BeginRendering beginRendering{};
beginRendering.m_LayerCount = 1;
beginRendering.m_ColorAttachments.PushBack( colorAttachment );
beginRendering.m_ColorAttachments.PushBack( normalAttachment );
beginRendering.m_DepthAttachment = depthAttachment;
beginRendering.m_RenderArea = m_Ctx( ).m_RenderDevice( ).GetSwapchainExtent( );

rhi::cmd::TransitionImage albedoAsAttachment{};
albedoAsAttachment.m_Image = colorAttachment.m_Image;
albedoAsAttachment.m_NewUse = rhi::ImageUse::ColorAttachment;
cmdBuffer.Push( albedoAsAttachment );

rhi::cmd::TransitionImage depthAsAttachment{};
depthAsAttachment.m_Image = depthAttachment.m_Image;
depthAsAttachment.m_NewUse = rhi::ImageUse::DepthStencilAttachment;
cmdBuffer.Push( depthAsAttachment );

rhi::cmd::TransitionImage normalAsAttachment{};
normalAsAttachment.m_Image = normalAttachment.m_Image;
normalAsAttachment.m_NewUse = rhi::ImageUse::ColorAttachment;
cmdBuffer.Push( normalAsAttachment );

cmdBuffer.Push( beginRendering );

rhi::cmd::BindGraphicsPipeline bindPip{
	.m_Handle = m_GeometryPipeline
};
cmdBuffer.Push( bindPip );

cmdBuffer.Push( rhi::cmd::SetScissors{} );
cmdBuffer.Push( rhi::cmd::SetViewport{} );

uint32 drawIndex = 0;
for (auto& instance : m_PendingInstances) {
	draw_instance( instance, drawIndex++, cmdBuffer );
}
m_PendingInstances.Clear( );

cmdBuffer.Push( rhi::cmd::EndRendering{} );

m_Ctx( ).m_RenderDevice( ).SendCommandBuffer( cmdBuffer );

    }

};