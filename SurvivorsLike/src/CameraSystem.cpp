#include "CameraSystem.h"
#include "Cabrankengine/Core/Timestep.h"
#include "Cabrankengine/ECS/Components.hpp"

#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;

namespace survivors_like {
    CameraSystem::CameraSystem(const Ref<EntityManager>& entityManager)
    : Layer("CameraSystem"), m_EntityManager(entityManager){
        CE_INFO("Creating CameraSystem");

        m_CameraEntity = m_EntityManager->getEntityWithComponent<CCamera>();
        CE_ASSERT(m_CameraEntity, "Camera entity not found.");
        CE_ASSERT(m_CameraEntity->hasComponent<CTransform>(), "Camera entity must have a transform component.");

        CE_INFO("CameraSystem created");
    };

    void CameraSystem::onUpdate(Timestep delta) {
        if (!m_CameraEntity->isActive()) return;

        m_CameraEntity->getComponent<CCamera>().camera.setPosition(m_CameraEntity->getComponent<CTransform>().position);
    }
}
