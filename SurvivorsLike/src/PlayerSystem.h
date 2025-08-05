#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class PlayerSystem : public cabrankengine::Layer {
	public:
		PlayerSystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);

		// Callback for when the layer must update
		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
		std::shared_ptr<cabrankengine::Entity> m_PlayerEntity; // Player entity to be controlled by this system
	};
}
