#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class BulletSystem : public cabrankengine::Layer {
		public:
			BulletSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

			virtual void onUpdate(cabrankengine::Timestep delta) override;

		private:
			void clearAllBullets();
            void clearDistantBullets();
			void spawnBullet();

			cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
			cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity;
	};
}
