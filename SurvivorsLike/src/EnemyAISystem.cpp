#include "EnemyAISystem.h"

#include <Cabrankengine/Core/Logger.h>
#include <glm/geometric.hpp>

using namespace cabrankengine;

namespace survivors_like {

    EnemyAISystem::EnemyAISystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager)
        : Layer ("EnemyAISystem") {
        CE_INFO("Creating EnemyAISystem");

        m_EntityManager = entityManager;

        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (entity->hasComponent<CPlayer>()) {
                CE_ASSERT(entity->hasComponent<CTransform>(), "Player must have a transform component.");
                m_PlayerEntity = entity;
                break;
            }
        }

        CE_INFO("EnemyAISystem created");
    }

    void EnemyAISystem::onUpdate(Timestep delta) {
        const glm::vec3& playerPosition = m_PlayerEntity->getComponent<CTransform>().position;

        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (entity->hasComponent<CEnemy>() && entity->hasComponent<CLinearVelocity>()) {
                updateEnemyVelocity(
                    entity->getComponent<CLinearVelocity>(),
                    entity->getComponent<CTransform>().position,
                    playerPosition);
            }
        }
    }

    void EnemyAISystem::updateEnemyVelocity(CLinearVelocity& enemyVelocity, const glm::vec3& enemyPosition, const glm::vec3& playerPosition) {
        enemyVelocity.direction = glm::normalize(playerPosition - enemyPosition);
    }
}
