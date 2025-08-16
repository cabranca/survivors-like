#include "EnemySpawnSystem.h"

#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/Core/Timestep.h>
#include <Cabrankengine/ECS/Components.hpp>
#include <random>

constexpr float PI = 3.14159265358979323846f; // Define PI constant if not available
static std::mt19937 rng{ std::random_device{}() };
static std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);

using namespace cabrankengine;

static int enemySpawnerCounter = 0;

namespace survivors_like {
    EnemySpawnSystem::EnemySpawnSystem(const Ref<cabrankengine::EntityManager>& entityManager)
    : Layer("EnemySpawnSystem"), m_EntityManager(entityManager) {

        m_PlayerEntity = m_EntityManager->getEntityWithComponent<CPlayer>();
        CE_ASSERT(m_PlayerEntity, "Player entity not found.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CTransform>(), "Player must have a transform component.");
    };

    void EnemySpawnSystem::onUpdate(Timestep delta) {
        if (!m_PlayerEntity->isActive()) return;

        enemySpawnerCounter++;
		if (enemySpawnerCounter % 60 == 0) spawnEnemy();
    };

    void EnemySpawnSystem::spawnEnemy() {
        const glm::vec3 playerPosition = m_PlayerEntity->getComponent<CTransform>().position;
        const float spawnRadius = 800.f + 50.f; // TODO: use application window size instead, keep offset
        const float angle = angleDist(rng); // Random angle between 0 and 2PI
        const auto spawnPosition = playerPosition + glm::vec3(
            spawnRadius * cos(angle),
            spawnRadius * sin(angle),
            0.f
        );

        CE_INFO("Spawning enemy at {0} {1}", spawnPosition.x, spawnPosition.y);

        auto enemy = m_EntityManager->addEntity();
        enemy->addComponent<CEnemy>();
        enemy->addComponent<CTransform>(spawnPosition, glm::vec3(), glm::vec3(50.f));
        enemy->addComponent<CLinearVelocity>(glm::vec3(0.f), 100.f);
        enemy->addComponent<CCollisionBox>(glm::vec3(50.f));
        enemy->addComponent<CColor>(glm::vec4(0.f, 0.f, 1.0f, 1.f));
    };
}
