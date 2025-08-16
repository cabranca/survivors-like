#include "AimSystem.h"

#include <glm/ext/matrix_projection.hpp>
#include <Cabrankengine/Core/Input.h>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/Core/Timestep.h>

using namespace cabrankengine;

namespace survivors_like {
    AimSystem::AimSystem(const Ref<EntityManager>& entityManager)
    : Layer("AimSystem"), m_EntityManager(entityManager){
        CE_INFO("Creating AimSystem");

        m_PlayerEntity = m_EntityManager->getEntityWithComponent<CPlayer>();
        CE_ASSERT(m_PlayerEntity, "Player entity not found.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CTransform>(), "Player entity must have a transform component.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CMouseAim>(), "Player entity must have a mouse aim component.");

        CE_INFO("AimSystem created");
    };

    void AimSystem::onUpdate(Timestep delta) {
        if (!m_PlayerEntity->isActive()) return;

        updateCrosshairPosition();
    }

    void AimSystem::updateCrosshairPosition() {
        const float mouseX = Input::getMouseX();
        const float mouseY = 900.f - Input::getMouseY(); // TODO: replace by window height

        const auto windowCoords = glm::vec3(mouseX, mouseY, 0.f);
        const auto viewport = glm::vec4(0.f, 0.f, 1600.f, 900.f); // TODO: replace by window size

        const auto worldPosition = glm::unProject(
            windowCoords,
            m_PlayerEntity->getComponent<CCamera>().camera.getViewMatrix(),
            m_PlayerEntity->getComponent<CCamera>().camera.getProjectionMatrix(),
            viewport
        );

        m_PlayerEntity->getComponent<CMouseAim>().aimPosition = glm::vec2(worldPosition.x, worldPosition.y);
    }
}
