#pragma once

#include <Cabrankengine/Core/Core.h>
#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class Level : public cabrankengine::Layer {
	public:
		Level(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

		// Callback for when the layer must update
		virtual void onUpdate(cabrankengine::Timestep delta) override;

	private:
		cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
	};
}
