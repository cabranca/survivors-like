#include "VelocitySystem.h"

#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;

namespace survivors_like {

    extern bool isPaused;
    
    VelocitySystem::VelocitySystem(const Ref<cabrankengine::EntityManager>& entityManager)
        : Layer ("VelocitySystem") {
        CE_INFO("Creating VelocitySystem");

        m_EntityManager = entityManager;
        m_PlayerEntity = entityManager->getEntityWithComponent<CPlayer>();

        CE_INFO("VelocitySystem created");
    }

    void VelocitySystem::onUpdate(cabrankengine::Timestep delta) {
        if (isPaused || !m_PlayerEntity->isActive()) return;

        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (entity->hasComponent<CLinearVelocity>() && entity-> hasComponent<CTransform>()) {
                const auto& entityLinearVelocity = entity->getComponent<CLinearVelocity>();
                entity->getComponent<CTransform>().position += entityLinearVelocity.direction * (entityLinearVelocity.speed * delta);
            }
        }
    }
}
