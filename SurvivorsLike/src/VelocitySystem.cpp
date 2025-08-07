#include "VelocitySystem.h"

#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;

namespace survivors_like {
    
    VelocitySystem::VelocitySystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager)
        : Layer ("VelocitySystem") {
        CE_INFO("Creating VelocitySystem");

        m_EntityManager = entityManager;

        CE_INFO("VelocitySystem created");
    }

    void VelocitySystem::onUpdate(cabrankengine::Timestep delta) {
        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (entity->hasComponent<CLinearVelocity>() && entity-> hasComponent<CTransform>()) {
                const auto& entityLinearVelocity = entity->getComponent<CLinearVelocity>();
                entity->getComponent<CTransform>().position += entityLinearVelocity.direction * (entityLinearVelocity.speed * delta);
            }
        }
    }
}
