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

// Header file impl
#include "Rendering/Renderer.hpp"

#include "Core/CoreTypes.hpp"
#include "Core/Math/MatrixOperations.hpp"
#include "Core/Math/Vec4.hpp"
#include "Entity/Components/Material.hpp"
#include "Entity/Components/Mesh.hpp"
#include "Entity/Components/Transform.hpp"
#include "Event/EventBus.hpp"
#include "Event/Events/WindowEvents.hpp"
#include "Rendering/DeferredBuffer.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/RenderGraph.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rendering/RenderPass.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"

namespace lum::render {

	void Renderer::Initialize( const RendererContext& ctx, ev::EventBus& bus ) {

		m_Ctx = ctx;

		//m_DeferredBuffer.Initialize( m_Ctx.m_RenderDevice.Ref( ) );
		//m_Ctx.m_DeferredBuffer = m_DeferredBuffer;

		m_Graph.Initialize( m_Ctx );

		render::PassSetupInfo info{};
		info.m_RenderContext = m_Ctx;

		{
		
			PassBuilder builder{};

			m_GeometryPass.Setup( info, builder );
			m_Graph.RegisterPass( builder, m_GeometryPass );
		
		}

		{
			
			PassBuilder builder{};

			m_ScreenPass.Setup( info, builder );
			m_Graph.RegisterPass( builder, m_ScreenPass );
			m_ScreenPass.SetInputs( m_GeometryPass.GetOutputs( ) );

		}

		//m_GeometryPass.Initialize( m_Ctx );
		//m_LightPass.Initialize( m_Ctx );
		//m_ScreenPass.Initialize( m_Ctx );

		bus.SubscribePermanently<EWindowResized>(
			[ & ]( const EWindowResized& ev ) {
				m_RefreshResources = true;
			}
		);

	}

	const rhi::ImageHandle Renderer::GetFrameTexture( ) const noexcept {
		return m_DeferredBuffer.GetAttachment( DeferredAttachment::Lit );
	}

	void Renderer::SubmitInstance( const RenderInstance& instance ) noexcept {

		m_GeometryPass.SubmitInstance( instance );

	}

	void Renderer::SubmitCameraData( const CameraData& data ) noexcept {
		m_GeometryPass.SubmitCameraData( data );
		//m_LightPass.SubmitCameraData( data );
	}

	void Renderer::BeginFrame( ) {
	}

	void Renderer::EndFrame( ) {

		if (!m_Ctx.m_RenderDevice( ).BeginFrame( ))
			return;

		if (m_RefreshResources) {
			//m_DeferredBuffer.RefreshResources( );
			//m_LightPass.RefreshResources( );
			//m_ScreenPass.RefreshResources( );
			m_RefreshResources = false;
		}


		// DEBUG ///////////////////////////////////////////////////////////

		static OwningPtr<CStaticMesh> mesh = OwningPtr<CStaticMesh>::Create( );

		static bool triangleLoaded = false;
		if (!triangleLoaded) {
			auto handle = ResourceRegistry::GetStatic( ).LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath( ResourceRoot::External, "TestTriangle.obj" )
			);
			mesh( ).m_ResourceHandle = handle;
			triangleLoaded = true;
		}

		static OwningPtr<CStaticMesh> rectangleMesh = OwningPtr<CStaticMesh>::Create( );
		static bool rectangleLoaded = false;
		if (!rectangleLoaded) {
			auto handle = ResourceRegistry::GetStatic( ).LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath( ResourceRoot::External, "TestRectangle.obj" )
			);
			rectangleMesh( ).m_ResourceHandle = handle;
			rectangleLoaded = true;
		}

		static OwningPtr<CTransform> transform = OwningPtr<CTransform>::Create( );

		static OwningPtr<CMaterialInstance> material = OwningPtr<CMaterialInstance>::Create( );
		material( ).m_BaseColor = Vector3( 1.0f, 0.0f, 0.0f );

		RenderInstance instance{};
		instance.m_Material = material;
		instance.m_StaticMesh = mesh;
		instance.m_Transform = transform;

		m_GeometryPass.SubmitInstance( instance );

		static OwningPtr<CTransform> rectangleTransform = OwningPtr<CTransform>::Create( );
		static OwningPtr<CMaterialInstance> rectangleMaterial = OwningPtr<CMaterialInstance>::Create( );
		static bool rectangleTransformInitialized = false;
		if (!rectangleTransformInitialized) {
			rectangleTransform( ).m_Position = Vector3( 1.5f, 0.0f, -1.4f );
			rectangleTransform( ).m_WorldMatrix = Translate( Matrix4( 1.0f ), rectangleTransform( ).m_Position );
			rectangleTransformInitialized = true;
		}

		rectangleMaterial( ).m_BaseColor = Vector3( 0.0f, 1.0f, 1.0f );
		RenderInstance rectangleInstance{};
		rectangleInstance.m_Material = rectangleMaterial;
		rectangleInstance.m_StaticMesh = rectangleMesh;
		rectangleInstance.m_Transform = rectangleTransform;
		m_GeometryPass.SubmitInstance( rectangleInstance );


		DirectionalLight light{};
		light.m_Direction = Normalize( Vector4( -0.4f, -1.0f, -0.3f, 0.0f ) );
		light.m_Color = Vector4( 1.0f, 0.96f, 0.88f, 0.0f );
		light.m_Intensity = 2.5f;
		m_LightPass.SetDirectionalLight( light );

		// DEBUG ///////////////////////////////////////////////////////////

		//m_GeometryPass.Execute( );
		//m_LightPass.Execute( );
		//m_ScreenPass.Execute( );

		m_Graph.ExecuteAll( );


		m_Ctx.m_RenderDevice( ).EndFrame( );

	}

} // namespace lum::render
