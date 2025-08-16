#include "EnemyAISystem.h"

#include <glm/geometric.hpp>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/ECS/Components.hpp>

using namespace cabrankengine;

namespace survivors_like {

    EnemyAISystem::EnemyAISystem(const Ref<EntityManager>& entityManager)
        : Layer ("EnemyAISystem"), m_EntityManager(entityManager) {
        CE_INFO("Creating EnemyAISystem");

        m_PlayerEntity = m_EntityManager->getEntityWithComponent<CPlayer>();
        CE_ASSERT(m_PlayerEntity, "Player entity not found.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CTransform>(), "Player must have a transform component.");

        CE_INFO("EnemyAISystem created");
    }

    void EnemyAISystem::onUpdate(Timestep delta) {
        if (!m_PlayerEntity->isActive()) return;
        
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
