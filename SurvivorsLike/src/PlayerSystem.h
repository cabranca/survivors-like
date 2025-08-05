#pragma once

#include <Cabrankengine/Core/Layer.h>

class cabrankengine::EntityManager;
class cabrankengine::Entity;

namespace survivors_like {

	class PlayerSystem : public cabrankengine::Layer {
	public:
		PlayerSystem();

		// Callback for when the layer must update
		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
		std::shared_ptr<cabrankengine::Entity> m_PlayerEntity; // Player entity to be controlled by this system
	};
}
