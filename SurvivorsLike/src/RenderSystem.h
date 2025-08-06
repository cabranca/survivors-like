#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/Renderer/Shader.h>
#include <Cabrankengine/Renderer/VertexArray.h>
#include <Cabrankengine/ECS/EntityManager.h>
#include <Cabrankengine/Renderer/OrthographicCamera.h>

namespace survivors_like {

	class RenderSystem : public cabrankengine::Layer {
	public:
		RenderSystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);

		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		std::shared_ptr<cabrankengine::Shader> m_Shader;
		std::shared_ptr<cabrankengine::VertexArray> m_SquareVA;
		std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
		std::shared_ptr<cabrankengine::Entity> m_CameraEntity;
		cabrankengine::OrthographicCamera m_Camera;
	};
}
