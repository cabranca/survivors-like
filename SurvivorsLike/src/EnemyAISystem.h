#pragma once

#include <Cabrankengine/Core/Core.h>
#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class EnemyAISystem : public cabrankengine::Layer {
		public:
			EnemyAISystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

			virtual void onUpdate(cabrankengine::Timestep delta) override;

		private:
			void updateEnemyVelocity(cabrankengine::CLinearVelocity& enemyVelocity, const glm::vec3& enemyPosition, const glm::vec3& playerPosition);

			cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
			cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity;
	};
}
