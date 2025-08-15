#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class CollisionSystem : public cabrankengine::Layer {
		public:
			CollisionSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

			void onUpdate(cabrankengine::Timestep delta);

		private:
			bool isColliding(cabrankengine::EntPtr e1, cabrankengine::EntPtr e2);

			cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
			cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity;
	};
}
