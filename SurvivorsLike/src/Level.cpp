#include "Level.h"

#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	Level::Level() : Layer("Level") {
	}

	void Level::onUpdate(cabrankengine::Timestep delta) {
		m_EntityManager->onUpdate();
	}
}
