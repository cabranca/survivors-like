#include "RenderSystem.h"

#include <Cabrankengine/Renderer/Renderer.h>

using namespace cabrankengine;

namespace survivors_like {

	RenderSystem::RenderSystem(const std::shared_ptr<EntityManager>& entityManager) 
		: m_EntityManager(entityManager), m_Camera(-1.6f, 1.6f, -0.9f, 0.9f) {
		CE_INFO("Creating Render System");
		m_SquareVA.reset(VertexArray::create());

		float squareVertices[3 * 4] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.5f,  0.5f, 0.0f,
			-0.5f,  0.5f, 0.0f
		};

		std::shared_ptr<VertexBuffer> squareVB;
		squareVB.reset(VertexBuffer::create(squareVertices, sizeof(squareVertices)));

		squareVB->setLayout({ { ShaderDataType::Float3, "pos" } });
		m_SquareVA->addVertexBuffer(squareVB);

		uint32_t squareIndices[6] = { 0, 1, 2, 2, 3, 0 };
		std::shared_ptr<IndexBuffer> squareIB;
		squareIB.reset(IndexBuffer::create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t)));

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
		m_Shader.reset(new Shader(blueVertexSrc, blueFragmentSrc));
		CE_INFO("Player System created");
	}

	void RenderSystem::onUpdate(Timestep delta) {
		RenderCommand::setClearColor({ 0.1f, 0.1f, 0.1f, 1.f });
		RenderCommand::clear();

		m_Camera.setPosition(glm::vec3(0.f)); // TODO: replace with camera position.
		m_Camera.setRotation(0.f);
		Renderer::beginScene(m_Camera);

		for (const auto& entity : m_EntityManager->getEntities()) {
			if (!entity->hasComponent<CTransform>() || !entity->hasComponent<CColor>())
				continue;

			auto& transform = entity->getComponent<CTransform>();
			auto& color = entity->getComponent<CColor>();

			glm::mat4 scale = glm::scale(glm::mat4(1.f), transform.scale);
			glm::mat4 squareTransform = glm::translate(glm::mat4(1.f), transform.position) * scale;
			Renderer::submit(m_Shader, m_SquareVA, squareTransform, color.RGBA);
		}
		Renderer::endScene();
	}
}