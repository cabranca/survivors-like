#include "PlayerSystem.h"

#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>
#include <Cabrankengine/Core/Input.h>
#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;
using namespace glm;

namespace survivors_like {

	extern bool isPaused;

	PlayerSystem::PlayerSystem(const Ref<EntityManager>& entityManager) 
		: Layer("PlayerSystem") {
		CE_INFO("Creating PlayerSystem");

		m_PlayerEntity = entityManager->addEntity();
		m_PlayerEntity->addComponent<CPlayer>();
		m_PlayerEntity->addComponent<CTransform>(glm::vec3(1600.f / 2, 900.f / 2, 0.f), glm::vec3(), glm::vec3(50.f));
		m_PlayerEntity->addComponent<CCamera>(1600.f, 900.f); // TODO: replace with window size from application
		m_PlayerEntity->addComponent<CLinearVelocity>(glm::vec3(0.f), 100.f);
		m_PlayerEntity->addComponent<CMouseAim>();
		m_PlayerEntity->addComponent<CCollisionBox>(glm::vec3(50.f));
		m_PlayerEntity->addComponent<CColor>(glm::vec4(0.f, 0.5f, 0.5f, 1.f));

		CE_INFO("PlayerSystem Created");
	}

	void PlayerSystem::onUpdate(Timestep delta) {
        if (Input::isKeyPressed(Key::R)) {
			isPaused = false;
            resetPlayer();
            return;
        }

		if (isPaused || !m_PlayerEntity->isActive()) return;

		auto& velocity = m_PlayerEntity->getComponent<CLinearVelocity>();
		velocity.direction = glm::vec3(0.f); // Reset direction each frame
		if (Input::isKeyPressed(Key::W))
			velocity.direction.y -= 1.f;
		else if (Input::isKeyPressed(Key::S))
			velocity.direction.y += 1.f;
		if (Input::isKeyPressed(Key::A))
			velocity.direction.x -= 1.f;
		else if (Input::isKeyPressed(Key::D))
			velocity.direction.x += 1.f;

		if (glm::length(velocity.direction) > 0.f)
			velocity.direction = glm::normalize(velocity.direction);
	}

	void PlayerSystem::onImGuiRender() {
		ImGui::Begin("Player Settings");

		auto& velocity = m_PlayerEntity->getComponent<CLinearVelocity>();
		ImGui::InputFloat("Player speed", &velocity.speed, 50.f);

		ImGui::End();
	}

	void PlayerSystem::resetPlayer() {
		m_PlayerEntity->getComponent<CTransform>().position = glm::vec3();
		m_PlayerEntity->getComponent<CTransform>().rotation = glm::vec3();
	}
}
