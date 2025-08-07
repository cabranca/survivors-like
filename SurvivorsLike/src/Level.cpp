#include "Level.h"

using namespace cabrankengine;

namespace survivors_like {

	Level::Level(const std::shared_ptr<EntityManager>& entityManager) 
		: Layer("Level"), m_EntityManager(entityManager) {
		auto enemy = m_EntityManager->addEntity();
		enemy->addComponent<CEnemy>();
		enemy->addComponent<CTransform>(glm::vec3(1280.f, 720.f, 0.f), glm::vec3(), glm::vec3(50.f));
		enemy->addComponent<CLinearVelocity>(glm::vec3(0.f), 100.f);
		enemy->addComponent<CColor>(glm::vec4(0.f, 0.f, 1.0f, 1.f));
	}

	void Level::onUpdate(Timestep delta) {
		m_EntityManager->onUpdate();
	}
}
