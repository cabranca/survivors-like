#include "Level.h"

namespace survivors_like {

	Level::Level(const std::shared_ptr<cabrankengine::EntityManager>& entityManager) 
		: Layer("Level"), m_EntityManager(entityManager) {}

	void Level::onUpdate(cabrankengine::Timestep delta) {
		m_EntityManager->onUpdate();
	}
}
