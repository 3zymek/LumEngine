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
#include "Rendering/Renderer.hpp"

#include "Core/Math/MatrixOperations.hpp"
#include "Core/Math/Vec4.hpp"
#include "Entity/Components/Material.hpp"
#include "Entity/Components/Mesh.hpp"
#include "Entity/Components/Transform.hpp"
#include "Event/EventBus.hpp"
#include "Rendering/Passes/GeometryPass.hpp"
#include "Rendering/Passes/ScreenPass.hpp"
#include "Rendering/Pipeline/RenderGraph.hpp"
#include "Rendering/Pipeline/RenderPass.hpp"
#include "Rendering/RenderingTypes.hpp"
#include "Rhi/Interfaces/Core/RhiDevice.hpp"
#include "Core/Math/Mat4.hpp"
#include "Core/Math/Vec3.hpp"
#include "Core/Utils/OwningPtr.hpp"
#include "Core/Utils/ResourceLoader.hpp"
#include "Core/Utils/ResourceRegistry.hpp"
#include "Rendering/Passes/LightPass.hpp"
#include "Rendering/ShaderMacros.hpp"
#include "Rhi/Interfaces/Core/RhiCommandTypes.hpp"

namespace lum::render {

	void Renderer::Initialize(const RendererContext& ctx, ev::EventBus& bus) {

		m_Ctx = ctx;

		m_CameraResources.Initialize(m_Ctx);

		m_Graph.Initialize(m_Ctx);

		render::PassSetupInfo info{};
		info.m_RenderContext = m_Ctx;
		info.m_CameraDataSet = m_CameraResources.m_ResourceSet;

		{

			PassBuilder builder{};

			m_GeometryPass.Setup(info, builder);
			m_Graph.RegisterPass(builder, m_GeometryPass);

		}

		{

			PassBuilder builder{};
			m_LightPass.SetInputs(m_GeometryPass.GetOutputs());
			m_LightPass.Setup(info, builder);
			m_Graph.RegisterPass(builder, m_LightPass);

		}

		{

			PassBuilder builder{};

			auto equi = LoadEquirectangularToCubemap(
				ResourceLoader::ResolveResourcePath(ResourceRoot::External, "textures/og_sky.png")
			);

			m_SkyboxPass.SetInputs(m_LightPass.GetOutputs(), m_GeometryPass.GetOutputs().m_Depth);
			m_SkyboxPass.Setup(info, builder);
			m_SkyboxPass.SetEquirectangularCubemapImage(equi);
			m_Graph.RegisterPass(builder, m_SkyboxPass);

		}

		{

			PassBuilder builder{};

			m_ScreenPass.SetInputs(m_SkyboxPass.GetOutputImage());
			m_ScreenPass.Setup(info, builder);
			m_Graph.RegisterPass(builder, m_ScreenPass);

		}

		m_Graph.SortAllPasses();

	}

	void Renderer::SubmitInstance(const RenderInstance& instance) noexcept {

		m_GeometryPass.SubmitInstance(instance);

	}

	void Renderer::SubmitCameraData(const CameraData& data) noexcept {
		m_CameraResources.SendCamera(data);
	}

	void Renderer::BeginFrame() {
	}

	void Renderer::EndFrame() {

		if (!m_Ctx.m_RenderDevice().BeginFrame())
			return;

		// DEBUG ///////////////////////////////////////////////////////////

		static OwningPtr<CStaticMesh> mesh = OwningPtr<CStaticMesh>::Create();

		static bool triangleLoaded = false;
		if (!triangleLoaded) {
			auto handle = ResourceRegistry::GetStatic().LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath(ResourceRoot::External, "TestTriangle.obj")
			);
			mesh().m_ResourceHandle = handle;
			triangleLoaded = true;
		}

		static OwningPtr<CStaticMesh> rectangleMesh = OwningPtr<CStaticMesh>::Create();
		static bool rectangleLoaded = false;
		if (!rectangleLoaded) {
			auto handle = ResourceRegistry::GetStatic().LoadResourceFromFile<ResourceType::Mesh>(
				ResourceLoader::ResolveResourcePath(ResourceRoot::External, "TestRectangle.obj")
			);
			rectangleMesh().m_ResourceHandle = handle;
			rectangleLoaded = true;
		}

		static OwningPtr<CTransform> transform = OwningPtr<CTransform>::Create();

		static OwningPtr<CMaterialInstance> material = OwningPtr<CMaterialInstance>::Create();
		material().m_BaseColor = Vector3(1.0f, 0.0f, 0.0f);
		material().m_Metalness = 0.5;
		material().m_Roughness = 0.5;

		RenderInstance instance{};
		instance.m_Material = material;
		instance.m_StaticMesh = mesh;
		instance.m_Transform = transform;

		m_GeometryPass.SubmitInstance(instance);

		static OwningPtr<CTransform> rectangleTransform = OwningPtr<CTransform>::Create();
		static OwningPtr<CMaterialInstance> rectangleMaterial = OwningPtr<CMaterialInstance>::Create();
		static bool rectangleTransformInitialized = false;

		if (!rectangleTransformInitialized) {

			rectangleTransform().m_Position = Vector3(1.5f, 0.0f, -1.4f);
			rectangleTransform().m_WorldMatrix = Translate(Matrix4(1.0f), rectangleTransform().m_Position);
			rectangleTransformInitialized = true;

		}

		rectangleMaterial().m_BaseColor = Vector3(0.0f, 1.0f, 1.0f);
		rectangleMaterial().m_Roughness = 0.2;
		rectangleMaterial().m_Metalness = 0.9;

		RenderInstance rectangleInstance{};
		rectangleInstance.m_Material = rectangleMaterial;
		rectangleInstance.m_StaticMesh = rectangleMesh;
		rectangleInstance.m_Transform = rectangleTransform;
		m_GeometryPass.SubmitInstance(rectangleInstance);



		DirectionalLight light{};
		light.m_Direction = Normalize(Vector4(-0.4f, -1.0f, -0.3f, 0.0f));
		light.m_Color = Vector4(1.0f, 0.96f, 0.88f, 0.0f);
		light.m_Intensity = 2.5f;
		m_LightPass.SetDirectionalLight(light);


		// DEBUG ///////////////////////////////////////////////////////////

		m_CameraResources.UpdateBuffer();

		m_Graph.ExecuteAll();


		m_Ctx.m_RenderDevice().EndFrame();

	}

} // namespace lum::render
