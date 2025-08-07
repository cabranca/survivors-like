#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class CollisionSystem : public cabrankengine::Layer {
		public:
			CollisionSystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);

			void onUpdate(cabrankengine::Timestep delta);

		private:
			std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
			std::shared_ptr<cabrankengine::Entity> m_PlayerEntity;
	};
}
