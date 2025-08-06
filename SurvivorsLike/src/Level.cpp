#include "Level.h"

using namespace cabrankengine;

namespace survivors_like {

	Level::Level(const std::shared_ptr<EntityManager>& entityManager) 
		: Layer("Level"), m_EntityManager(entityManager) {}

	void Level::onUpdate(Timestep delta) {
		m_EntityManager->onUpdate();
	}
}
