#include "RenderSystem.h"
#include "Cabrankengine/ECS/Components.hpp"

#include <glm/ext/matrix_transform.hpp>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/Renderer/Buffer.h>
#include <Cabrankengine/Renderer/Renderer.h>
#include <Platform/OpenGL/OpenGLShader.h>

using namespace cabrankengine;
using namespace glm;

namespace survivors_like {

	// TODO: get window size from the application
	RenderSystem::RenderSystem(const Ref<EntityManager>& entityManager) 
		: Layer("RenderSystem"), m_EntityManager(entityManager) {
		CE_INFO("Creating Render System");
		m_SquareVA = VertexArray::create();

		float squareVertices[3 * 4] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.5f,  0.5f, 0.0f,
			-0.5f,  0.5f, 0.0f
		};

		Ref<VertexBuffer> squareVB = VertexBuffer::create(squareVertices, sizeof(squareVertices));

		squareVB->setLayout({ { ShaderDataType::Float3, "pos" } });
		m_SquareVA->addVertexBuffer(squareVB);

		uint32_t squareIndices[6] = { 0, 1, 2, 2, 3, 0 };
		Ref<IndexBuffer> squareIB = IndexBuffer::create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t));

		m_SquareVA->setIndexBuffer(squareIB);

		auto shader = m_ShaderLibrary.load("assets/shaders/Texture.glsl");

		std::dynamic_pointer_cast<cabrankengine::OpenGLShader>(shader)->bind();

		m_CameraEntity = m_EntityManager->getEntityWithComponent<CCamera>();

		CE_INFO("Render System created");
	}

	void RenderSystem::onUpdate(Timestep delta) {
		RenderCommand::setClearColor({ 0.1f, 0.1f, 0.1f, 1.f });
		RenderCommand::clear();

		// This line alone could justify a CameraSystem?
		m_CameraEntity->getComponent<CCamera>().getCamera().setPosition(m_CameraEntity->getComponent<CTransform>().position);

		Renderer::beginScene(m_CameraEntity->getComponent<CCamera>().getCamera()); // TODO: replace with camera position.

		auto shader = m_ShaderLibrary.get("Texture");

		for (const auto& entity : m_EntityManager->getEntities()) {
			if (!entity->hasComponent<CTransform>() || !entity->hasComponent<CColor>())
				continue;

			auto& transform = entity->getComponent<CTransform>();
			auto& color = entity->getComponent<CColor>();

			auto squareTransform = scale(translate(mat4(1.f), transform.position), transform.scale);
			Renderer::submit(shader, m_SquareVA, squareTransform, color.RGBA);
		}
		Renderer::endScene();
	}
}