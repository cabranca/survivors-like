#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/Renderer/Shader.h>
#include <Cabrankengine/Renderer/VertexArray.h>
#include <Cabrankengine/ECS/EntityManager.h>
#include <Cabrankengine/Renderer/OrthographicCamera.h>

namespace survivors_like {

	class RenderSystem : public cabrankengine::Layer {
	public:
		RenderSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		cabrankengine::Ref<cabrankengine::Shader> m_Shader;
		cabrankengine::Ref<cabrankengine::VertexArray> m_SquareVA;
		cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
		cabrankengine::Ref<cabrankengine::Entity> m_CameraEntity;
		cabrankengine::OrthographicCamera m_Camera;
		cabrankengine::ShaderLibrary m_ShaderLibrary;
	};
}
