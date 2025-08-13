#pragma once

#include "Cabrankengine/Core/Core.h"
#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {
    class EnemySpawnSystem : public cabrankengine::Layer {
        public:
            EnemySpawnSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

			virtual void onUpdate(cabrankengine::Timestep delta) override;
        private:
            void spawnEnemy();

            cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
            cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity;
    };
}
