#include "PlayerSystem.h"

#include <Cabrankengine/Core/Input.h>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/ECS/EntityManager.h>
#include <Cabrankengine/ECS/Entity.h>

namespace survivors_like {
	PlayerSystem::PlayerSystem() : Layer("PlayerSystem") {
		CE_INFO("Creating PlayerSystem");

		m_PlayerEntity = m_EntityManager->addEntity();
		m_PlayerEntity->addComponent<cabrankengine::CPlayer>();
		m_PlayerEntity->addComponent<cabrankengine::CTransform>();
		m_PlayerEntity->addComponent<cabrankengine::CLinearMovement>(glm::vec3(0.f), 1.f);
		m_PlayerEntity->addComponent<cabrankengine::CMouseAim>();

		CE_INFO("PlayerSystem Created");
	}

	/*
		Creo que tiene más sentido el input polling sobre todo para la posición del mouse.
		Para el keyPressed probablemente también, pero para el mouse veo evidente que solo me importa saber
		la posición del mouse al momento de updatear el aim en cada frame.
		Sigo divagando. Creo que lo que escribí tiene sentido si las balas salen con cada frame.
		Si saliesen con un timer que corre en otro thread capaz podría salir hacia un target desactualizado?
		Tal vez con lo rápido que corre el programa ni es notorio. Voy por el Input polling.
	*/
	void PlayerSystem::onUpdate(cabrankengine::Timestep delta) {
		CE_INFO("PlayerSystem onUpdate");

		auto& movement = m_PlayerEntity->getComponent<cabrankengine::CLinearMovement>();
		movement.direction = glm::vec3(0.f); // Reset direction each frame
		if (cabrankengine::Input::isKeyPressed(cabrankengine::Key::W))
			movement.direction.y -= 1.f;
		else if (cabrankengine::Input::isKeyPressed(cabrankengine::Key::S))
			movement.direction.y += 1.f;
		if (cabrankengine::Input::isKeyPressed(cabrankengine::Key::A))
			movement.direction.x -= 1.f;
		else if (cabrankengine::Input::isKeyPressed(cabrankengine::Key::D))
			movement.direction.x += 1.f;

		auto [mouseX, mouseY] = cabrankengine::Input::getMousePosition();
		auto& aim = m_PlayerEntity->getComponent<cabrankengine::CMouseAim>();
		aim.aimPosition = glm::vec2(mouseX, mouseY);
	}
}