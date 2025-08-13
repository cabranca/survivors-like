#pragma once

#include "Cabrankengine/Core/Core.h"
#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>
#include <random>

static std::mt19937 rng{ std::random_device{}() };
static std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * M_PI);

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