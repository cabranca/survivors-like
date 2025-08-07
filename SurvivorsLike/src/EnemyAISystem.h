#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class EnemyAISystem : public cabrankengine::Layer {
		public:
			EnemyAISystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);

			virtual void onUpdate(cabrankengine::Timestep delta) override;

		private:
			void updateEnemyVelocity(cabrankengine::CLinearVelocity& enemyVelocity, const glm::vec3& enemyPosition, const glm::vec3& playerPosition);

			std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
			std::shared_ptr<cabrankengine::Entity> m_PlayerEntity;
	};
}
