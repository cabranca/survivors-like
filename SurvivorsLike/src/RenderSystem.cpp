#include "RenderSystem.h"

#include <glm/ext/matrix_transform.hpp>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/Renderer/Buffer.h>
#include <Cabrankengine/Renderer/Renderer.h>

using namespace cabrankengine;
using namespace glm;

namespace survivors_like {

	// TODO: get window size from the application
	RenderSystem::RenderSystem(const Ref<EntityManager>& entityManager) 
		: m_EntityManager(entityManager), m_Camera(0.f, 1600.f, 900.f, 0.f) {
		CE_INFO("Creating Render System");
		m_SquareVA = VertexArray::create();

		float squareVertices[3 * 4] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.5f,  0.5f, 0.0f,
			-0.5f,  0.5f, 0.0f
		};

		Ref<VertexBuffer> squareVB;
		squareVB = VertexBuffer::create(squareVertices, sizeof(squareVertices));

		squareVB->setLayout({ { ShaderDataType::Float3, "pos" } });
		m_SquareVA->addVertexBuffer(squareVB);

		uint32_t squareIndices[6] = { 0, 1, 2, 2, 3, 0 };
		Ref<IndexBuffer> squareIB;
		squareIB = IndexBuffer::create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t));

		m_SquareVA->setIndexBuffer(squareIB);

		std::string blueVertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 pos;

			uniform mat4 u_viewProjection;
			uniform mat4 u_Transform;
			uniform vec4 u_Color;

			out vec3 v_pos;

			void main()
			{
				v_pos = pos;
				gl_Position = u_viewProjection * u_Transform * vec4(pos, 1.0);
			}
		)";

		std::string blueFragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			uniform vec4 u_Color;

			in vec3 v_pos;

			void main()
			{
				color = u_Color;
			}
		)";
		//m_Shader = new Shader(blueVertexSrc, blueFragmentSrc);
		CE_INFO("Player System created");
	}

	void RenderSystem::onUpdate(Timestep delta) {
		RenderCommand::setClearColor({ 0.1f, 0.1f, 0.1f, 1.f });
		RenderCommand::clear();

		Renderer::beginScene(m_Camera); // TODO: replace with camera position.

		for (const auto& entity : m_EntityManager->getEntities()) {
			if (!entity->hasComponent<CTransform>() || !entity->hasComponent<CColor>())
				continue;

			auto& transform = entity->getComponent<CTransform>();
			auto& color = entity->getComponent<CColor>();

			auto squareTransform = scale(translate(mat4(1.f), transform.position), transform.scale);
			Renderer::submit(m_Shader, m_SquareVA, squareTransform, color.RGBA);
		}
		Renderer::endScene();
	}
}