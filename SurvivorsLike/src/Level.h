#pragma once

#include <Cabrankengine/Core/Layer.h>

class cabrankengine::EntityManager;

namespace survivors_like {

	class Level : public cabrankengine::Layer {
	public:
		Level();

		// Callback for when the layer must update
		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
	};
}
